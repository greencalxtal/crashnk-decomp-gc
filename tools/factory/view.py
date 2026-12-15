#!/usr/bin/env python3
"""Follow a worker log in readable form (stream-json from Claude, plain text otherwise)."""
import json
import os
import sys
import time

ESC = "\033[{}m"


def show(line):
    s = line.strip()
    if not s.startswith("{"):
        print(line, end="")
        return
    try:
        d = json.loads(s)
    except ValueError:
        print(line, end="")
        return
    t = d.get("type")
    if t == "assistant":
        for c in d["message"].get("content", []):
            if c.get("type") == "text" and c["text"].strip():
                print(ESC.format(36) + "» " + c["text"].strip() + ESC.format(0))
            elif c.get("type") == "tool_use":
                i = c.get("input", {})
                arg = i.get("command") or i.get("file_path") or i.get("pattern") or json.dumps(i)[:200]
                print(ESC.format(33) + f"⚙ {c['name']}: " + ESC.format(0) + str(arg).splitlines()[0][:220])
    elif t == "result":
        print(ESC.format(32) + f"■ fin: {d.get('subtype')} turns={d.get('num_turns')}" + ESC.format(0))


def main(path):
    while not os.path.exists(path):
        time.sleep(1)
    with open(path, errors="replace") as f:
        while True:
            line = f.readline()
            if line:
                show(line)
            else:
                time.sleep(1)


if __name__ == "__main__":
    main(sys.argv[1])
