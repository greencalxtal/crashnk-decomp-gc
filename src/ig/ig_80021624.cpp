// ig unit .text 0x80021624-0x80021798
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80232A40;
void* fn_800215E8(void* self);
void* fn_800214F0(void* self, void* pool, igS32 flag);
void* fn_80058F80(igS32 size, void* a, void* b);
void fn_80058A78(void* self, void* name);
}

extern "C" void* fn_80021624(void* arg) {
    void* result;
    void* global = lbl_80232A40;
    if (global && (*(igU32*)((char*)global + 0x24) & 4)) {
        void* p = fn_80058F80(0x34, *(void**)((char*)global + 0x20), arg);
        if (p)
            p = fn_800215E8(p);
        result = p;
        fn_80058A78(result, lbl_80232A40);
    } else {
        void* p = fn_80058F80(0x34, 0, arg);
        if (p)
            p = fn_800214F0(p, lbl_80232A40, 1);
        result = p;
    }
    return result;
}

// Unknown class; layout read from the retail code.
struct Obj {
    void* vt;         // 0
    igU32 refCount;   // 4
    igU8 _08[4];
    igStringRef _0C;  // 0x0C reference-counted string
    igU8 _10[0x24];
};


extern "C" char lbl_801F13EC[];
extern "C" char lbl_801F9E10[];

// Returns the class default-value slot, read through a temporary instance.
extern "C" igS32 fn_800216DC() {
    Obj* o = (Obj*)igObject::operator new(0x34, (igMemoryPool*)0);
    if (o)
        o = (Obj*)fn_800215E8(o);
    igS32 v = *(igS32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        // destructor chain: the class vtables are restored before the release
        o->vt = lbl_801F13EC;
        o->vt = lbl_801F9E10;
        o->_0C.~igStringRef();
        igObject::operator delete(o);
    }
    return v;
}
