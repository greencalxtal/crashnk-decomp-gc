// Engine unit .text 0x80127504..0x801275C4 (1 function): fn_80127504, creates
// a 0x34-byte engine object, zeroes its members and returns the word that the
// engine's default-value slot (ctx->_390) points at inside it.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80218990[];
extern "C" char lbl_80219D14[];
extern "C" char lbl_8021B000[];
extern "C" char lbl_8021B600[];
extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void fn_80114208(void* object, igS32 flag);

extern "C" void* fn_80127504() {
    char* o = (char*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (o) {
        __ct__8igObjectFv(o);
        /* The inlined constructor chain: each base writes its vtable, only
         * the last one (the most derived) is left in the object. */
        *(void**)o = __vt__13igNamedObject;
        *(igS32*)(o + 0x8) = 0;
        *(void**)o = lbl_80219D14;
        *(igS32*)(o + 0xC) = 0;
        *(igS32*)(o + 0x10) = 0;
        *(void**)o = lbl_80218990;
        *(igS32*)(o + 0x1C) = 0;
        *(void**)o = lbl_8021B000;
        *(void**)o = lbl_8021B600;
        *(igS32*)(o + 0x24) = 0;
        *(igS32*)(o + 0x28) = 0;
        *(igS32*)(o + 0x2C) = 0;
        *(igS32*)(o + 0x30) = 0;
    }
    /* shortcut: retail reads the slot even when the allocation failed (a
     * wild load); here a failed allocation yields 0 instead. */
    void* result = o ? *(void**)(o + lbl_802329D0->_390) : 0;
    fn_80114208(o, 1);
    return result;
}
