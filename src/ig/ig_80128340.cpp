// ig unit .text 0x80128340-0x80128448 (3 functions): name and id of one entry of the list
// at +0x10, and the default word of a temporary 0x18-byte named object.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_8021B928[];

struct Entry : igObject {
    const char* name;  // +0x08
    igS32 id;          // +0x0C
};

struct EntryList : igObject {
    igS32 count;  // +0x08
    igS32 _0C;
    Entry** data;  // +0x10
};

struct Holder : igObject {
    igU8 _08[0x10 - 0x08];
    EntryList* entries;  // +0x10
};

struct Leaf : Named<Str> {
    igU8 _0C[0x18 - 0x0C];
    Leaf() { vt = lbl_8021B928; }
    ~Leaf() { vt = lbl_8021B928; }
};

extern "C" const char* fn_80128340(Holder* self, igS32 i) {
    return self->entries->data[i]->name;
}

extern "C" igS32 fn_80128358(Holder* self, igS32 i) {
    return self->entries->data[i]->id;
}

extern "C" igU32 fn_80128370() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
