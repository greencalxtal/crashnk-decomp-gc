// ig unit .text 0x80031998-0x80031A6C: factory of a 0x3c-byte object with one
// string reference, returning the default-value slot.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801F47B8[];
extern void* lbl_801F48E4[];
extern void* lbl_801F9E10[];
void fn_80031F00(void*);
}

struct EngineObj3C {
    void** vtable;     // 0x00
    igU32 refCount;    // 0x04
    igU8 _08[0x04];
    char* str0C;       // 0x0C
    igU8 _10[0x2C];
};

extern "C" igS32 fn_80031998() {
    EngineObj3C* obj = (EngineObj3C*)igObject::operator new(0x3C, 0);
    if (obj != 0) {
        fn_80031F00(obj);
        obj->vtable = lbl_801F47B8;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        // inlined destructor chain: every base level tests `this` again
        obj->vtable = lbl_801F47B8;
        if (obj != 0) {
            obj->vtable = lbl_801F48E4;
            if (obj != 0) {
                char** str = &obj->str0C;
                obj->vtable = lbl_801F9E10;
                if (str != 0 && obj->str0C != 0) {
                    igStringHeader* h = (igStringHeader*)(obj->str0C - 8);
                    if (--h->count == 0)
                        fn_8006BD54(h->block, h);
                }
            }
        }
        igObject::operator delete(obj);
    }
    return value;
}
