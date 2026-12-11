// Engine unit .text 0x80053BE0..0x80053D98: pooled create-or-register wrapper
// of the 0x4C-byte class (fn_80053BE0) and the context-slot factory that tears
// the temporary down (fn_80053C98) (2 functions).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F9B50[];
extern char lbl_801FB55C[];
extern char lbl_801F9E10[];
extern void* lbl_802335B0;
void* fn_80053B9C(void* self);
void* fn_80058F80(igS32 size, void* a, void* b);
void fn_80058A78(void* self, void* name);
void* fn_80053AB8(void* self, void* a, igS32 b);
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __dl__8igObjectFPv(void* self);
void fn_8006BD54(void* block, void* header);
}

extern "C" void* fn_80053BE0(void* arg) {
    void* result;
    void* global = lbl_802335B0;
    if (global && (*(igU32*)((char*)global + 0x24) & 4)) {
        void* p = fn_80058F80(0x4C, *(void**)((char*)global + 0x20), arg);
        if (p)
            p = fn_80053B9C(p);
        result = p;
        fn_80058A78(result, lbl_802335B0);
    } else {
        void* p = fn_80058F80(0x4C, 0, arg);
        if (p)
            p = fn_80053AB8(p, lbl_802335B0, 1);
        result = p;
    }
    return result;
}

extern "C" void* fn_80053C98() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x4C, 0);
    if (obj)
        obj = fn_80053B9C(obj);
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = (void*)lbl_801F9B50;
        if ((char*)obj + 0x48) {
            igObject* p48 = *(igObject**)((char*)obj + 0x48);
            if (p48)
                p48->release();
        }
        *(void**)obj = (void*)lbl_801FB55C;
        *(void**)obj = (void*)lbl_801F9E10;
        if ((char*)obj + 0xC) {
            char* s = *(char**)((char*)obj + 0xC);
            if (s) {
                igStringHeader* h = (igStringHeader*)(s - 8);
                if (--h->count == 0)
                    fn_8006BD54(h->block, h);
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
