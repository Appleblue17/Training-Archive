#!/usr/bin/env python3
"""手动登录：人工过 Cloudflare 登录一次，登录态保存在持久化 Chrome profile 中。

服务器（无桌面）用法：
    cd /root/Training-Archive
    xvfb-run -a .venv/bin/python3 crawler/scripts/manual_login.py qoj

流程：
1. 脚本用持久化 profile（crawler/chrome-profile）启动非 headless Chrome，
   打开登录页，并开放 CDP 调试端口（默认 127.0.0.1:9222）。
2. 本机执行 SSH 隧道：
       ssh -N -L 9222:127.0.0.1:9222 root@8.163.96.91 -i ~/.ssh/keys/aliyun-server.pem
3. 本机 Chrome 打开 chrome://inspect/#devices，在 Configure 里添加
   localhost:9222，点远程标签页的 inspect，在弹出的页面里人工完成登录
   （含 Cloudflare 验证）。
4. 脚本检测到已登录后自动退出；之后 daemon 每次爬取都复用同一 profile 的
   Cookie，不再自动填登录页。

脚本会占用 daemon 锁：手动登录期间定时任务自动跳过，不会同时开两个 Chrome
抢同一个 profile。
"""
import argparse
import os
import select
import sys
import tempfile
import time

REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "../.."))
if REPO_ROOT not in sys.path:
    sys.path.insert(0, REPO_ROOT)

PLATFORMS = {
    "qoj": ("crawler.platforms.qoj.qoj", "QOJCrawler", "https://qoj.ac/login", "QOJ_USERNAME"),
}


def parse_args():
    parser = argparse.ArgumentParser(description="Manual login with persistent Chrome profile")
    parser.add_argument("platform", nargs="?", default="qoj", choices=sorted(PLATFORMS))
    parser.add_argument("--port", type=int, default=9222, help="CDP debug port (default 9222)")
    parser.add_argument("--profile", default=None, help="Chrome profile dir (default crawler/chrome-profile)")
    parser.add_argument("--timeout", type=int, default=1800, help="wait timeout in seconds (default 1800)")
    return parser.parse_args()


def stdin_ready():
    """在本机终端按 Enter 也能提前结束（便于登录成功但检测不到时手动收尾）。

    非交互式运行（nohup / 后台重定向，stdin 为 /dev/null）时 select 会立刻返回
    EOF 可读，必须用 isatty 排除，否则脚本会一启动就退出。
    """
    try:
        if not sys.stdin.isatty():
            return False
        return bool(select.select([sys.stdin], [], [], 0)[0])
    except Exception:
        return False


def main():
    args = parse_args()
    os.chdir(REPO_ROOT)

    from dotenv import load_dotenv
    env_file = os.path.join(REPO_ROOT, ".env")
    if os.path.exists(env_file):
        load_dotenv(env_file)

    os.environ["CHROME_HEADLESS"] = "0"
    os.environ["CHROME_DEBUG_PORT"] = str(args.port)
    if args.profile:
        os.environ["CHROME_PROFILE_DIR"] = args.profile

    module_path, class_name, login_url, username_env = PLATFORMS[args.platform]
    import importlib
    crawler_cls = getattr(importlib.import_module(module_path), class_name)

    from filelock import FileLock, Timeout
    lock_path = os.path.join(tempfile.gettempdir(), "training-archive-daemon.lock")
    lock = FileLock(lock_path)
    try:
        lock.acquire(timeout=0)
    except Timeout:
        print("[manual-login] 另一个爬取任务正在运行（daemon 锁被占用）。")
        print("[manual-login] 等它结束再试，或先 systemctl stop training-archive-daemon。")
        return 1

    crawler = None
    try:
        crawler = crawler_cls()
        crawler.driver.get(login_url)
        username = os.getenv(username_env, "")
        print("[manual-login] Chrome 已启动，登录页：", login_url)
        print(f"[manual-login] 1) 本机执行：ssh -N -L {args.port}:127.0.0.1:{args.port} root@<服务器> -i <key>")
        print("[manual-login] 2) 本机 Chrome 打开 chrome://inspect/#devices，Configure 里添加")
        print(f"[manual-login]    localhost:{args.port}，点远程页面的 inspect 人工完成登录。")
        print("[manual-login] 3) 登录成功后本脚本会自动退出（也可直接按 Enter 结束）。", flush=True)

        deadline = time.time() + args.timeout
        logged_in = False
        while time.time() < deadline:
            try:
                page = crawler.driver.page_source or ""
                if username and username in page:
                    logged_in = True
                    break
            except Exception:
                pass
            if stdin_ready():
                try:
                    sys.stdin.readline()
                except Exception:
                    pass
                break
            time.sleep(3)

        if logged_in:
            print("[manual-login] 已检测到登录成功，登录态已写入 profile。")
            print("[manual-login] 现在可以重启 daemon，后续爬取会复用该登录态。", flush=True)
            return 0
        print("[manual-login] 未检测到登录成功（超时或手动结束）。", flush=True)
        return 2
    finally:
        if crawler is not None:
            try:
                crawler.finish()
            except Exception:
                pass
        lock.release()


if __name__ == "__main__":
    sys.exit(main())
