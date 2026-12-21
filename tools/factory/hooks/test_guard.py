"""Self-check of guard.py: `python3 tools/factory/hooks/test_guard.py`."""
import json
import subprocess
import sys
import tempfile
from pathlib import Path


def denied(cmd, cwd):
    out = subprocess.run([sys.executable, Path(__file__).with_name("guard.py")], capture_output=True, text=True,
                         input=json.dumps({"tool_name": "Bash", "tool_input": {"command": cmd}, "cwd": cwd}))
    assert not out.stderr, out.stderr
    return "deny" in out.stdout


with tempfile.TemporaryDirectory() as repo:
    def git(*args):
        subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t", *args], cwd=repo, check=True, capture_output=True)

    git("init", "-q")
    git("commit", "-q", "--allow-empty", "-m", "base")
    git("update-ref", "refs/remotes/origin/main", "HEAD")
    (Path(repo) / "PLAN.md").write_text("x")
    git("add", "-A")
    git("commit", "-q", "-m", "docs")
    assert not denied("git push origin main", repo)
    (Path(repo) / "src").mkdir()
    (Path(repo) / "src/a.c").write_text("x")
    git("add", "-A")
    git("commit", "-q", "-m", "code")
    assert denied("GH_TOKEN=x git push origin main 2>&1 | tail -1", repo)
    assert denied(f"cd {repo} && git push origin HEAD:main", "/")
    assert denied(f"git -C {repo} push origin HEAD:main", "/")
    git("branch", "-M", "main")
    assert denied("git push", repo)                        # current branch is main
    assert denied("git push origin HEAD 2>&1", repo)
    assert denied("git push -u origin +main", repo)
    assert not denied("git push origin factory/j1", repo)
    assert not denied("git push origin main:factory/j1", repo)
    assert not denied("git log origin/main", repo)
    assert denied("tools/factory/fac start", repo)
    assert not denied("tools/factory/fac run --dry-run", repo)
    assert not denied("tools/factory/fac claim 3", repo)
    git("update-ref", "refs/remotes/origin/main", "HEAD")
    git("reset", "-q", "--hard", "HEAD~2")
    assert not denied("git push origin main", repo)       # behind origin: nothing of ours to push
    assert denied("cd x && tools/factory/fac restart", repo)
    assert not denied("python3 - <<E\ns.replace('tools/factory/fac start', '')\nE", repo)
print("ok")
