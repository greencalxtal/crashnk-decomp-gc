// Engine unit .text 0x8005B4C0..0x8005B620: creates an igNamedObject-derived
// instance, registers it in the context slot and destroys the temporary
// through its members (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char __vt__13igNamedObject[];
void fn_8006BD54(void* block, void* header);
extern char lbl_801F2F50[];
extern char lbl_801FA868[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
}

struct Members {
    igU8 _00[8];
    igStringRef _08;
    igU8 _0C[0x10];
    igRef<igObject> _1C;
    igStringRef _20;
};

extern "C" void* fn_8005B4C0() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x30, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)__vt__13igNamedObject;
        *(void**)((char*)obj + 8) = 0;
        *(void**)obj = (void*)lbl_801F2F50;
        *(void**)obj = (void*)lbl_801FA868;
        *(void**)((char*)obj + 0x1C) = 0;
        *(void**)((char*)obj + 0x20) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = (void*)lbl_801FA868;
        if ((char*)obj + 0x20) {
            char* s20 = *(char**)((char*)obj + 0x20);
            if (s20) {
                igStringHeader* h = (igStringHeader*)(s20 - 8);
                if (--h->count == 0)
                    fn_8006BD54(h->block, h);
            }
        }
        if ((char*)obj + 0x1C) {
            igObject* p1c = *(igObject**)((char*)obj + 0x1C);
            if (p1c)
                p1c->release();
        }
        *(void**)obj = (void*)lbl_801F2F50;
        *(void**)obj = (void*)__vt__13igNamedObject;
        if ((char*)obj + 8) {
            char* s8 = *(char**)((char*)obj + 8);
            if (s8) {
                igStringHeader* h = (igStringHeader*)(s8 - 8);
                if (--h->count == 0)
                    fn_8006BD54(h->block, h);
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
