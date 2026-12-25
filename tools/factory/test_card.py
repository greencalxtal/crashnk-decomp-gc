#!/usr/bin/env python3
"""retail_asm takes the function at the card's address when a name repeats."""
import tempfile
from pathlib import Path

import card

with tempfile.TemporaryDirectory() as d:
    asm = Path(d) / "build/GCNE7D/asm"
    asm.mkdir(parents=True)
    for file, addr, insn in (("a.s", "80000010", "li r3, 1"), ("b.s", "80000020", "li r3, 2")):
        (asm / file).write_text(f".fn OnReset, global\n/* {addr} 00000000  00 00 00 00 */\t{insn}\n.endfn OnReset\n")
    card.MAIN_CHECKOUT = Path(d)
    for addr, insn in ((0x80000010, "li r3, 1"), (0x80000020, "li r3, 2")):
        assert card.retail_asm([{"name": "OnReset", "addr": addr}])[0] == f"OnReset:\n{insn}\n"
print("ok")
