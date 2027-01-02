// ig unit .text 0x80045500-0x80045570
// Engine unit (1 function): calls vtable slot 0x80 with 0, then fills the
// array at +0x20 (count +0x34) with `value`. Equivalent C.
#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void fn_80045500(void* self, void* value) {
    struct VCall {  // slot 0x80 = 8 + 4 * 30 dummies
    IG_MWCC_VT_HEADER();
        virtual void d08(); virtual void d0c(); virtual void d10(); virtual void d14(); virtual void d18(); virtual void d1c(); virtual void d20(); virtual void d24(); virtual void d28(); virtual void d2c(); virtual void d30(); virtual void d34(); virtual void d38(); virtual void d3c(); virtual void d40(); virtual void d44(); virtual void d48(); virtual void d4c(); virtual void d50(); virtual void d54(); virtual void d58(); virtual void d5c(); virtual void d60(); virtual void d64(); virtual void d68(); virtual void d6c(); virtual void d70(); virtual void d74(); virtual void d78(); virtual void d7c();
        virtual void call(igS32 v);
    };
    ((VCall*)self)->call(0);
    void** data = FLD(void**, self, 0x20);
    for (igS32 i = 0; i < FLD(igS32, self, 0x34); i++)
        data[i] = value;
}
