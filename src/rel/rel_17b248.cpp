// REL unit .text 0x17B248..0x17B3E0: allocates a 0x20-byte scene-object record, builds
// its vtable chain, and returns the field at +off from the class table. The
// teardown releases the record's three handles and one counted array, then frees it.
//
// EQUIVALENT, not matching: stores and releases in retail order; the null-path
// load of fieldOf() happens before the null test, as in retail (lwzx before beq).
#include "rel/meta_getter.h"

extern "C" {
extern char lbl_1_data_1E2F8[];
extern char lbl_1_data_1E448[];
extern char lbl_80219D14[];
}

extern "C" void* fn_1_17B248() {
    void* p = __nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (p) {
        __ct__8igObjectFv(p);
        setVt(p, lbl_1_data_1E2F8);
        put(p, 0x8, 0);
        setVt(p, lbl_80219D14);
        put(p, 0xc, 0);
        put(p, 0x10, 0);
        setVt(p, lbl_1_data_1E448);
        put(p, 0x1c, 0);
    }
    void* r = fieldOf(p);
    if (p) {
        setVt(p, lbl_1_data_1E448);
        relAt(p, 0x1c);
        setVt(p, lbl_80219D14);
        relAt(p, 0x10);
        relAt(p, 0xc);
        setVt(p, lbl_1_data_1E2F8);
        relCounted(*(void**)((u8*)p + 0x8));
        __dl__8igObjectFPv(p);
    }
    return r;
}
