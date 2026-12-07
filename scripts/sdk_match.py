#!/usr/bin/env python3
"""Match relocation-masked function fingerprints between our image and the
doldecomp SDK repos.

A function matches when size and masked-sha1 are identical (and, strictly,
when the relocation count also agrees).  Outputs a CSV of matches, per-library
summaries and ready-to-merge dtk symbol candidate files.

Usage (flags repeatable):
  python3 scripts/sdk_match.py \
      --ours idx_dol.json --ours idx_rel.json \
      --sdk idx_2001.json,2001 --sdk idx_2004.json,2004 \
      --symbols config/GCNE7D/symbols.txt --relsymbols config/GCNE7D/symbols_rel.txt \
      --outdir /tmp/opencode/sdkwork/matches
"""
import csv
import json
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def parse_args(argv):
    opts = {"ours": [], "sdk": [], "symbols": None, "relsymbols": None,
            "outdir": "matches"}
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == "--ours":
            opts["ours"].append(argv[i + 1]); i += 2
        elif a == "--sdk":
            opts["sdk"].append(argv[i + 1].split(",")); i += 2
        elif a == "--symbols":
            opts["symbols"] = argv[i + 1]; i += 2
        elif a == "--relsymbols":
            opts["relsymbols"] = argv[i + 1]; i += 2
        elif a == "--outdir":
            opts["outdir"] = argv[i + 1]; i += 2
        else:
            i += 1
    return opts


def load_symbols_names(path):
    names = set()
    name_of_addr = {}
    with open(path) as f:
        for line in f:
            m = re.match(r"(\S+) = \.(\w+):0x([0-9A-Fa-f]+);", line)
            if not m:
                continue
            name, sec, addr = m.group(1), m.group(2), int(m.group(3), 16)
            if sec in ("text", "init"):
                names.add(name)
                name_of_addr[addr] = name
    return names, name_of_addr


def is_auto_name(name):
    """dtk-generated placeholder names (fn_80005980, fn_1_0, lbl_8022C508)."""
    if re.match(r"^fn(?:_\d+)?_[0-9A-Fa-f]+$", name):
        return True
    return bool(re.match(r"^lbl_[0-9A-Fa-f]+$", name))


def lib_of(sdk_obj, repo_root):
    rel = os.path.relpath(sdk_obj, repo_root)
    parts = rel.split(os.sep)
    for i, p in enumerate(parts):
        if p == "src":
            # mkdd layout: build/<ver>/src/dolphin/<lib>/<file>.o
            if parts[i + 1] == "dolphin":
                return "dolphin/" + parts[i + 2], parts[-1][:-2]
            return parts[i + 1], parts[-1][:-2]
    return "?", os.path.basename(sdk_obj)


