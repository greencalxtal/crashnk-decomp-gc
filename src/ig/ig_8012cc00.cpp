// ig unit .text 0x8012CC00..0x8012D50C: fills the field defaults of one class (fn_8012CC00).
// Equivalent: the 26 field steps run through step(); each engine default global is cached on first use, as in retail.
// fn_80056B18 takes only the meta here; retail leaves an unused high half of lbl_8021C170 in r4.

#include "ig/ig_meta_class.h"

extern "C" void* lbl_80241FF8;
extern "C" char lbl_8021C170[];
extern "C" void* lbl_80239430;
extern "C" void* lbl_80241FE8;
extern "C" void* lbl_802392D0;
extern "C" void* lbl_80241FF0;
extern "C" void* lbl_80232AF8;
extern "C" void* lbl_80239418;
extern "C" void* lbl_802393E0;
extern "C" void* lbl_80241FC8;
extern "C" void* lbl_802408A8;
extern "C" void* fn_800575B0(void* p);

// The engine default of a field: created once from the context's +0x34 and cached in `slot`.
static void* defaultOf(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    return *slot;
}

// Stores the default of `slot` into the field `f` (flag: marks the field at +0x34), then returns the field at `next`.
static char* step(igMetaObject* meta, char* f, void** slot, igS32 next, igU8 flag) {
    *(void**)(f + 0x38) = defaultOf(slot);
    if (flag)
        f[0x34] = 1;
    return (char*)fn_80056674(meta, next);
}

extern "C" void fn_8012CC00() {
    igMetaObject* meta = (igMetaObject*)lbl_80241FF8;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, lbl_8021C170 + 0x34, 0x24);
    char* f = (char*)fn_80056674(meta, idx);
    f = step(meta, f, &lbl_80239430, idx + 2, 1);
    f = step(meta, f, &lbl_80241FE8, idx + 3, 1);
    f = step(meta, f, &lbl_802392D0, idx + 4, 1);
    f = step(meta, f, &lbl_80241FF0, idx + 5, 1);
    f = step(meta, f, &lbl_80241FF0, idx + 6, 1);
    f = step(meta, f, &lbl_80241FF0, idx + 7, 1);
    f = step(meta, f, &lbl_80239430, idx + 8, 1);
    f = step(meta, f, &lbl_80239430, idx + 9, 1);
    f = step(meta, f, &lbl_80239430, idx + 10, 1);
    f = step(meta, f, &lbl_80239430, idx + 11, 1);
    f = step(meta, f, &lbl_80232AF8, idx + 12, 1);
    f = step(meta, f, &lbl_80232AF8, idx + 13, 1);
    f = step(meta, f, &lbl_80232AF8, idx + 14, 1);
    f = step(meta, f, &lbl_80239418, idx + 15, 1);
    f = step(meta, f, &lbl_802393E0, idx + 16, 1);
    f = step(meta, f, &lbl_802393E0, idx + 18, 1);
    f = step(meta, f, &lbl_80241FC8, idx + 19, 1);
    f = step(meta, f, &lbl_80241FF0, idx + 20, 1);
    f = step(meta, f, &lbl_80232AF8, idx + 21, 1);
    f = step(meta, f, &lbl_80239430, idx + 22, 1);
    f = step(meta, f, &lbl_80239430, idx + 23, 1);
    f = step(meta, f, &lbl_802408A8, idx + 24, 1);
    f = step(meta, f, &lbl_80232AF8, idx + 25, 1);
    f = step(meta, f, &lbl_80232AF8, idx + 29, 1);
    // The next two fields take the default without the +0x34 flag; the last one sets +0x3C instead.
    f = step(meta, f, &lbl_80241FC8, idx + 31, 0);
    *(void**)(f + 0x38) = defaultOf(&lbl_80241FC8);
    f[0x3C] = 0;
    f = (char*)fn_80056674(meta, idx + 35);
    f[0x26] = 0;
    fn_80056738(meta, lbl_8021C170 + 0x374, lbl_8021C170 + 0x404, lbl_8021C170 + 0x494, idx);
}
