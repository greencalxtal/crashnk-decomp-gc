"""Alerts to the user through a dedicated Orca chat (no Claude tokens).

The alerts chat is an OpenCode agent on the free model, launched once with
`fac alerts-setup`; its Orca session id lives in the state db.  The same text
is appended to <state>/alerts.log, so nothing is lost if Orca is closed.
"""
import json
import os
import re
import shutil

from common import LOGS, MAIN_CHECKOUT, db, kv_get, kv_set, log, now, sh

ORCA = os.environ.get("ORCA_CLI_COMMAND") or shutil.which("orca") or \
    os.path.expanduser("~/.config/orca/linux-orca-cli-shim/orca")
ALERT_PROMPT = (
    "You are the alert inbox of the Crash Nitro Kart decomp factory. Messages here come "
    "from an automated script, not a person. For each message reply with ONE short line "
    "in Spanish restating it (no tools, no questions, no follow-up work). The human reads "
    "this chat to know when the factory needs them.")


def setup(model="opencode/muse-ember-1.1-free"):
    code, out = sh([ORCA, "agent", "launch", "--agent", "opencode", "--model", model,
                    "--surface", "chat", "--worktree", f"path:{MAIN_CHECKOUT}",
                    "--prompt", ALERT_PROMPT, "--json"], cwd=MAIN_CHECKOUT, timeout=120)
    if code:
        raise RuntimeError(out)
    m = re.search(r'"(?:orcaSessionId|sessionId)"\s*:\s*"([0-9a-f-]{36})"', out)
    sid = m.group(1) if m else None
    if not sid:
        raise RuntimeError("could not find the chat session id in:\n" + out[:1500])
    con = db()
    kv_set(con, "alerts_chat", sid)
    sh([ORCA, "chat", "rename", "--session", sid, "--name", "CNK factory alerts"], cwd=MAIN_CHECKOUT)
    return sid


def send(text, key=None, every_hours=6):
    """Send once per `key` per `every_hours` (dedupe)."""
    con = db()
    key = key or text[:80]
    sent = kv_get(con, "alerts_sent", {})
    if key in sent and now() - sent[key] < every_hours * 3600:
        return False
    LOGS.mkdir(parents=True, exist_ok=True)
    with open(LOGS / "alerts.log", "a") as f:
        f.write(f"{now()} {text}\n")
    sid = kv_get(con, "alerts_chat")
    ok = False
    if sid:
        code, out = sh([ORCA, "agent", "send", sid, "[CNK factory] " + text, "--json"],
                       cwd=MAIN_CHECKOUT, timeout=60)
        ok = code == 0
        if not ok:
            log(f"alert not delivered to Orca: {out[-300:]}")
    sent[key] = now()
    kv_set(con, "alerts_sent", sent)
    return ok
