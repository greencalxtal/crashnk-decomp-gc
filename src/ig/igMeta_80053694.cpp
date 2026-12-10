// Engine unit .text 0x80053694..0x800537EC: walks the array of a serialized
// slot and applies it to the target through fn_8002B5E8 (fn_80053694).
#include "ig/ig_object.h"

extern "C" void* lbl_802335B0;
extern "C" void* lbl_80233850;
extern "C" igS32 fn_8002B5E8(igS32 target, void* item, void* meta, igS32 index,
                             igS32 a4, igS32 a5, igU8 flag);
extern "C" igU32 fn_8004B34C(void* p);
extern "C" igU8 fn_8005A5AC(void* field, void* value);

extern "C" igS32 fn_80053694(void* self, char* base, igS32 target) {
    if (!*(igU8*)((char*)self + 0x26))
        return -1;
    void* p = *(void**)(base + *(igU32*)((char*)self + 8));
    if (!p)
        return -1;
    void* meta = *(void**)((char*)self + 0x3C);
    igS32 index = *(igS32*)((char*)self + 0x44);
    if (fn_8005A5AC(meta, lbl_802335B0)) {
        igS32 n = (igS32)(fn_8004B34C(p) >> 2);
        igS32 result = fn_8002B5E8(target, p, meta, index, 0, 0, 1);
        for (igS32 i = 0; i < n; i++) {
            void* e = ((void**)p)[i];
            if (e)
                fn_8002B5E8(target, e, 0, index, 0, 0, 1);
        }
        return result;
    }
    if (fn_8005A5AC(meta, lbl_80233850))
        return fn_8002B5E8(target, p, meta, index, 0, 0,
                           *(igU8*)((char*)self + 0x42));
    return fn_8002B5E8(target, p, meta, index, 0, 0, 1);
}
