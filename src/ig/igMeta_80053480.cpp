// Engine unit .text 0x80053480..0x80053568: allocates the array backing a
// serialized slot and stores it in the owner blob (fn_80053480).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" igMetaObject* lbl_80233940;
extern "C" igU8 fn_8005A5AC(void* field, void* value);
extern "C" void* memset(void* dst, int value, unsigned size);

extern "C" void fn_80053480(igResult* out, void* self, char* base, igU32 count,
                            void* allocator) {
    void* meta = *(void**)((char*)self + 0x3C);
    igU32 size = count * (igU32)(igSize)((igObjectVt*)meta)->v0x058(meta);
    void* p = ((igObjectVt3*)allocator)->v0x0B8(
        allocator, (void*)size, ((igObjectVt*)meta)->v0x060(meta));
    if (!p) {
        *out = lbl_802339DC;
        return;
    }
    if (fn_8005A5AC(meta, lbl_80233940))
        memset(p, 0, size);
    *(void**)(base + *(igU32*)((char*)self + 8)) = p;
    *out = lbl_802339D8;
}
