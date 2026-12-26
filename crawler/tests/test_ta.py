"""统一入口脚本 ta.py 的单元测试。"""

import importlib.util
import os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
spec = importlib.util.spec_from_file_location("ta_cli", os.path.join(ROOT, "ta.py"))
ta = importlib.util.module_from_spec(spec)
spec.loader.exec_module(ta)


def test_every_command_points_to_existing_script():
    for cmd, script in ta.SCRIPTS.items():
        path = os.path.join(ROOT, "crawler", "scripts", script)
        assert os.path.exists(path), f"{cmd} -> {script} missing"


def test_browser_commands_need_display():
    for cmd in ("run", "sync", "fire", "incremental", "remind", "login", "task", "e2e"):
        assert cmd in ta.NEED_DISPLAY


def test_venv_python_missing(monkeypatch, tmp_path):
    monkeypatch.setattr(ta, "REPO_ROOT", str(tmp_path))
    assert ta.venv_python() is None


def test_venv_python_posix(monkeypatch, tmp_path):
    py = tmp_path / ".venv" / "bin" / "python"
    py.parent.mkdir(parents=True)
    py.write_text("")
    monkeypatch.setattr(ta, "REPO_ROOT", str(tmp_path))
    assert ta.venv_python() == str(py)


def test_venv_python_windows(monkeypatch, tmp_path):
    py = tmp_path / ".venv" / "Scripts" / "python.exe"
    py.parent.mkdir(parents=True)
    py.write_text("")
    monkeypatch.setattr(ta, "REPO_ROOT", str(tmp_path))
    assert ta.venv_python() == str(py)


def test_setup_creates_venv_when_missing(monkeypatch, tmp_path):
    calls = []
    monkeypatch.setattr(ta, "REPO_ROOT", str(tmp_path))
    monkeypatch.setattr(ta, "sys", ta.sys)
    monkeypatch.setattr(ta.subprocess, "check_call", lambda cmd: calls.append(cmd))
    # python 创建不了 venv 时 venv_python 仍为 None，返回 1 提示
    assert ta.setup_env() == 1
    assert calls and "-m" in calls[0] and "venv" in calls[0]


def test_usage_lists_entry_points(capsys):
    ta.print_usage()
    out = capsys.readouterr().out
    for word in ("ta.py setup", "ta.py sync", "ta.py login", "xvfb-run"):
        assert word in out
