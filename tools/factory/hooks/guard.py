#!/usr/bin/env python3
"""PreToolUse guard: refuse the reads that blew up past sessions' context.

- docs/EQUIVALENT.md is ~100k tokens: grep it instead of reading it whole.
- Screenshots over 300 KB: downscale before reading.
"""
import json
import os
import re
import sys

EQUIV = re.compile(r"(^|[\s;&|(])(cat|less|more|bat|head\s+-n\s*\d{4,}|sed\s+-n\s+'?1,\$?p)\s+[^;&|]*docs/EQUIVALENT\.md")
IMG = (".png", ".jpg", ".jpeg", ".xwd", ".bmp")


def deny(reason):
    print(json.dumps({"hookSpecificOutput": {
        "hookEventName": "PreToolUse", "permissionDecision": "deny",
        "permissionDecisionReason": reason}}))
    sys.exit(0)


def main():
    try:
        d = json.load(sys.stdin)
    except ValueError:
        return
    tool, inp = d.get("tool_name"), d.get("tool_input") or {}
    if tool == "Bash" and EQUIV.search(inp.get("command", "")):
        deny("docs/EQUIVALENT.md is ~100k tokens. Use `grep -n <unit|function> docs/EQUIVALENT.md` instead.")
    if tool == "Read":
        p = inp.get("file_path", "")
        if p.endswith("docs/EQUIVALENT.md") and not inp.get("limit"):
            deny("docs/EQUIVALENT.md is ~100k tokens. Grep it, or Read with offset/limit.")
        if p.lower().endswith(IMG) and os.path.exists(p) and os.path.getsize(p) > 300_000:
            deny(f"{p} is {os.path.getsize(p) // 1024} KB. Downscale first, e.g. "
                 f"`convert '{p}' -resize 40% /tmp/small.png`, then read the small copy.")


if __name__ == "__main__":
    main()
