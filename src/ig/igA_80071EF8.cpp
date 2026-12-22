// Engine unit .text 0x80071EF8..0x80071FCC: factory of a 0x38-byte object
// with one string reference, returning the default-value slot (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FD8E8[];
extern void* lbl_801FDA20[];
extern void* lbl_801F9E10[];
void fn_80072474(void*);
}

struct EngineObj38 {
    void** vtable;     // 0x00
    igU32 refCount;    // 0x04
    igU8 _08[0x04];
    char* str0C;       // 0x0C
    igU8 _10[0x28];
};

extern "C" igS32 fn_80071EF8() {
    EngineObj38* obj = (EngineObj38*)igObject::operator new(0x38, 0);
    if (obj != 0) {
        fn_80072474(obj);
        obj->vtable = lbl_801FD8E8;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        // inlined destructor chain: every base level tests `this` again
        obj->vtable = lbl_801FD8E8;
        if (obj != 0) {
            obj->vtable = lbl_801FDA20;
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
