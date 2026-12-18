"""Shared paths, settings, state database and process helpers of the factory."""
import json
import os
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]          # the main checkout
MAIN_CHECKOUT = Path(os.environ.get("CNK_MAIN", REPO))
STATE = Path(os.environ.get("CNK_FACTORY_STATE",
                            Path.home() / ".local/state/cnk-factory"))
SLOTS_DIR = Path(os.environ.get("CNK_FACTORY_SLOTS",
                                Path.home() / "orca/workspaces/crashnk-decomp-gc"))
LOGS = STATE / "logs"
CONFIG = Path(__file__).with_name("factory.json")
BRIEF = Path(__file__).with_name("brief")


def cfg():
    """factory.json; while now < boost.until the keys under "boost" override it (one level deep), then it expires."""
    c = json.loads(CONFIG.read_text())
    b = c.get("boost") or {}
    if b and time.time() < b.get("until", 0):
        for k, v in b.items():
            if k in ("until", "_doc"):
                continue
            c[k] = {**c.get(k, {}), **v} if isinstance(v, dict) else v
    return c


def now():
    return int(time.time())


def log(msg):
    line = time.strftime("%Y-%m-%d %H:%M:%S ") + msg
    print(line, flush=True)
    LOGS.mkdir(parents=True, exist_ok=True)
    with open(LOGS / "factory.log", "a") as f:
        f.write(line + "\n")


SCHEMA = """
create table if not exists jobs (
  id integer primary key,
  kind text not null,            -- decomp | fix | conflict
  slot text,
  module text, start integer, "end" integer,
  funcs text,                    -- json list of {name,addr,size,cls}
  bytes integer,
  cls text,
  tier integer, provider text, model text,
  status text not null,          -- running | done | failed | killed | integrated | rejected | conflict | empty
  branch text, worktree text, pid integer, log text,
  started integer, ended integer,
  commits integer default 0,
  note text,
  parent integer
);
create table if not exists kv (key text primary key, value text);
create table if not exists progress (
  t integer, matched real, equivalent real, code_bytes integer, note text
);
"""


ORCA = os.environ.get("ORCA_CLI_COMMAND") or str(Path.home() / ".config/orca/linux-orca-cli-shim/orca")


def db():
    STATE.mkdir(parents=True, exist_ok=True)
    con = sqlite3.connect(STATE / "factory.db", timeout=30)
    con.row_factory = sqlite3.Row
    con.executescript(SCHEMA)
    cols = {r[1] for r in con.execute("pragma table_info(jobs)")}
    for c in ("dispatch", "task", "nudges"):
        if c not in cols:
            con.execute(f"alter table jobs add column {c} {'integer default 0' if c == 'nudges' else 'text'}")
    con.commit()
    return con


def orca(*args, timeout=120):
    """Run the Orca CLI (never bare `orca`: outside Orca it is the screen reader)."""
    import json as _json
    code, out = sh([ORCA, *args, "--json"], cwd=MAIN_CHECKOUT, timeout=timeout)
    try:
        return code, _json.loads(out[out.index("{"):])
    except ValueError:
        return code or 1, {"raw": out}


def kv_get(con, key, default=None):
    r = con.execute("select value from kv where key=?", (key,)).fetchone()
    return json.loads(r[0]) if r else default


def kv_set(con, key, value):
    con.execute("insert or replace into kv values (?,?)", (key, json.dumps(value)))
    con.commit()


def sh(cmd, cwd=None, check=False, timeout=None, env=None, capture=True):
    """Run a shell command; return (code, combined output)."""
    # own process group, killed whole on timeout: subprocess.run would kill
    # only ninja and leave a hung mwld spinning (2026-12-18, 26 min orphan)
    p = subprocess.Popen(cmd, shell=isinstance(cmd, str), cwd=cwd, env=env,
                         stdout=subprocess.PIPE if capture else None,
                         stderr=subprocess.STDOUT if capture else None,
                         text=True, start_new_session=True)
    try:
        out, _ = p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        try:
            os.killpg(p.pid, 9)
        except OSError:
            pass
        p.communicate()
        raise
    out = out or ""
    if check and p.returncode:
        raise RuntimeError(f"command failed ({p.returncode}): {cmd}\n{out[-2000:]}")
    return p.returncode, out


def git(args, cwd=MAIN_CHECKOUT, check=True, timeout=600):
    return sh(["git"] + args, cwd=cwd, check=check, timeout=timeout)[1].strip()


def die(msg):
    print(msg, file=sys.stderr)
    sys.exit(1)
