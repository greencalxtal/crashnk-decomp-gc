// ig unit .text 0x80045B6C-0x80045CE0
// Engine unit (2 functions): pooled create-or-register wrapper and default
// slot probe of the 0x34-byte class built by fn_80045B30.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233390;
void* fn_80045B30(void* self);
void* fn_80045A50(void* self, void* pool, igS32 flag);
void* fn_80058F80(igS32 size, void* a, void* b);
void fn_80058A78(void* self, void* name);
extern char lbl_801F7A74[];
extern char lbl_801F9E10[];
}

extern "C" void* fn_80045B6C(void* arg) {
    void* result;
    void* global = lbl_80233390;
    if (global && (*(igU32*)((char*)global + 0x24) & 4)) {
        void* p = fn_80058F80(0x34, *(void**)((char*)global + 0x20), arg);
        if (p)
            p = fn_80045B30(p);
        result = p;
        fn_80058A78(result, lbl_80233390);
    } else {
        void* p = fn_80058F80(0x34, 0, arg);
        if (p)
            p = fn_80045A50(p, lbl_80233390, 1);
        result = p;
    }
    return result;
}

struct Obj {
    void* vt;
    igU32 refCount;
    igU8 _08[4];
    igStringRef _0C;
    igU8 _10[0x24];
};

extern "C" igS32 fn_80045C24() {
    Obj* o = (Obj*)igObject::operator new(0x34, (igMemoryPool*)0);
    if (o)
        o = (Obj*)fn_80045B30(o);
    igS32 v = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vt = lbl_801F7A74;
        o->vt = lbl_801F9E10;
        o->_0C.~igStringRef();
        igObject::operator delete(o);
    }
    return v;
}
