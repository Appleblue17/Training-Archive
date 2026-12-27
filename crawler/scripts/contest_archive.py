#!/usr/bin/env python3
"""资料打包：把一场比赛的资料与赛内提交整理为 zip（比赛目录下 资料.zip）。

内容（顶层目录 = 比赛文件夹名）：
- 比赛根目录资料：contest.json、题面/题解 PDF、review.md 等（不含原始 submissions.json 与 zip 自身）
- submissions.json：仅保留比赛结束前的提交（赛后补题排除）
- submissions.md：按题目分组的提交元数据表（结果/语言/提交时间/用时/内存/代码长度/源码文件）
- problems/<letter>/：problem.json、题面/题解、最新代码等；
  submissions/<id>.<ext> 仅包含赛内提交源码

用法：
    python3 crawler/scripts/contest_archive.py "contests/<date> <name>" ...
    python3 crawler/scripts/contest_archive.py --all [--force]
"""
import json
import os
import re
import sys
import zipfile
from datetime import datetime, timedelta, timezone

beijing = timezone(timedelta(hours=8))
ARCHIVE_NAME = "资料.zip"

# 脚本位于 crawler/scripts/，仓库根为 ../../（使 crawler 包可导入）
REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.append(REPO_ROOT)


def load_json(path):
    if not os.path.exists(path):
        return None
    try:
        with open(path, "r", encoding="utf-8") as f:
            return json.load(f)
    except Exception as e:
        print(f"[archive] Failed to parse {path}: {e}")
        return None


def problem_id_from_link(link):
    """从 problem_link 提取平台题目 ID（与 report.py 的 helper 一致）。"""
    if not link:
        return None
    m = re.search(r"[?&]pid=(\d+)", link)
    if m:
        return m.group(1)
    m = re.search(r"/problem/(\d+)/?$", link)
    if m:
        return m.group(1)
    return None


def filter_submissions_before_end(submissions, contest):
    """只保留在比赛结束时间（contest.end_time）之前提交的记录。

    赛后补题等提交不属于比赛复盘/资料包范围。
    - contest 无 end_time：不过滤
    - submit_time 缺失或无法解析：保留（无法判断是否赛后）
    """
    end_time = contest.get("end_time")
    if not end_time:
        return list(submissions)
    try:
        end_dt = datetime.fromisoformat(str(end_time).replace("Z", "+00:00"))
        if end_dt.tzinfo is None:
            end_dt = end_dt.replace(tzinfo=beijing)
    except ValueError:
        return list(submissions)

    out = []
    for sub in submissions:
        st = sub.get("submit_time")
        try:
            st_dt = datetime.fromisoformat(str(st).replace("Z", "+00:00"))
        except (TypeError, ValueError):
            out.append(sub)
            continue
        if st_dt.tzinfo is None:
            st_dt = st_dt.replace(tzinfo=beijing)
        if st_dt <= end_dt:
            out.append(sub)
    return out


def problem_letter_map(contest_folder):
    """problems/<letter>/problem.json -> {letter: entry}。"""
    result = {}
    problems_dir = os.path.join(contest_folder, "problems")
    if not os.path.isdir(problems_dir):
        return result
    for letter in sorted(os.listdir(problems_dir)):
        entry = load_json(os.path.join(problems_dir, letter, "problem.json"))
        if entry:
            result[letter] = entry
    return result


def make_letter_matcher(problems_map):
    link_to_letter = {}
    id_to_letter = {}
    name_to_letter = {}
    for letter, entry in problems_map.items():
        link = (entry.get("link") or "").rstrip("/")
        if link:
            link_to_letter[link] = letter
            pid = problem_id_from_link(link)
            if pid:
                id_to_letter[pid] = letter
        if entry.get("name"):
            name_to_letter[entry["name"]] = letter

    def letter_for(sub):
        link = (sub.get("problem_link") or "").rstrip("/")
        if link in link_to_letter:
            return link_to_letter[link]
        pid = sub.get("problem_id") or problem_id_from_link(link)
        if pid and pid in id_to_letter:
            return id_to_letter[pid]
        return name_to_letter.get(sub.get("problem_name"), "?")

    return letter_for


