"""Self-check for diffcheck alias sizes: run `python3 tools/diffcheck/test_image.py`."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import image  # noqa: E402

# our copy is 704 B, retail 700 B (fn_1_1A13F0): the alias stops at the retail end
assert image.alias_size(704, 700) == 700
# smaller copy keeps its own size
assert image.alias_size(0x40, 76) == 0x40
# unknown retail size: keep ours
assert image.alias_size(0x500, None) == 0x500
assert image.alias_size(0x500, 0) == 0x500
print("diffcheck image self-check OK")
