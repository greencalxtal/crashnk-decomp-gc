"""Self-check for diffcheck alias sizes and stub out-pointer masks: run `python3 tools/diffcheck/test_image.py`."""

import re
import sys
import tempfile
from pathlib import Path
from types import SimpleNamespace as NS

sys.path.insert(0, str(Path(__file__).resolve().parent))
import image  # noqa: E402
import liveness  # noqa: E402

# our copy is 704 B, retail 700 B (fn_1_1A13F0): the alias stops at the retail end
assert image.alias_size(704, 700) == 700
# smaller copy keeps its own size
assert image.alias_size(0x40, 76) == 0x40
# a jump-table entry (data -> function + offset) resolves into the loaded copy
assert image.interior_from_data(NS(addend=0x2C0), NS(is_exec=False))
assert not image.interior_from_data(NS(addend=0), NS(is_exec=False))  # function pointer
assert not image.interior_from_data(NS(addend=4), NS(is_exec=True))
# unknown retail size: keep ours
assert image.alias_size(0x500, None) == 0x500
assert image.alias_size(0x500, 0) == 0x500
# a stub writes only through registers its callee reads: a leftover r4 may hold the
# address of a live local of the caller (fn_8007CD74 calling __dec2num)
live = liveness.Liveness({"args": {"one": 1 << 3, "two": 1 << 3 | 1 << 4, "va": liveness.VARIADIC}, "returns": {}})
assert live.out_mask("one") == 0b01
assert live.out_mask("two") == 0b11
assert live.out_mask("va") == live.out_mask("unknown") == 0xFF
with tempfile.TemporaryDirectory() as d:
    path = Path(d) / "u.img"
    image.write_image(path, stubs=[(0x100, 0x200, 0b01)], icalls=[(0x300, 0b11)])
    data = path.read_bytes()
    assert bytes.fromhex("53545542" "00000001" "00000100" "00000200" "00000001") in data
    assert bytes.fromhex("49434c4c" "00000001" "00000300" "00000003") in data
# the REL world sits at the retail offsets the splits use (needs a full ninja)
if (image.BUILD / "main_rel/main_rel.plf").exists():
    w = image.build_world()
    for prefix, sec in (("fn_1_", ".text"), ("lbl_1_rodata_", ".rodata"), ("lbl_1_data_", ".data"), ("lbl_1_bss_", ".bss")):
        offs = [(n, a - w.rel_base[sec]) for n, a in w.names.items() if re.fullmatch(prefix + "[0-9A-F]+", n)]
        assert offs and all(int(n[len(prefix):], 16) == o for n, o in offs), sec
print("diffcheck image self-check OK")