def _cell(value):
    text = "-" if value is None or value == "" else str(value)
    return text.replace("|", "\\|")


def _source_file(submissions_dir, sub_id):
    """按 submission_id 找源码文件（problems/<letter>/submissions/<id>.<ext>）。"""
    if not os.path.isdir(submissions_dir):
        return None
    target = str(sub_id)
    for fn in sorted(os.listdir(submissions_dir)):
        if os.path.splitext(fn)[0] == target:
            return fn
    return None


def _code_length(path):
    try:
        with open(path, "r", encoding="utf-8") as f:
            return len(f.read())
    except Exception:
        try:
            return os.path.getsize(path)
        except OSError:
            return None


def _build_submissions_md(contest, submissions, problems_map, letter_for, contest_folder):
    lines = [f"# 赛内提交记录 — {contest.get('name', '?')}", ""]
    if contest.get("start_time") or contest.get("end_time"):
        lines.append(
            f"- 比赛时间：{contest.get('start_time', '?')} ~ {contest.get('end_time', '?')}"
        )
    lines.append(f"- 赛内提交：{len(submissions)} 条（赛后提交已排除）")
    lines.append(f"- 生成时间：{datetime.now(beijing).isoformat(timespec='seconds')}")

    groups = {}
    for sub in submissions:
        groups.setdefault(letter_for(sub), []).append(sub)

    for letter in sorted(groups, key=lambda x: (x == "?", x)):
        entry = problems_map.get(letter, {})
        title = entry.get("name", "?")
        lines.append("")
        lines.append(f"## {letter}. {title}")
        lines.append("")
        lines.append("| 提交ID | 结果 | 语言 | 提交时间 | 用时 | 内存 | 代码长度(字符) | 源码文件 |")
        lines.append("|---|---|---|---|---|---|---|---|")
        subs_sorted = sorted(groups[letter], key=lambda s: s.get("submit_time") or "")
        for sub in subs_sorted:
            sid = sub.get("submission_id")
            sdir = os.path.join(contest_folder, "problems", letter, "submissions")
            fn = _source_file(sdir, sid)
            length = _code_length(os.path.join(sdir, fn)) if fn else None
            src = f"problems/{letter}/submissions/{fn}" if fn else "-"
            lines.append(
                "| " + " | ".join([
                    _cell(sid),
                    _cell(sub.get("status")),
                    _cell(sub.get("language")),
                    _cell(sub.get("submit_time")),
                    _cell(sub.get("time")),
                    _cell(sub.get("memory")),
                    _cell(length),
                    _cell(src),
                ]) + " |"
            )
    return "\n".join(lines).rstrip() + "\n"


def is_protected_contest(contest_folder):
    """受保护比赛（contest.json 的 protected 或 protected-contests.json）不打包。"""
    contest = load_json(os.path.join(contest_folder, "contest.json")) or {}
    if contest.get("protected") is True:
        return True
    central = load_json(os.path.join(REPO_ROOT, "protected-contests.json")) or {}
    names = central if isinstance(central, list) else central.get("protected", [])
    return os.path.basename(os.path.normpath(contest_folder)) in set(names or [])


