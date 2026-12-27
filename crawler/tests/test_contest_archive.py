"""资料打包 contest_archive 单元测试。"""
import json
import os
import zipfile

from crawler.scripts import contest_archive


def _make_contest(tmp_path, protected=False):
    folder = tmp_path / "contests" / "2026-01-01 Test Contest"
    (folder / "problems" / "A" / "submissions").mkdir(parents=True)
    (folder / "problems" / "B" / "submissions").mkdir(parents=True)
    (folder / "contest.json").write_text(json.dumps({
        "name": "Test Contest", "date": "2026-01-01", "platform": "qoj",
        "start_time": "2026-01-01T08:00:00+08:00",
        "end_time": "2026-01-01T12:00:00+08:00",
        "link": "https://qoj.ac/contest/1",
        **({"protected": True} if protected else {}),
    }), encoding="utf-8")
    subs = [
        {"submission_id": "#1", "status": "AC", "language": "C++17",
         "time": "10ms", "memory": "1024kb",
         "problem_link": "https://qoj.ac/problem/1",
         "submit_time": "2026-01-01T09:00:00+08:00"},
        {"submission_id": "#2", "status": "AC", "language": "C++17",
         "problem_link": "https://qoj.ac/problem/2",
         "submit_time": "2026-01-01T15:00:00+08:00"},
    ]
    (folder / "submissions.json").write_text(json.dumps(subs), encoding="utf-8")
    (folder / "Statements (en).pdf").write_bytes(b"%PDF-1.4")
    (folder / "review.md").write_text("# review", encoding="utf-8")
    for letter, pid, name in (("A", "1", "Sum"), ("B", "2", "Hard")):
        pdir = folder / "problems" / letter
        (pdir / "problem.json").write_text(json.dumps({
            "name": name, "link": f"https://qoj.ac/problem/{pid}"}), encoding="utf-8")
        (pdir / "statement.md").write_text(f"## {letter}. {name}\n", encoding="utf-8")
    (folder / "problems" / "A" / "submissions" / "#1.cpp").write_text("int main(){}", encoding="utf-8")
    (folder / "problems" / "A" / "code.cpp").write_text("post contest code", encoding="utf-8")
    (folder / "problems" / "B" / "submissions" / "#2.cpp").write_text("post", encoding="utf-8")
    return folder


def test_build_archive_contains_in_window_only(tmp_path):
    folder = _make_contest(tmp_path)
    path = contest_archive.build_archive(str(folder))
    assert path == str(folder / contest_archive.ARCHIVE_NAME)
    with zipfile.ZipFile(path) as zf:
        names = set(zf.namelist())
        top = "2026-01-01 Test Contest"
        assert f"{top}/contest.json" in names
        assert f"{top}/submissions.md" in names
        # 只保留提交记录：题面/PDF/题解/review 等资料不打包
        assert not any(n.endswith(".pdf") for n in names)
        assert f"{top}/Statements (en).pdf" not in names
        assert f"{top}/review.md" not in names
        assert f"{top}/problems/A/statement.md" not in names
        assert f"{top}/problems/A/problem.json" not in names
        assert f"{top}/problems/A/code.cpp" not in names
        # 根 submissions.json 是过滤后的（只含赛内 #1）
        filtered = json.loads(zf.read(f"{top}/submissions.json"))
        assert [s["submission_id"] for s in filtered] == ["#1"]
        # 赛内源码在，赛后源码不在
        assert f"{top}/problems/A/submissions/#1.cpp" in names
        assert f"{top}/problems/B/submissions/#2.cpp" not in names
        md = zf.read(f"{top}/submissions.md").decode("utf-8")
        assert "#1" in md and "#2" not in md
        assert "代码长度" in md and "用时" in md and "内存" in md and "结果" in md
        assert "AC" in md and "10ms" in md and "1024kb" in md


def test_protected_contest_skipped(tmp_path):
    folder = _make_contest(tmp_path, protected=True)
    assert contest_archive.build_archive(str(folder)) is None
    assert not (folder / contest_archive.ARCHIVE_NAME).exists()
