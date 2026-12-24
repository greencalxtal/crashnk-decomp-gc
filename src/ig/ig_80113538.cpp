// Engine unit .text 0x80113538..0x801136D0: fn_80113538 creates a 0x20-byte
// igNamedObject, sets its vtable chain and releases its three owned references
// (+0x1C, +0x10, +0x0C) and its string at +0x08 on destruction. Flags:
// cflags_engine (GC/2.7).

#include "ig/ig_types.h"

struct NamedObj {
    void** vtable;   // 0x00
    igU32 refCount;  // 0x04
    void* _08;       // 0x08: reference-counted string (block header at -8)
    void* _0C;       // 0x0C
    void* _10;       // 0x10
    igU8 _14[8];
    void* _1C;       // 0x1C
};

struct StringHeader {
    void* block;
    igS32 count;
};

struct NamedContext {
    igU8 _000[0x390];
    igU32 slot390; // 0x390: byte offset of the default-value slot
};

extern "C" {
extern NamedContext* lbl_802329D0;
extern igU8 __vt__13igNamedObject[];
extern igU8 lbl_80219D14[];
extern igU8 lbl_80218990[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* object);
void fn_8006BD54(void* block, void* header);

void* fn_80113538(void);
}

static inline void releaseRef(void* p) {
    if (p) {
        igU32* count = (igU32*)((igU8*)p + 4);
        *count = *count - 1;
        if ((*count & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

extern "C" void* fn_80113538(void) {
    NamedObj* obj = (NamedObj*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vtable = (void**)__vt__13igNamedObject;
        obj->_08 = 0;
        obj->vtable = (void**)lbl_80219D14;
        obj->_0C = 0;
        obj->_10 = 0;
        obj->vtable = (void**)lbl_80218990;
        obj->_1C = 0;
    }
    // shortcut: retail reads the slot even when the allocation failed; that
    // read from address `offset` is not reproduced here.
    void* value = 0;
    if (obj) {
        value = *(void**)((igU8*)obj + lbl_802329D0->slot390);
        obj->vtable = (void**)lbl_80218990;
        releaseRef(obj->_1C);
        obj->vtable = (void**)lbl_80219D14;
        releaseRef(obj->_10);
        releaseRef(obj->_0C);
        obj->vtable = (void**)__vt__13igNamedObject;
        if (obj->_08) {
            StringHeader* h = (StringHeader*)((igU8*)obj->_08 - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        __dl__8igObjectFPv(obj);
    }
    return value;
}
