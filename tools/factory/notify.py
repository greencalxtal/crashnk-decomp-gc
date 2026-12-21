"""Alerts for the user: appended to <state>/logs/alerts.log, once per key per window."""
from common import LOGS, db, kv_get, kv_set, now


def send(text, key=None, every_hours=6):
    """Log once per `key` per `every_hours` (dedupe); True if it was written."""
    con = db()
    key = key or text[:80]
    sent = kv_get(con, "alerts_sent", {})
    if key in sent and now() - sent[key] < every_hours * 3600:
        return False
    LOGS.mkdir(parents=True, exist_ok=True)
    with open(LOGS / "alerts.log", "a") as f:
        f.write(f"{now()} {text}\n")
    sent[key] = now()
    kv_set(con, "alerts_sent", sent)
    return True
