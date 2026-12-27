#!/usr/bin/env python3
"""Training-Archive 统一入口：自动使用项目 .venv、自动非无头（必要时 xvfb-run）。

首次使用请先准备环境：
    python3 ta.py setup

常用命令：
    python3 ta.py run            前台守护进程主循环（等价于 daemon.py run）
    python3 ta.py sync           同步订阅（历史/过期立即爬，未来写入闹钟）
    python3 ta.py incremental    提交增量同步
    python3 ta.py fire           闹钟到点触发
    python3 ta.py remind         赛前提醒检查
    python3 ta.py status         查看 daemon 状态
    python3 ta.py log 100        查看最近 100 行 daemon 日志
    python3 ta.py login qoj      手动登录（非无头 Chrome + CDP，自动 xvfb）
    python3 ta.py install [--system] [--xvfb]   注册开机自启服务
    python3 ta.py uninstall [--system]          注销开机自启服务
    python3 ta.py install-qqbot [--system]      注册 QQ 群机器人服务
    python3 ta.py task --contests-only --links <url>   direct scheduled_task 参数
    python3 ta.py report --links <url>          为指定订阅链接生成复盘报告
    python3 ta.py report "contests/<文件夹>"    为指定比赛文件夹生成复盘报告
    python3 ta.py report --all                  补生成全部缺 review 的已结束比赛（需显式确认）
    # report 成功后会在 deploy 分支自动 commit+push（加 --no-commit 可跳过）
    python3 ta.py pack "contests/<文件夹>"      生成 submissions.zip（仅赛内提交记录，不含题面/题解）
    python3 ta.py pack --all [--force]          为所有已有 review 的比赛补生成资料包
    python3 ta.py qq-share --links <url>        QQ 群分享
    python3 ta.py qq-bot run|once               QQ 机器人前台运行
    python3 ta.py e2e check|unit|offline|live|service|events   端到端测试
    python3 ta.py test [pytest 参数]            爬虫单元测试
    python3 ta.py setup [--dev]                 创建 .venv 并安装依赖

设计约定：
- 自动使用项目根目录 .venv 的 Python（Windows 为 .venv/Scripts/python.exe）。
- 浏览器一律按非无头运行（CHROME_HEADLESS 被强制为 0）；在无桌面的 Linux 上
  自动用 xvfb-run -a 包裹，不需要手动安装 / 设置 DISPLAY。
  需要强制 headless（仅调试用）可直接调用 Crawler 代码并设 CHROME_HEADLESS=1。
"""
import os
import shutil
import subprocess
import sys

REPO_ROOT = os.path.dirname(os.path.abspath(__file__))

# 子命令 -> crawler/scripts 下的脚本名（空参数表示原样透传）
SCRIPTS = {
    "run": "daemon.py",
    "sync": "daemon.py",
    "fire": "daemon.py",
    "incremental": "daemon.py",
    "remind": "daemon.py",
    "status": "daemon.py",
    "log": "daemon.py",
    "install": "daemon.py",
    "uninstall": "daemon.py",
    "install-qqbot": "daemon.py",
    "uninstall-qqbot": "daemon.py",
    "login": "manual_login.py",
    "task": "scheduled_task.py",
    "report": "report.py",
    "pack": "contest_archive.py",
    "qq-share": "qq_share.py",
    "qq-bot": "qq_bot.py",
    "alarm": "alarm.py",
    "clean-log": "clean-log.py",
    "e2e": "e2e_test.py",
}

# 这些命令会启动浏览器，需要显示（Linux 无 DISPLAY 时自动 xvfb-run）
NEED_DISPLAY = {"run", "sync", "fire", "incremental", "remind", "login", "task", "e2e"}


def venv_python():
    "返回项目 .venv 的解释器路径；不存在返回 None。"
    candidates = [
        os.path.join(REPO_ROOT, ".venv", "bin", "python"),
        os.path.join(REPO_ROOT, ".venv", "bin", "python3"),
        os.path.join(REPO_ROOT, ".venv", "Scripts", "python.exe"),
    ]
    for p in candidates:
        if os.path.exists(p):
            return p
    return None


