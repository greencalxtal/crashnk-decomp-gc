// Engine unit .text 0x8004F998..0x8004FB34: accessors of the engine object at
// lbl_802334F8 (5 functions, 0x19C bytes). The class has a vtable, an array of
// 0x27 refcounted object pointers at +4, an array of 0x27 name strings at
// +0xA0 and a flag word at +0x13C (see igA_4fb34.cpp). Retail names unknown;
// the functions keep their fn_ symbols.
// Flags: cflags_engine in configure.py (GC/2.7).
#ifdef PORT
#include <string.h>
#else
extern "C" int strcmp(const char* a, const char* b);
#endif

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern char* lbl_802334E4;
extern char lbl_801F8F9C[];
}

// An entry of the +4 array: an igObject-like value with the reference count
// in the low 23 bits of the word at +4.
struct igPoolEntry {
    void* vtable;    // +0
    igS32 refCount;  // +4
};

struct igMemoryPoolLocal {
    void* vtable;                  // +0x00
    igPoolEntry* objects[0x27];     // +0x04
    char* names[0x27];             // +0xA0
    igU32 flags;                   // +0x13C
};

// 0x8004F998: the object at +4[index], 0 when out of range.
extern "C" igPoolEntry* fn_8004F998(igMemoryPoolLocal* self, igS32 index) {
    bool found = false;
    if (index >= 0 && index < 0x27)
        found = true;
    if (found)
        return self->objects[index];
    return 0;
}

// 0x8004F9D0: find a name in the +0xA0 array and return the virtual +0x08
// result for its index; the engine default when the name is missing.
extern "C" void* fn_8004F9D0(igMemoryPoolLocal* self, char* name) {
    if (name != 0 && name[0] != 0) {
        for (igS32 i = 0; i < 0x27; i++) {
            if (self->names[i] != 0 && strcmp(self->names[i], name) == 0)
                return ((igObjectVt*)self)->v0x008((void*)i);
        }
    }
    return lbl_802334E4;
}

// 0x8004FA74: replace the object at +4[index], keeping the reference counts.
extern "C" void fn_8004FA74(igMemoryPoolLocal* self, igS32 index,
                            igPoolEntry* value) {
    if (index < 0)
        return;
    if (index >= 0x27)
        return;
    igPoolEntry* old = self->objects[index];
    self->objects[index] = value;
    if (value != 0)
        value->refCount++;
    if (old != 0) {
        old->refCount--;
        if ((old->refCount & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)old);
    }
}

// 0x8004FAE8: the name at +0xA0[index], the engine default when out of range.
extern "C" char* fn_8004FAE8(igMemoryPoolLocal* self, igS32 index) {
    if (index >= 0 && index < 0x27)
        return self->names[index];
    return lbl_801F8F9C;
}

// 0x8004FB14: store a name at +0xA0[index] when in range.
extern "C" void fn_8004FB14(igMemoryPoolLocal* self, igS32 index, char* name) {
    if (index < 0)
        return;
    if (index >= 0x27)
        return;
    self->names[index] = name;
}
