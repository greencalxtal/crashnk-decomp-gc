// Engine unit .text 0x801485D8..0x801486B4: object search and vtable forwarder.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" void* lbl_80242730;
extern "C" igS32 fn_8011273C(void* self);
extern "C" igU8 fn_8005A5AC(void* obj, void* meta);

extern "C" void* fn_801485D8(void* self) {
    igS32 count = fn_8011273C(self);
    if (count <= 0)
        return 0;
    for (igS32 i = count - 1; i >= 0; i--) {
        void* obj = FLD(void**, FLD(void*, self, 0x8), 0x10)[i];
        if (obj == 0 || !fn_8005A5AC(obj, lbl_80242730))
            obj = 0;
        if (obj)
            return FLD(void*, obj, 0x20);
    }
    return 0;
}

extern "C" void* fn_80148684(void* self, void* node, igU32 flags) {
    void* obj = FLD(void*, self, 0xC);
    return ((void* (*)(void*, void*, igU32))VFN(obj, 0x58))(obj, node, flags);
}