def in_venv(py):
    try:
        return os.path.realpath(sys.executable) == os.path.realpath(py)
    except OSError:
        return False


def setup_env(dev=False):
    venv_dir = os.path.join(REPO_ROOT, ".venv")
    py = venv_python()
    if not py:
        print("创建 .venv ...")
        subprocess.check_call([sys.executable, "-m", "venv", venv_dir])
        py = venv_python()
    if not py:
        print("无法创建 .venv，请确认 Python 3 可用。")
        return 1
    reqs = [os.path.join(REPO_ROOT, "crawler", "requirements.txt")]
    if dev:
        reqs.append(os.path.join(REPO_ROOT, "crawler", "requirements-dev.txt"))
    print("安装依赖 ...")
    for req in reqs:
        subprocess.check_call([py, "-m", "pip", "install", "-r", req])
    print("完成。之后直接运行：python3 ta.py <命令>")
    return 0


def print_usage():
    print(__doc__)


def ensure_display(args):
    """Linux 无 DISPLAY 时用 xvfb-run 重新执行自身（仅需浏览器的命令）。"""
    if not args or args[0] not in NEED_DISPLAY:
        return
    if not sys.platform.startswith("linux") or os.environ.get("DISPLAY"):
        return
    xvfb = shutil.which("xvfb-run")
    if not xvfb:
        print(
            "[错误] 当前没有 DISPLAY，且找不到 xvfb-run。",
            "请安装 xvfb（如 sudo apt install xvfb）后再运行，或设置 DISPLAY。",
            file=sys.stderr,
        )
        raise SystemExit(1)
    os.environ["CHROME_HEADLESS"] = "0"
    os.execvp(xvfb, [xvfb, "-a", sys.executable, os.path.abspath(__file__), *args])


def main(argv):
    args = argv[1:]
    if not args or args[0] in ("-h", "--help", "help"):
        print_usage()
        return 0

    cmd, rest = args[0], args[1:]

    if cmd == "setup":
        return setup_env(dev="--dev" in rest)

    py = venv_python()
    if not py:
        print("[错误] 找不到项目 .venv。请先运行：python3 ta.py setup", file=sys.stderr)
        return 1
    if not in_venv(py):
        env = dict(os.environ)
        env["CHROME_HEADLESS"] = "0"
        os.execve(py, [py, os.path.abspath(__file__), *args], env)

    # 统一强制非无头（不保留默认 headless 入口）
    os.environ["CHROME_HEADLESS"] = "0"
    ensure_display(args)

    if cmd == "test":
        return subprocess.call(
            [py, "-m", "pytest", os.path.join(REPO_ROOT, "crawler", "tests"), *rest],
            cwd=REPO_ROOT,
        )

    script = SCRIPTS.get(cmd)
    if script is None:
        print(f"未知命令：{cmd}", file=sys.stderr)
        print_usage()
        return 2
    script_path = os.path.join(REPO_ROOT, "crawler", "scripts", script)

    if cmd in ("login",) and not rest:
        rest = ["qoj"]
    if cmd in ("report", "pack") and "--no-commit" not in rest:
        # 手动生成 review / 资料包后与 daemon 流程一致：在 deploy 分支自动 commit+push
        rest = [*rest, "--commit"]
    if cmd == "install" and sys.platform.startswith("linux") and shutil.which("xvfb-run"):
        # Linux 服务默认用 xvfb-run 包裹，避免无 DISPLAY 时非无头 Chrome 起不来
        if "--xvfb" not in rest:
            rest = [*rest, "--xvfb"]

    return subprocess.call([py, script_path, cmd, *rest] if script == "daemon.py"
                           else [py, script_path, *rest], cwd=REPO_ROOT)


if __name__ == "__main__":
    sys.exit(main(sys.argv))
