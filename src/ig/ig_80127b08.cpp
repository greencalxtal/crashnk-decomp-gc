// Engine unit .text 0x80127B08..0x80127D18 (1 function): fn_80127B08. It
// builds a 0x24-byte engine object, reads the default-value slot the engine
// keeps at ctx->_390, then tears the object down through the inlined
// destructor chain (vtable lbl_8021B7A0 down to __vt__13igNamedObject) and
// frees it. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80218990[];
extern "C" char lbl_80218B6C[];
extern "C" char lbl_80219D14[];
extern "C" char lbl_8021B7A0[];
extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);
extern "C" igStringHeader* fn_800FA804(void* ref);

/* Drops one reference held at p and destroys p when the count reaches zero. */
static inline void releaseRef(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_80127B08() {
    char* o = (char*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (o) {
        __ct__8igObjectFv(o);
        *(igS32*)(o + 0x8) = 0;
        *(igS32*)(o + 0xC) = 0;
        *(igS32*)(o + 0x10) = 0;
        *(igS32*)(o + 0x1C) = 0;
        *(igS32*)(o + 0x20) = 0;
        *(void**)o = lbl_8021B7A0;
    }
    /* shortcut: retail reads the slot even when the allocation failed; here a
     * failed allocation yields 0 instead. */
    void* result = o ? *(void**)(o + lbl_802329D0->_390) : 0;
    if (o) {
        *(void**)o = lbl_80218B6C;
        releaseRef(*(void**)(o + 0x20));
        *(void**)o = lbl_80218990;
        releaseRef(*(void**)(o + 0x1C));
        *(void**)o = lbl_80219D14;
        releaseRef(*(void**)(o + 0x10));
        releaseRef(*(void**)(o + 0xC));
        *(void**)o = __vt__13igNamedObject;
        if (*(void**)(o + 0x8)) {
            igStringHeader* h = fn_800FA804(o + 0x8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
