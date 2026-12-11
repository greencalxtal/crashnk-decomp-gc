// Engine unit .text 0x8006D710..0x8006D7D4: factory of a 0x38-byte object
// with a string handle, returning the default-value slot (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801F9E10[];
extern void* lbl_801FCA80[];
void fn_80055B50(void*);
void fn_8006BD54(void* block, void* header);
}

// String handle: the pointer stored in the object points after an 8-byte
// header {data, count}; the count is shared.
struct StrHandle {
    void* data;   // -0x08
    igS32 count;  // -0x04
};

struct EngineObj38 {
    void** vtable;  // 0x00
    igU32 refCount; // 0x04
    igU8 _08[0x04];
    void* str0C;    // 0x0C
};

extern "C" igS32 fn_8006D710() {
    EngineObj38* obj = (EngineObj38*)igObject::operator new(0x38, 0);
    if (obj != 0) {
        fn_80055B50(obj);
        obj->vtable = lbl_801FCA80;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_801FCA80;
        obj->vtable = lbl_801F9E10;
        if (obj->str0C != 0) {
            StrHandle* handle = (StrHandle*)((char*)obj->str0C - 8);
            if (--handle->count == 0)
                fn_8006BD54(handle->data, handle);
        }
        igObject::operator delete(obj);
    }
    return value;
}
