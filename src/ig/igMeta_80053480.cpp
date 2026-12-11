// Engine unit .text 0x80053480..0x80053568: allocates the array backing a
// serialized slot and stores it in the owner blob (fn_80053480).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_80233940;
extern "C" igU8 fn_8005A5AC(void* field, void* value);
extern "C" void* memset(void* dst, int value, unsigned size);

extern "C" void fn_80053480(igResult* out, void* self, char* base, igU32 count,
                            void* allocator) {
    typedef igU32 (*GetFn)(void* self);
    typedef void* (*AllocFn)(void* self, igU32 size, igU32 align);
    void* meta = *(void**)((char*)self + 0x3C);
    void** mvt = *(void***)meta;
    // element size and alignment are u16 (retail clrlwi 16)
    igU32 size = count * (igU16)((GetFn)mvt[0x58 / 4])(meta);
    igU16 align = (igU16)((GetFn)mvt[0x60 / 4])(meta);
    void* p = ((AllocFn)(*(void***)allocator)[0xB8 / 4])(allocator, size, align);
    if (!p) {
        *out = lbl_802339DC;
        return;
    }
    if (fn_8005A5AC(meta, lbl_80233940))
        memset(p, 0, size);
    *(void**)(base + *(igU32*)((char*)self + 8)) = p;
    *out = lbl_802339D8;
}
