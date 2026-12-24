#!/usr/bin/env python3
"""PreToolUse guard: refuse what went wrong in past sessions.

- docs/EQUIVALENT.md is ~100k tokens: grep it instead of reading it whole.
- Screenshots over 300 KB: downscale before reading.
- Pushing build inputs to main by hand: 24 ungated merges went out that way on
  2026-12-20.  Branches go in through `fac submit` + `fac integrate`.
- Starting the headless daemon: automation lives in Claude Desktop since 2026-12-20.
"""
import json
import os
import re
import subprocess
import sys

EQUIV = re.compile(r"(^|[\s;&|(])(cat|less|more|bat|head\s+-n\s*\d{4,}|sed\s+-n\s+'?1,\$?p)\s+[^;&|]*docs/EQUIVALENT\.md")
PUSH = re.compile(r"\bgit\s+(?:-C\s+(\S+)\s+)?push\b([^;&|\n]*)")
CD = re.compile(r"\bcd\s+([^\s;&|]+)")
DAEMON = re.compile(r"(?m)(?:^|[;&|(])\s*(?:[^\s'\"]*/)?fac\s+(start|restart|watchdog|run)\b(?!\s+--dry-run)")
BUILD_INPUTS = ["src", "include", "asm", "config", "configure.py"]
IMG = (".png", ".jpg", ".jpeg", ".xwd", ".bmp")


def deny(reason):
    print(json.dumps({"hookSpecificOutput": {
        "hookEventName": "PreToolUse", "permissionDecision": "deny",
        "permissionDecisionReason": reason}}))
    sys.exit(0)


def ungated(cmd, cwd):
    """Build inputs that `cmd` would push to main."""
    m = PUSH.search(cmd)
    if not m:
        return []
    for d in CD.findall(cmd[:m.start()]) + [m.group(1) or "."]:
        cwd = os.path.join(cwd, os.path.expanduser(d.strip("'\"")))
    cwd = cwd if os.path.isdir(cwd) else None
    words = [w for w in m.group(2).split() if not w.startswith("-") and not re.search(r"[<>]", w)]
    # no refspec (bare `git push`, `git push origin`) pushes the current branch
    dsts = {r.lstrip("+").split(":")[-1].removeprefix("refs/heads/") for r in words[1:] or ["HEAD"]}
    if "HEAD" in dsts:
        dsts.add(subprocess.run(["git", "rev-parse", "--abbrev-ref", "HEAD"], cwd=cwd,
                                capture_output=True, text=True).stdout.strip())
    if "main" not in dsts:
        return []
    r = subprocess.run(["git", "diff", "--name-only", "origin/main...HEAD", "--", *BUILD_INPUTS],
                       cwd=cwd, capture_output=True, text=True)
    return r.stdout.split()


def main():
    try:
        d = json.load(sys.stdin)
    except ValueError:
        return
    tool, inp = d.get("tool_name"), d.get("tool_input") or {}
    if tool == "Bash" and EQUIV.search(inp.get("command", "")):
        deny("docs/EQUIVALENT.md is ~100k tokens. Use `grep -n <unit|function> docs/EQUIVALENT.md` instead.")
    if tool == "Bash" and DAEMON.search(inp.get("command", "")):
        deny("The headless daemon is retired: use `fac claim`, subagents, `fac finish` and `fac integrate` (tools/factory/README.md).")
    if tool == "Bash" and (files := ungated(inp.get("command", ""), d.get("cwd") or ".")):
        deny(f"{len(files)} build inputs would reach main without the gate ({files[0]}...). Commit them on a branch, "
             "then `tools/factory/fac submit <branch>` and `tools/factory/fac integrate`.")
    if tool == "Read":
        p = inp.get("file_path", "")
        if p.endswith("docs/EQUIVALENT.md") and not inp.get("limit"):
            deny("docs/EQUIVALENT.md is ~100k tokens. Grep it, or Read with offset/limit.")
        if p.lower().endswith(IMG) and os.path.exists(p) and os.path.getsize(p) > 300_000:
            deny(f"{p} is {os.path.getsize(p) // 1024} KB. Downscale first, e.g. "
                 f"`convert '{p}' -resize 40% /tmp/small.png`, then read the small copy.")


if __name__ == "__main__":
    main()
