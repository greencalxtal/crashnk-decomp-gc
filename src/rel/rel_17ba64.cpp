// REL unit .text 0x17BA64..0x17BB60: allocates a 0x14-byte scene-object record, sets its
// vtable chain, and returns the field at +off from the class table. The teardown
// releases the two handles of the record, then frees it.
//
// EQUIVALENT, not matching: stores and releases in retail order; the null-path
// load of fieldOf() happens before the null test, as in retail (lwzx before beq).
#include "rel/meta_getter.h"

extern "C" {
extern char lbl_1_data_1FDB8[];
extern char lbl_1_data_1FD3C[];
}

extern "C" void* fn_1_17BA64() {
    void* p = __nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (p) {
        __ct__8igObjectFv(p);
        setVt(p, lbl_1_data_1FDB8);
        setVt(p, lbl_1_data_1FD3C);
        put(p, 0x8, 0);
        put(p, 0xc, 0);
    }
    void* r = fieldOf(p);
    if (p) {
        setVt(p, lbl_1_data_1FD3C);
        rel(*(void**)((u8*)p + 0xc));
        rel(*(void**)((u8*)p + 0x8));
        __dl__8igObjectFPv(p);
    }
    return r;
}