def main():
    opts = parse_args(sys.argv[1:])
    os.makedirs(opts["outdir"], exist_ok=True)

    ours = []
    for idx in opts["ours"]:
        module = "rel" if "rel" in os.path.basename(idx) else "dol"
        with open(idx) as f:
            for e in json.load(f):
                e["module"] = module
                ours.append(e)

    sdks = []
    for idx, tag in opts["sdk"]:
        with open(idx) as f:
            for e in json.load(f):
                lib, src = lib_of(e["obj"], os.path.dirname(idx))
                e["sdk"] = tag
                e["lib"] = lib
                e["src"] = src
                sdks.append(e)

    sdk_by_key = defaultdict(list)
    for e in sdks:
        sdk_by_key[(e["size"], e["sha1"], "raw")].append(e)
        sdk_by_key[(e["size"], e["msha1"], "masked")].append(e)

    matched = []
    seen_pairs = set()
    for e in ours:
        for kind in ("raw", "masked"):
            for s in sdk_by_key.get((e["size"], e["sha1"] if kind == "raw" else e["msha1"], kind), []):
                pk = (id(e), id(s))
                if pk in seen_pairs:
                    continue
                seen_pairs.add(pk)
                matched.append({
                    "module": e["module"],
                    "addr": e.get("addr"),
                    "our_name": e["name"],
                    "size": e["size"],
                    "sha1": e["sha1"],
                    "msha1": e["msha1"],
                    "kind": kind,
                    "nrel_ours": e["nrel"],
                    "sdk": s["sdk"],
                    "lib": s["lib"],
                    "src": s["src"],
                    "sdk_name": s["name"],
                    "nrel_sdk": s["nrel"],
                    "nrel_agree": e["nrel"] == s["nrel"],
                })

    strict = [m for m in matched if m["nrel_agree"]]
    if matched:
        with open(os.path.join(opts["outdir"], "matches_all.csv"), "w", newline="") as f:
            w = csv.DictWriter(f, fieldnames=list(matched[0].keys()))
            w.writeheader()
            w.writerows(matched)

    # ---- summaries (deduped per our function x (sdk, lib)) ----
    seen = set()
    summ = defaultdict(lambda: [0, 0])
    for m in strict:
        k = (m["module"], m["addr"], m["our_name"], m["sdk"], m["lib"])
        if k in seen:
            continue
        seen.add(k)
        summ[(m["sdk"], m["lib"])][0] += 1
        summ[(m["sdk"], m["lib"])][1] += m["size"]
    with open(os.path.join(opts["outdir"], "summary.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["sdk", "lib", "funcs", "bytes"])
        for k in sorted(summ, key=lambda k: -summ[k][1]):
            w.writerow([k[0], k[1], *summ[k]])

    # ---- candidate symbol files ----
    ours_names = set()
    ours_addr_name = {}
    if opts["symbols"]:
        n, b = load_symbols_names(opts["symbols"])
        ours_names |= n; ours_addr_name.update(b)
    rel_names = set()
    rel_addr_name = {}
    if opts["relsymbols"]:
        n, b = load_symbols_names(opts["relsymbols"])
        rel_names |= n; rel_addr_name.update(b)

    # SDK-side identity of each key: (name, lib) pairs
    key_id = defaultdict(set)
    for s in sdks:
        key_id[(s["size"], s["sha1"], s["msha1"])].add((s["name"], s["lib"]))

    # our-side duplication of each key (per module): identical code repeated
    # in the image is not attributable to a unique SDK function
    ours_by_key = defaultdict(set)
    for e in ours:
        ours_by_key[(e["size"], e["sha1"], e["msha1"])].add((e["module"], e["name"]))

    # aggregate strict matches per our function
    agg = defaultdict(list)
    for m in strict:
        agg[(m["module"], m["addr"], m["our_name"])].append(m)

    cands_dol = []
    cands_rel = []
    confirms = []
    skipped = {"already_named": 0, "conflict": 0, "ambiguous_sdk": 0,
               "ambiguous_ours": 0, "tiny": 0, "noaddr": 0}
    for key, ms in agg.items():
        module, addr, our_name = key
        if addr is None:
            skipped["noaddr"] += 1
            continue
        m0 = ms[0]
        ids = key_id[(m0["size"], m0["sha1"], m0.get("msha1"))]
        names = {name for name, _lib in ids}
        if len(names) > 1:
            skipped["ambiguous_sdk"] += 1
            continue
        okeys = {t for t in ours_by_key[(m0["size"], m0["sha1"], m0.get("msha1"))]
                 if t[0] == module}
        if len(okeys) > 1:
            skipped["ambiguous_ours"] += 1
            continue
        if m0["size"] < 24:
            skipped["tiny"] += 1
            continue
        name, _lib = next(iter(ids))
        table = ours_addr_name if module == "dol" else rel_addr_name
        used = ours_names if module == "dol" else rel_names
        existing = table.get(addr)
        if existing == name:
            confirms.append((name, addr, m0["size"], sorted(
                {f'{m["sdk"]}:{m["lib"]}/{m["src"]}.c' for m in ms})))
            skipped["already_named"] += 1
            continue
        if existing is not None and not is_auto_name(existing):
            skipped["conflict"] += 1
            continue
        if name in used:
            # the SDK name is already claimed elsewhere in this module
            skipped["conflict"] += 1
            continue
        provs = sorted({f'{m["sdk"]}:{m["lib"]}/{m["src"]}.c' for m in ms})
        kinds = sorted({m["kind"] for m in ms})
        entry = (name, addr, m0["size"], provs, kinds)
        (cands_dol if module == "dol" else cands_rel).append(entry)

    def write_cands(path, cands):
        cands.sort(key=lambda c: c[1])
        # names must be unique in a dtk symbols file; keep the lowest-address
        # occurrence when the SDK reuses a static-callback name
        kept = []
        dupname = 0
        used_names = set()
        for c in cands:
            if c[0] in used_names:
                dupname += 1
                continue
            used_names.add(c[0])
            kept.append(c)
        with open(path, "w") as f:
            f.write("# SDK transfer candidates: byte-identical function code\n")
            f.write("# (raw .text sha1 and/or relocation-field-masked sha1 match,\n")
            f.write("#  size match, unique on both sides, >=24 bytes.\n")
            f.write(f"#  {dupname} entries dropped as duplicate SDK names,\n")
            f.write("#  they are listed in matches_all.csv for manual naming.)\n")
            f.write("# name = .text:0xADDR; // type:function size:0xN "
                    "src:<repo>:<lib>/<file>.c kind:<raw|masked>\n")
            for name, addr, size, provs, kinds in kept:
                f.write(f"{name} = .text:0x{addr:08X}; // type:function "
                        f"size:0x{size:X} src:{'|'.join(provs)} "
                        f"kind:{'|'.join(kinds)}\n")
        return len(kept), dupname

    write_cands(os.path.join(opts["outdir"], "symbols_sdk_candidates.txt"), cands_dol)
    write_cands(os.path.join(opts["outdir"], "symbols_sdk_candidates_rel.txt"), cands_rel)

    confirms.sort(key=lambda c: c[1])
    with open(os.path.join(opts["outdir"], "confirmations.txt"), "w") as f:
        f.write("# Existing symbols in our image whose code is byte-identical\n")
        f.write("# to a decompiled SDK object (independent confirmation).\n")
        for name, addr, size, provs in confirms:
            f.write(f"# {name} = .text:0x{addr:08X}; size:0x{size:X} src:"
                    f"{'|'.join(provs)}\n")

    # byte stats for the report
    seen_stats = set()
    total_cand = 0
    for name, addr, size, provs, kinds in cands_dol + cands_rel:
        total_cand += size
    matched_ours = {}
    for m in strict:
        if m["addr"] is None:
            continue
        k = (m["module"], m["addr"])
        if k in seen_stats:
            continue
        seen_stats.add(k)
        matched_ours[k] = m["size"]
    by_module = defaultdict(int)
    for (module, _a), s in matched_ours.items():
        by_module[module] += s
    stats = {
        "strict_matches": len(strict),
        "distinct_our_funcs_matched": len(matched_ours),
        "matched_bytes_by_module": dict(by_module),
        "candidate_bytes": total_cand,
        "candidates_dol": len(cands_dol),
        "candidates_rel": len(cands_rel),
        "confirmations": len(confirms),
        "skipped": skipped,
    }
    with open(os.path.join(opts["outdir"], "stats.json"), "w") as f:
        json.dump(stats, f, indent=1)

    print(f"ours={len(ours)} sdk={len(sdks)} raw_matches={len(matched)} "
          f"strict={len(strict)}")
    print(f"candidates: dol={len(cands_dol)} rel={len(cands_rel)} "
          f"confirms={len(confirms)} skipped={skipped}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
