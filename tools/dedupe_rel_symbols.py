#!/usr/bin/env python3
"""Deduplicate symbols_rel.txt by address, preferring user-named entries.

Keeps one entry per section:address. Entries whose name is NOT an auto name
(fn_1_*, lbl_1_*, @*) win over auto names at the same address.
"""

import re
from pathlib import Path

PATH = Path("config/GCNE7D/symbols_rel.txt")
AUTO = re.compile(r"^(fn_1_|lbl_1_|@)")


def main() -> int:
    if not PATH.is_file():
        return 0
    by_addr = {}
    order = []
    for line in PATH.read_text().splitlines():
        if "=" not in line or ";" not in line or line.lstrip().startswith("//"):
            continue
        name = line.split("=", 1)[0].strip()
        addr = line.split("=", 1)[1].split(";")[0].strip()
        # normalize hex width so .text:0xA25C0 == .text:0x000A25C0
        sec, _, hexpart = addr.partition(":")
        norm = f"{sec}:{int(hexpart, 16):X}"
        if norm not in by_addr:
            order.append(norm)
        prev = by_addr.get(norm)
        if prev is None or (AUTO.match(prev.split("=", 1)[0].strip()) and
                            not AUTO.match(name)):
            by_addr[norm] = line
    out = [by_addr[a] for a in sorted(order, key=lambda x: (x.split(":")[0], int(x.split(":")[1], 16)))]
    PATH.write_text("\n".join(out) + "\n")
    print(f"dedupe_rel_symbols: {len(out)} unique entries")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
