// REL unit .text 0x17BE60..0x17BF20: allocates a 0xC8-byte scene-object record, sets its
// vtable chain and zeroed fields, runs the field init (fn_800A66FC on +0x70), then
// returns the field at +off from the class table after the base dtor-then-free twin.
//
// EQUIVALENT, not matching: stores in retail order; fieldOf() reads before the
// twin call as in retail. The twin fn_1_17BF20 is a separate unit.
#include "rel/meta_getter.h"

extern "C" {
extern char lbl_1_data_1FDB8[];
extern char lbl_8021D328[];
extern char lbl_8021D440[];
extern char lbl_1_data_1FFBC[];
void fn_1_17BF20(void* p, s32 flag);
}

extern "C" void* fn_1_17BE60() {
    void* p = __nw__8igObjectFUlP12igMemoryPool(0xC8, 0);
    if (p) {
        __ct__8igObjectFv(p);
        setVt(p, lbl_1_data_1FDB8);
        setVt(p, lbl_8021D328);
        put(p, 0x8, 0);
        put(p, 0xc, 0);
        put(p, 0x10, 0);
        put(p, 0x14, 0);
        setVt(p, lbl_8021D440);
        put(p, 0x38, 0);
        put(p, 0x3c, 0);
        put(p, 0x40, 0);
        put(p, 0x44, 0);
        put(p, 0x60, 0);
        setVt(p, lbl_1_data_1FFBC);
        fn_800A66FC((u8*)p + 0x70);
    }
    void* r = fieldOf(p);
    fn_1_17BF20(p, 1);
    return r;
}
