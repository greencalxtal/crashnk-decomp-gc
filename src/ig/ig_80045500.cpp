// ig unit .text 0x80045500-0x80045570
// Engine unit (1 function): calls vtable slot 0x80 with 0, then fills the
// array at +0x20 (count +0x34) with `value`. Equivalent C.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void fn_80045500(void* self, void* value) {
    ((void (*)(void*, igS32))VFN(self, 0x80))(self, 0);
    void** data = FLD(void**, self, 0x20);
    for (igS32 i = 0; i < FLD(igS32, self, 0x34); i++)
        data[i] = value;
}
