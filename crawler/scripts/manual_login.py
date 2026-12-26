#!/usr/bin/env python3
"""手动登录：人工过 Cloudflare 登录一次，登录态保存在持久化 Chrome profile 中。

服务器（无桌面）用法：
    cd /root/Training-Archive
    xvfb-run -a .venv/bin/python3 crawler/scripts/manual_login.py qoj

重要：这里直接启动 Chrome 二进制（不经过 chromedriver / undetected_chromedriver），
避免 WebDriver 自动化特征导致 Cloudflare 反复挑战；人工登录后再由爬虫复用同一
profile 的 Cookie。

流程：
1. 脚本用持久化 profile（crawler/chrome-profile）启动非 headless Chrome，
   打开登录页，并开放 CDP 调试端口（默认 127.0.0.1:9222）。
2. 本机执行 SSH 隧道：
       ssh -N -L 9222:127.0.0.1:9222 root@8.163.96.91 -i ~/.ssh/keys/aliyun-server.pem
3. 本机 Chrome 打开 chrome://inspect/#devices，在 Configure 里添加
   localhost:9222，点远程标签页的 inspect，在弹出的页面里人工完成登录
   （含 Cloudflare 验证）。
4. 脚本检测到已登录后自动关闭 Chrome（优雅退出，Cookie 落盘）并退出；
   之后 daemon 每次爬取都复用同一 profile 的 Cookie，不再自动填登录页。

脚本会占用 daemon 锁：手动登录期间定时任务自动跳过，不会同时开两个 Chrome
抢同一个 profile。
"""
import argparse
import json
import os
import select
import sys
import tempfile
import time
import urllib.request

REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "../.."))
if REPO_ROOT not in sys.path:
    sys.path.insert(0, REPO_ROOT)

PLATFORMS = {
    "qoj": ("https://qoj.ac/login", "QOJ_USERNAME"),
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


def http_json(url, timeout=3):
    with urllib.request.urlopen(url, timeout=timeout) as resp:
        return json.load(resp)


def cdp_eval(ws_url, expression, timeout=10):
    """在页面里执行 JS；需要 websocket-client（crawler/requirements.txt 已带）。"""
    import websocket

    ws = websocket.create_connection(ws_url, timeout=timeout)
    try:
        ws.send(json.dumps({"id": 1, "method": "Runtime.evaluate",
                            "params": {"expression": expression, "returnByValue": True}}))
        deadline = time.time() + timeout
        while time.time() < deadline:
            msg = json.loads(ws.recv())
            if msg.get("id") == 1:
                return msg.get("result", {}).get("result", {}).get("value")
        return None
    finally:
        ws.close()


def cdp_close_browser(version):
    import websocket

    ws = websocket.create_connection(version["webSocketDebuggerUrl"], timeout=10)
    try:
        ws.send(json.dumps({"id": 1, "method": "Browser.close"}))
        time.sleep(1)
    finally:
        ws.close()


def main():
    args = parse_args()
    os.chdir(REPO_ROOT)

    from dotenv import load_dotenv
    env_file = os.path.join(REPO_ROOT, ".env")
    if os.path.exists(env_file):
        load_dotenv(env_file)

    login_url, username_env = PLATFORMS[args.platform]
    username = os.getenv(username_env, "")

    os.environ["CHROME_HEADLESS"] = "0"
    from crawler.platforms import base
    chrome_binary, _ = base.BaseCrawler._resolve_driver_paths(None)
    profile_dir = args.profile or base._chrome_profile_dir()
    if not chrome_binary or not os.path.exists(chrome_binary):
        print(f"[manual-login] Chrome 不存在：{chrome_binary}")
        return 1
    if not os.environ.get("DISPLAY"):
        print("[manual-login] 没有 DISPLAY；请用 xvfb-run 包裹本命令。")
        return 1

    from filelock import FileLock, Timeout
    lock_path = os.path.join(tempfile.gettempdir(), "training-archive-daemon.lock")
    lock = FileLock(lock_path)
    try:
        lock.acquire(timeout=0)
    except Timeout:
        print("[manual-login] 另一个爬取任务正在运行（daemon 锁被占用）。")
        print("[manual-login] 等它结束再试，或先 systemctl stop training-archive-daemon。")
        return 1

    lock_file = os.path.join(profile_dir, "SingletonLock")
    if os.path.exists(lock_file):
        print(f"[manual-login] 发现 profile 锁 {lock_file}（上次异常退出残留）。")
        print("[manual-login] 请确认没有 Chrome 正在使用该 profile 后删除该文件再重试。")
        lock.release()
        return 1

    os.makedirs(profile_dir, exist_ok=True)
    chrome_args = [
        chrome_binary,
        *base._chrome_launch_args(),
        f"--remote-debugging-port={args.port}",
        "--remote-debugging-host=127.0.0.1",
        "--remote-allow-origins=*",
        f"--user-data-dir={profile_dir}",
        "--no-first-run",
        "--no-default-browser-check",
        "--window-size=1920,1080",
        login_url,
    ]
    log_path = os.path.join(tempfile.gettempdir(), "manual_login_chrome.log")
    log_fh = open(log_path, "ab")
    import subprocess
    proc = subprocess.Popen(chrome_args, stdout=log_fh, stderr=log_fh)
    version_url = f"http://127.0.0.1:{args.port}/json/version"
    version = None
    for _ in range(40):
        time.sleep(1)
        try:
            version = http_json(version_url)
            break
        except Exception:
            if proc.poll() is not None:
                break
    if not version:
        print(f"[manual-login] Chrome CDP 端口未就绪（见 {log_path}）。")
        proc.terminate()
        lock.release()
        return 1

    print("[manual-login] Chrome 已启动，登录页：", login_url)
    print(f"[manual-login] 1) 本机执行：ssh -N -L {args.port}:127.0.0.1:{args.port} root@<服务器> -i <key>")
    print("[manual-login] 2) 本机 Chrome 打开 chrome://inspect/#devices，Configure 里添加")
    print(f"[manual-login]    localhost:{args.port}，点远程页面的 inspect 人工完成登录。")
    print("[manual-login] 3) 登录成功后本脚本会自动退出（也可直接按 Enter 结束）。", flush=True)

    deadline = time.time() + args.timeout
    logged_in = False
    while time.time() < deadline:
        if proc.poll() is not None:
            print("[manual-login] Chrome 已退出。")
            break
        try:
            targets = http_json(f"http://127.0.0.1:{args.port}/json/list")
            pages = [t for t in targets if t.get("type") == "page"]
            for page in pages:
                if not page.get("webSocketDebuggerUrl"):
                    continue
                expr = (
                    "JSON.stringify({title: document.title, href: location.href,"
                    " html: document.documentElement.outerHTML.slice(0, 4000)})"
                )
                raw = cdp_eval(page["webSocketDebuggerUrl"], expr)
                if not raw:
                    continue
                info = json.loads(raw)
                if username and username in (info.get("html") or ""):
                    logged_in = True
                    print(f"[manual-login] 检测到登录成功（{info.get('href', '')}）。")
                    break
            if logged_in:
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

    try:
        cdp_close_browser(version)
    except Exception:
        pass
    try:
        proc.wait(timeout=10)
    except Exception:
        proc.terminate()
    lock.release()

    if logged_in:
        print("[manual-login] 已检测到登录成功，登录态已写入 profile。")
        print("[manual-login] 后续爬取会复用该登录态。", flush=True)
        return 0
    print("[manual-login] 未检测到登录成功（超时或手动结束）。", flush=True)
    return 2


if __name__ == "__main__":
    sys.exit(main())
