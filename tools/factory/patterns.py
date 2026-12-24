#!/usr/bin/env python3
"""What factory workers repeat: mined from their Claude Code transcripts, no tokens spent.

    patterns.py               # the last coordinator session with workers, next to the one before
    patterns.py <id> [<id>]   # these sessions (a prefix of the id is enough), newest first

Per session: cost per job, then the commands and the refusals that most jobs share, with
names and numbers masked so that equal ones add up.  A line that many jobs share is a
candidate for the card, a script or the brief (.claude/skills/factory-patterns).
"""
import json
import re
import sys
from collections import Counter, defaultdict
from datetime import datetime
from pathlib import Path

from common import MAIN_CHECKOUT

LOGS = Path.home() / ".claude/projects"
KINDS = [("read card, brief, docs", r"cards/j|brief/|AGENTS\.md|\bdocs/"),
         ("unit.py --help or source", r"unit\.py (?:\w+ )?(?:--help|-h)|(?:cat|sed|head|grep|awk)\b[^|;&]*factory/unit\.py"),
         ("unit.py add", r"unit\.py add"), ("unit.py done", r"unit\.py done"), ("unit.py check", r"unit\.py check"),
         ("diffcheck by hand", r"diffcheck/run"), ("audit by hand", r"audit_equiv"), ("align", r"ai_instr_align"),
         ("draft", r"draft_unit"), ("ai_context / lookup", r"ai_context|ai_lookup"), ("ninja", r"\bninja\b"),
         ("inline python", r"python3? (?:-c|- ?<<|<<)"), ("splits / symbols lookup", r"splits\w*\.txt|symbols\w*\.txt"),
         ("search src / include", r"(?:grep|rg)\b.*(?:src|include)\b"), ("retail asm", r"\.endfn|/asm/"),
         ("git", r"\bgit\b"), ("write source", r"cat >|<<|sed -i")]
FAILED = re.compile(r"not committed|refus|overlaps|error|Error|Traceback|No such file|not found|usage:|DIFF|failed|give <start>|already")


def masked(line):
    """A line with what differs between jobs replaced: names with an address, paths, numbers."""
    line = re.sub(r"[\w./-]*_[0-9A-Fa-f]{4,8}\b[\w.]*", "<sym>", line.strip())
    line = re.sub(r"[\w.-]*/[\w./-]+", "<path>", line)
    return re.sub(r"0x[0-9A-Fa-f]+|\d+(?:\.\d+)?", "N", line)[:110]


def kind(command):
    return next((k for k, p in KINDS if re.search(p, command)), "other")


def load(path):
    """(job id, minutes, output tokens, [(command, result, seconds)]) of a worker transcript, or None."""
    text = path.read_text(errors="replace")
    job = re.search(r"cards/j(\d+)\.md", text[:12000])
    if not job:
        return None
    calls, results, usage, times = {}, {}, {}, []
    for raw in text.splitlines():
        try:
            entry = json.loads(raw)
        except ValueError:  # the last line of a session that is still writing
            continue
        message = entry.get("message") or {}
        if not entry.get("timestamp"):
            continue
        when = datetime.fromisoformat(entry["timestamp"].replace("Z", "+00:00")).timestamp()
        times.append(when)
        if message.get("usage"):
            usage[message.get("id")] = message["usage"].get("output_tokens", 0)
        for part in message.get("content") or []:
            if not isinstance(part, dict):
                continue
            if part.get("type") == "tool_use":
                tool = part["input"]
                calls[part["id"]] = tool.get("command") or f"{part['name']} {tool.get('file_path', '')}", when
            elif part.get("type") == "tool_result":
                body = part.get("content") or ""
                results[part["tool_use_id"]] = (body if isinstance(body, str) else "\n".join(
                    p.get("text", "") for p in body if isinstance(p, dict))), when
    done = [(c, results[i][0], results[i][1] - t) for i, (c, t) in calls.items() if i in results]
    return int(job[1]), (times[-1] - times[0]) / 60 if times else 0, sum(usage.values()), done


def sessions():
    """{coordinator session id: its worker transcripts}, newest first."""
    name = re.sub(r"[^A-Za-z0-9]", "-", str(MAIN_CHECKOUT))
    found = {d.parent.name: files for d in LOGS.glob(f"{name}*/*/subagents")
             if (files := sorted(d.glob("*.jsonl"))) and any("cards/j" in f.open(errors="replace").read(12000) for f in files)}
    return dict(sorted(found.items(), key=lambda x: -max(f.stat().st_mtime for f in x[1])))


def report(files):
    """({row: (value per job, text)}, jobs, [refusals]) of one session."""
    jobs = [j for f in files if (j := load(f))]
    n = len(jobs) or 1
    count, chars, secs, who, refusals = Counter(), Counter(), Counter(), defaultdict(set), defaultdict(Counter)
    for job, _, _, calls in jobs:
        for command, result, seconds in calls:
            k = kind(command)
            count[k] += 1
            chars[k] += len(result)
            secs[k] += seconds
            who[k].add(job)
            if re.match(r"(?:cd \S+ && )?(?:Read|cat|sed -n|head|awk|grep|rg)\b", command):
                continue  # the text of a file, not a failure
            for line in {masked(l) for l in result.splitlines() if len(l) < 300 and FAILED.search(l)}:
                refusals[line][job] += 1
    table = {"jobs": (len(jobs), ""), "minutes / job": (sum(j[1] for j in jobs) / n, ""),
             "tool calls / job": (sum(count.values()) / n, ""), "output tokens / job": (sum(j[2] for j in jobs) / n, "")}
    for k in sorted(count, key=lambda k: -chars[k]):
        table[k] = count[k] / n, f"{len(who[k])} jobs, {chars[k] / 1000 / n:.1f} k chars and {secs[k] / n:.0f} s per job"
    shared = sorted(((len(c), sum(c.values()), l) for l, c in refusals.items() if len(c) > 1), reverse=True)
    return table, shared


def main():
    if set(sys.argv[1:]) & {"-h", "--help"}:
        sys.exit(__doc__)
    known = sessions()
    ids = [next((s for s in known if s.startswith(a)), None) or sys.exit(f"no worker session {a}") for a in sys.argv[1:]]
    ids = (ids or list(known))[:2]
    if not ids:
        sys.exit(f"no worker transcripts under {LOGS}")
    now, shared = report(known[ids[0]])
    before = report(known[ids[1]])[0] if len(ids) > 1 else {}
    print(f"{'per job':28}{ids[0][:8]:>10}{ids[1][:8] if before else '':>10}")
    for row, (value, text) in now.items():
        old = f"{before[row][0]:10.1f}" if row in before else " " * 10
        print(f"{row:28}{value:10.1f}{old}  {text}")
    print("\nfailure lines that several jobs share (jobs, times):")
    for jobs, times, line in shared[:25]:
        print(f"{jobs:4}{times:5}  {line}")


if __name__ == "__main__":
    main()
