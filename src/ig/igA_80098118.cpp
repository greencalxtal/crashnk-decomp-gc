// Engine unit .text 0x80098118..0x80098200: three methods of an object that
// forwards to a held sub-object (virtual slots 0x54/0x68) and passes a word of
// it to fn_800E8744 with the object's own 0x10 word (3 functions, equivalent
// in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
int fn_800E8744(void*, int, void*);
}

// The owning object: vtable at 0, the held sub-object at 0xC and a word that
// is forwarded as the third argument at 0x10.
struct Holder {
    void** vtable; // 0x00
    igU32 _04;
    igU32 _08;
    void* child;   // 0x0C
    void* arg;     // 0x10
};

// The held sub-object: a vtable at 0 and an id at 0x24.
struct Child {
    void** vtable; // 0x00
    igU8 _04[0x20];
    igS32 id;      // 0x24
};

// Virtual slot 0x68 on the sub-object.
extern "C" void fn_80098118(Holder* self, void* arg) {
    Child* child = (Child*)self->child;
    if (child != 0)
        (*(void (**)(Child*, void*))(*(char**)child + 0x68))(child, arg);
}

// The sub-object id (-1 when there is none) and the 0x10 word go to
// fn_800E8744, whose first argument is the caller's.
extern "C" void fn_80098150(Holder* self, void* out) {
    Child* child = (Child*)self->child;
    igS32 id = child != 0 ? child->id : -1;
    fn_800E8744(out, id, self->arg);
}

// Virtual slot 0x54, then the reloaded id is forwarded when it is >= 0.
extern "C" void fn_80098194(Holder* self, void* out) {
    Child* child = (Child*)self->child;
    if (child != 0) {
        (*(void (**)(Child*, void*))(*(char**)child + 0x54))(child, out);
        child = (Child*)self->child;
        igS32 id = child->id;
        if (id >= 0)
            fn_800E8744(out, id, self->arg);
    }
}
