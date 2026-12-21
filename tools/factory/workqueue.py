"""Work queue: pending functions grouped into contiguous batches, by priority.

Ground truth is recomputed every time from the repository (symbols, splits,
configure.py states) plus the execution census (config/GCNE7D/census.tsv), so a
batch that a worker finished simply stops appearing.  Running jobs lease their
address interval; leased or recently failed intervals are skipped or escalated.
"""
import csv
import json
import sys
from dataclasses import dataclass, field

from common import REPO, MAIN_CHECKOUT, cfg

sys.path.insert(0, str(REPO / "tools" / "census"))
import symbols  # noqa: E402

CENSUS = "config/GCNE7D/census.tsv"
PENDING = {"not-decompiled", "not-split"}


@dataclass
class Batch:
    module: str
    start: int
    end: int
    funcs: list = field(default_factory=list)
    subsystem: str = ""

    @property
    def bytes(self):
        return sum(f["size"] for f in self.funcs)

    @property
    def cls(self):
        order = ["never", "unknown", "cold", "hot"]
        return max((f["cls"] for f in self.funcs), key=order.index)

    def key(self):
        return f"{self.module}:{self.start:x}-{self.end:x}"

    def overlaps(self, module, start, end):
        return module == self.module and start < self.end and self.start < end


def load_census(repo=MAIN_CHECKOUT):
    out = {}
    p = repo / CENSUS
    if not p.exists():
        return out
    with open(p) as f:
        for row in csv.DictReader(f, delimiter="\t"):
            out[row["name"]] = row
    return out


def import_census(tsv, repo=MAIN_CHECKOUT):
    """Reduce tools/census functions.tsv to name/class/weights (no game bytes)."""
    rows = []
    with open(tsv) as f:
        for row in csv.DictReader(f, delimiter="\t"):
            rows.append({"name": row["name"], "class": row["class"],
                         "windows": row["windows"], "samples": row["samples"],
                         "subsystem": row["subsystem"]})
    with open(repo / CENSUS, "w", newline="") as f:
        w = csv.DictWriter(f, ["name", "class", "windows", "samples", "subsystem"],
                           delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    return len(rows)


def pending_functions(repo=MAIN_CHECKOUT):
    space = symbols.AddressSpace(repo)
    census = load_census(repo)
    conf = cfg()
    skip_units = set(conf.get("skip_units", []))
    skip_subs = set(conf.get("skip_subsystems", []))
    funcs = []
    for f in space.funcs:
        if not f.size:
            continue
        unit = space.unit_at(f.addr)
        state = space.decomp_state(unit)
        c = census.get(f.name, {})
        sub = c.get("subsystem", "")
        funcs.append({
            "name": f.name, "addr": f.addr, "size": f.size, "module": f.module,
            "unit": unit or "", "state": state, "cls": c.get("class", "unknown") or "unknown",
            "samples": int(c.get("samples") or 0), "subsystem": sub,
            "pending": state in PENDING and unit not in skip_units and sub not in skip_subs,
        })
    funcs.sort(key=lambda x: (x["module"], x["addr"]))
    return funcs


def batches(funcs=None):
    """Runs of pending functions, cut at gaps over max_gap_bytes (done code
    counts as gap, it no longer cuts by itself), subsystem changes and size.
    Cutting at every done function left ~3,000 batches of median 400 B
    (2026-12-18), one worker session each."""
    conf = cfg()["batch"]
    funcs = funcs if funcs is not None else pending_functions()
    out, cur = [], None
    for f in funcs:
        if not f["pending"]:
            continue
        cut = (cur is None or cur.module != f["module"] or cur.subsystem != f["subsystem"]
               or f["addr"] - cur.end > conf["max_gap_bytes"]
               or cur.bytes >= conf["target_bytes"]
               or cur.bytes + f["size"] > conf["max_bytes"] and cur.funcs
               or len(cur.funcs) >= conf["max_functions"])
        if cut:
            if cur:
                out.append(cur)
            cur = Batch(f["module"], f["addr"], f["addr"], [], f["subsystem"])
        cur.funcs.append({k: f[k] for k in ("name", "addr", "size", "cls", "unit", "state", "samples")})
        cur.end = f["addr"] + f["size"]
    if cur:
        out.append(cur)
    return out


def score(b, conf=None):
    conf = conf or cfg()
    w = conf["class_weight"]
    prio = conf.get("priority_subsystems", [])
    s = sum(w.get(f["cls"], 1) * f["size"] for f in b.funcs) / max(1, b.bytes)
    s += sum(f["samples"] for f in b.funcs) / 200.0          # CPU weight
    if b.subsystem in prio:
        s += 2.0 * (len(prio) - prio.index(b.subsystem)) / len(prio)
    return s


def ranked(leases=()):
    """Batches by priority, minus the ones overlapping a lease (module,start,end)."""
    conf = cfg()
    bs = [b for b in batches() if not any(b.overlaps(*l) for l in leases)]
    bs.sort(key=lambda b: -score(b, conf))
    return bs


if __name__ == "__main__":
    bs = ranked()
    tot = sum(b.bytes for b in bs)
    print(f"{len(bs)} batches, {tot/1024:.0f} KB pending")
    for b in bs[: int(sys.argv[1]) if len(sys.argv) > 1 else 15]:
        print(f"{score(b):5.2f} {b.key():24} {b.cls:6} {b.bytes:6} B {len(b.funcs):3} fns  {b.subsystem}")
        if "-v" in sys.argv:
            print("      ", json.dumps([f['name'] for f in b.funcs])[:200])
