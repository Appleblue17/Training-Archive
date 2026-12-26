"""持久化 Chrome profile / 手动登录相关测试。"""

import os

from crawler.platforms import base
from crawler.platforms.qoj.qoj import QOJCrawler


def test_profile_default_path(monkeypatch):
    monkeypatch.delenv("CHROME_PROFILE_DIR", raising=False)
    assert base._chrome_profile_dir() == os.path.abspath("crawler/chrome-profile")


def test_profile_env_override(monkeypatch, tmp_path):
    monkeypatch.setenv("CHROME_PROFILE_DIR", str(tmp_path / "p"))
    assert base._chrome_profile_dir() == str(tmp_path / "p")


def test_profile_can_be_disabled(monkeypatch):
    for value in ("0", "off", "false", "no", ""):
        monkeypatch.setenv("CHROME_PROFILE_DIR", value)
        assert base._chrome_profile_dir() is None


def test_debug_port_env(monkeypatch):
    monkeypatch.delenv("CHROME_DEBUG_PORT", raising=False)
    assert base._chromedriver_debug_port() is None
    monkeypatch.setenv("CHROME_DEBUG_PORT", "9222")
    assert base._chromedriver_debug_port() == "9222"


def test_init_driver_uses_persistent_profile(monkeypatch, tmp_path):
    captured = {}

    class FakeDriver:
        def set_page_load_timeout(self, t):
            pass

    def fake_chrome(**kwargs):
        captured.update(kwargs)
        return FakeDriver()

    monkeypatch.setattr(base.uc, "Chrome", fake_chrome)
    monkeypatch.setenv("CHROME_PROFILE_DIR", str(tmp_path / "profile"))
    monkeypatch.setenv("CHROME_DEBUG_PORT", "9333")
    monkeypatch.setenv("CHROME_HEADLESS", "0")
    monkeypatch.setattr(os, "geteuid", lambda: 1000, raising=False)

    c = QOJCrawler.__new__(QOJCrawler)
    c.driver = None
    c.download_dir = str(tmp_path / "downloads")
    c.log = lambda *a, **k: None
    base.BaseCrawler.init_driver(c)

    assert captured["user_data_dir"] == str(tmp_path / "profile")
    # 端口必须走 uc.Chrome(port=...)，否则会被 uc 自己追加的随机端口覆盖
    assert captured["port"] == 9333


def test_login_reuses_persistent_session(monkeypatch):
    c = QOJCrawler.__new__(QOJCrawler)
    c.log = lambda *a, **k: None
    c.is_logged_in = lambda: True
    called = []
    c.try_login_with_password = lambda u, p: called.append("password")
    monkeypatch.setenv("QOJ_USERNAME", "someone")
    monkeypatch.setenv("QOJ_PASSWORD", "secret")
    c.login()
    assert c.username == "someone"
    assert called == []


def test_login_falls_back_to_password(monkeypatch):
    c = QOJCrawler.__new__(QOJCrawler)
    c.log = lambda *a, **k: None
    c.is_logged_in = lambda: False
    called = []
    c.try_login_with_password = lambda u, p: called.append((u, p))
    monkeypatch.setenv("QOJ_USERNAME", "someone")
    monkeypatch.setenv("QOJ_PASSWORD", "secret")
    c.login()
    assert called == [("someone", "secret")]


def test_login_without_password_when_logged_out(monkeypatch):
    c = QOJCrawler.__new__(QOJCrawler)
    logs = []
    c.log = lambda level, msg, *a, **k: logs.append((level, msg))
    c.is_logged_in = lambda: False
    monkeypatch.setenv("QOJ_USERNAME", "someone")
    monkeypatch.delenv("QOJ_PASSWORD", raising=False)
    c.login()
    assert any(level == "fatal" and "manual_login" in msg for level, msg in logs)

def test_login_uses_session_cookie(monkeypatch):
    c = QOJCrawler.__new__(QOJCrawler)
    c.log = lambda *a, **k: None
    c.is_logged_in = lambda: False
    used = []
    c.try_login_with_session_cookie = lambda v: (used.append(v) or True)
    c.try_login_with_password = lambda u, p: None
    monkeypatch.setenv("QOJ_USERNAME", "someone")
    monkeypatch.setenv("QOJ_PASSWORD", "secret")
    monkeypatch.setenv("QOJ_SESSION_COOKIE", "abc123")
    c.login()
    assert used == ["abc123"]


def test_login_falls_back_to_password_when_cookie_fails(monkeypatch):
    c = QOJCrawler.__new__(QOJCrawler)
    c.log = lambda *a, **k: None
    c.is_logged_in = lambda: False
    c.try_login_with_session_cookie = lambda v: False
    called = []
    c.try_login_with_password = lambda u, p: called.append((u, p))
    monkeypatch.setenv("QOJ_USERNAME", "someone")
    monkeypatch.setenv("QOJ_PASSWORD", "secret")
    monkeypatch.setenv("QOJ_SESSION_COOKIE", "bad")
    c.login()
    assert called == [("someone", "secret")]
