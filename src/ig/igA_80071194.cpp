// Engine unit .text 0x80071194..0x80071258: factory of a 0x34-byte object
// with one string reference, returning the default-value slot (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FD5AC[];
extern void* lbl_801F9E10[];
void fn_80055B50(void*);
}

struct EngineObj34 {
    void** vtable;     // 0x00
    igU32 refCount;    // 0x04
    igU8 _08[0x04];
    char* str0C;       // 0x0C
    igU8 _10[0x24];
};

extern "C" igS32 fn_80071194() {
    EngineObj34* obj = (EngineObj34*)igObject::operator new(0x34, 0);
    if (obj != 0) {
        fn_80055B50(obj);
        obj->vtable = lbl_801FD5AC;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_801FD5AC;
        obj->vtable = lbl_801F9E10;
        if (obj->str0C != 0) {
            igStringHeader* h = (igStringHeader*)(obj->str0C - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        igObject::operator delete(obj);
    }
    return value;
}
