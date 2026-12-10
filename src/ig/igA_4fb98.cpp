// Engine unit .text 0x8004FB98..0x8004FE5C: constructor, flag setter and
// memory-pool initialiser of the engine object at lbl_802334F8 (3 functions,
// 0x2C4 bytes). The class layout is in igA_4f998.cpp. Retail names unknown;
// the functions keep their fn_ symbols.
// Flags: cflags_engine in configure.py (GC/2.7).
#ifdef PORT
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned long);
extern "C" int strcmp(const char* a, const char* b);
#endif

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern char lbl_801F9998[];
extern char* lbl_802329E4;
extern void* lbl_802334E4;
extern char lbl_801F8FB4[];
extern char s_igArenaMemoryPool[];
extern char __vt__igArenaMemoryPool[];
extern char __vt__igMallocMemoryPool[];
extern void fn_80006E00(void* object);
extern void* fn_8004E088(igU32 size, int zero, void* pool);
extern void fn_800525D4(void* object);
extern void fn_8004F5F8(void* object);
}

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

// 0x8004FB98: install the vtable, clear both arrays; a positive argument
// registers the object.
extern "C" igMemoryPoolLocal* fn_8004FB98(igMemoryPoolLocal* self,
                                          igS16 flags) {
    if (self != 0) {
        self->vtable = lbl_801F9998;
        memset(self->objects, 0, 0x9C);
        memset(self->names, 0, 0x9C);
        if (flags > 0)
            fn_80006E00(self);
    }
    return self;
}

// 0x8004FC10: store the flag word at +0x13C.
extern "C" void fn_8004FC10(igMemoryPoolLocal* self, igU32 value) {
    self->flags = value;
}

// 0x8004FC18: create the engine memory pool named by lbl_802329E4 (an arena
// pool by default), install it in the engine context and register it.
extern "C" void fn_8004FC18(igMemoryPoolLocal* self) {
    igPoolEntry* pool;
    if (lbl_802329E4 != 0) {
        if (strcmp(lbl_802329E4, s_igArenaMemoryPool) == 0) {
            pool = (igPoolEntry*)fn_8004E088(0x90, 0, lbl_802334E4);
            if (pool != 0) {
                fn_800525D4(pool);
                pool->vtable = __vt__igArenaMemoryPool;
                *(void**)((char*)pool + 0x10) = 0;
                *(void**)((char*)pool + 0x60) = 0;
            }
            lbl_802329D0->_30 = pool;
        } else if (strcmp(lbl_802329E4, lbl_801F8FB4) == 0) {
            pool = (igPoolEntry*)fn_8004E088(0x68, 0, lbl_802334E4);
            if (pool != 0) {
                fn_800525D4(pool);
                pool->vtable = __vt__igMallocMemoryPool;
                *(void**)((char*)pool + 0x0C) = 0;
                *(void**)((char*)pool + 0x44) = 0;
            }
            lbl_802329D0->_30 = pool;
        } else {
            pool = (igPoolEntry*)fn_8004E088(0x90, 0, lbl_802334E4);
            if (pool != 0) {
                fn_800525D4(pool);
                pool->vtable = __vt__igArenaMemoryPool;
                *(void**)((char*)pool + 0x10) = 0;
                *(void**)((char*)pool + 0x60) = 0;
            }
            lbl_802329D0->_30 = pool;
        }
    } else {
        pool = (igPoolEntry*)fn_8004E088(0x90, 0, lbl_802334E4);
        if (pool != 0) {
            fn_800525D4(pool);
            pool->vtable = __vt__igArenaMemoryPool;
            *(void**)((char*)pool + 0x10) = 0;
            *(void**)((char*)pool + 0x60) = 0;
        }
        lbl_802329D0->_30 = pool;
    }
    fn_8004F5F8(lbl_802329D0->_30);
    lbl_802329D0->_34 = lbl_802329D0->_30;
    ((igObjectVt2*)self)->v0x010((void*)0, lbl_802329D0->_30);
    ((igObjectVt2*)self)->v0x010((void*)3, lbl_802329D0->_34);
    ((igObjectVt2*)self)->v0x010((void*)1, lbl_802329D0->_34);
}