def build_archive(contest_folder, out_name=ARCHIVE_NAME):
    """生成（或覆盖）比赛目录下的资料 zip，返回 zip 路径；受保护比赛返回 None。"""
    contest_folder = os.path.normpath(contest_folder)
    if is_protected_contest(contest_folder):
        print(f"[archive] Skip protected contest: {contest_folder}")
        return None
    contest = load_json(os.path.join(contest_folder, "contest.json")) or {}
    submissions = load_json(os.path.join(contest_folder, "submissions.json")) or []
    submissions = filter_submissions_before_end(submissions, contest)
    problems_map = problem_letter_map(contest_folder)
    letter_for = make_letter_matcher(problems_map)
    groups = {}
    for sub in submissions:
        groups.setdefault(letter_for(sub), []).append(sub)

    top = os.path.basename(contest_folder)
    zip_path = os.path.join(contest_folder, out_name)
    tmp_path = zip_path + ".tmp"
    submissions_md = _build_submissions_md(
        contest, submissions, problems_map, letter_for, contest_folder
    )

    with zipfile.ZipFile(tmp_path, "w", zipfile.ZIP_DEFLATED) as zf:
        # 根目录资料（跳过原始 submissions.json：用过滤后的版本替代）
        for name in sorted(os.listdir(contest_folder)):
            path = os.path.join(contest_folder, name)
            if not os.path.isfile(path):
                continue
            if name in (out_name, out_name + ".tmp", "submissions.json"):
                continue
            zf.write(path, f"{top}/{name}")
        zf.writestr(f"{top}/submissions.json", json.dumps(submissions, ensure_ascii=False, indent=2))
        zf.writestr(f"{top}/submissions.md", submissions_md)

        # 题目资料 + 赛内提交源码
        for letter in sorted(problems_map):
            pdir = os.path.join(contest_folder, "problems", letter)
            if not os.path.isdir(pdir):
                continue
            for name in sorted(os.listdir(pdir)):
                path = os.path.join(pdir, name)
                if not os.path.isfile(path):
                    continue
                if name.startswith("code."):
                    # 最新代码可能来自赛后提交；赛内源码统一走 submissions/
                    continue
                zf.write(path, f"{top}/problems/{letter}/{name}")
            sdir = os.path.join(pdir, "submissions")
            for sub in sorted(groups.get(letter, []), key=lambda s: s.get("submit_time") or ""):
                fn = _source_file(sdir, sub.get("submission_id"))
                if fn:
                    zf.write(
                        os.path.join(sdir, fn),
                        f"{top}/problems/{letter}/submissions/{fn}",
                    )

    os.replace(tmp_path, zip_path)
    return zip_path


def _all_contest_folders(contests_root="contests"):
    if not os.path.isdir(contests_root):
        return []
    return [
        os.path.join(contests_root, name)
        for name in sorted(os.listdir(contests_root))
        if os.path.isdir(os.path.join(contests_root, name))
    ]


def main(argv=None):
    args = list(sys.argv[1:] if argv is None else argv)
    force = "--force" in args
    args = [a for a in args if not a.startswith("--")]
    if "--all" in (sys.argv[1:] if argv is None else argv):
        folders = [f for f in _all_contest_folders() if os.path.exists(os.path.join(f, "review.md"))]
    else:
        folders = args
    if not folders:
        print("[archive] No contest folder given (or none with review.md for --all).")
        return 1
    raw_args = list(sys.argv[1:] if argv is None else argv)
    commit = "--commit" in raw_args
    built = skipped = failed = 0
    for folder in folders:
        zip_path = os.path.join(folder, ARCHIVE_NAME)
        if os.path.exists(zip_path) and not force:
            skipped += 1
            continue
        try:
            result = build_archive(folder)
            if result is None:
                skipped += 1
                continue
            built += 1
            print(f"[archive] Built {zip_path}")
        except Exception as e:
            failed += 1
            print(f"[archive] Failed for {folder}: {e}")
    print(f"[archive] Built {built}, skipped {skipped} (exists/protected; use --force), failed {failed}.")
    if commit and built:
        _auto_commit()
    return 1 if failed else 0


def _auto_commit():
    """生成资料包后自动 commit+push（仅 deploy 分支）。"""
    try:
        daemon_dir = os.path.dirname(os.path.abspath(__file__))
        if daemon_dir not in sys.path:
            sys.path.insert(0, daemon_dir)
        import daemon
        branch = daemon.git("rev-parse", "--abbrev-ref", "HEAD").stdout.strip()
        if branch != daemon.DEPLOY_BRANCH:
            print(f"[archive] current branch is '{branch}', not '{daemon.DEPLOY_BRANCH}'; skip auto commit/push.")
            return
        daemon.commit_and_push()
    except Exception as e:
        print(f"[archive] auto commit/push failed: {e}")


if __name__ == "__main__":
    sys.exit(main())
