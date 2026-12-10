// Engine unit .text 0x8008B7B0..0x8008BA14: ten-field attribute registration
// with a field callback and three lazily created pool values, the callback
// that builds a name table once, and a renderer bind pair (3 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_802393A8;
extern char lbl_801FFDC8[];
extern char lbl_801FFF88[];
extern void* lbl_802395D8;
extern void* lbl_8023AB10;
extern void* lbl_80239688;
extern igU32 lbl_802393D8;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80031D30(void* field, const char* name);
void* fn_800575B0(void* pool);
igU32 fn_80054328(const char* a, const char* b, const char* c, igS32 n);

igU32 fn_8008B92C();
}

extern "C" void fn_8008B7B0() {
    igMetaObject* meta = lbl_802393A8;
    char* const base = lbl_801FFDC8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x2C, 10);
    void* field = fn_80056674(meta, n);
    fn_80031D30(field, base + 0x144);
    *(void**)((char*)field + 0x34) = (void*)fn_8008B92C;
    field = fn_80056674(meta, n + 1);
    if (!lbl_802395D8)
        lbl_802395D8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_802395D8;
    field = fn_80056674(meta, n + 2);
    if (!lbl_8023AB10)
        lbl_8023AB10 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_8023AB10;
    field = fn_80056674(meta, n + 3);
    if (!lbl_80239688)
        lbl_80239688 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_80239688;
    fn_80056738(meta, base + 0xCC, base + 0xF4, base + 0x11C, n);
}

extern "C" igU32 fn_8008B92C() {
    char* const base = lbl_801FFF88;
    if (!lbl_802393D8)
        lbl_802393D8 = fn_80054328(base + 0xC8, base + 0xA0, base + 0xB4, 5);
    return lbl_802393D8;
}

typedef void (*Fn2)(void*, igU32);
typedef igU32 (*Fn1)(void*);

extern "C" void fn_8008B988(void* a, void* b) {
    Fn1 get1 = (Fn1)VT(b)[0x388 / 4];
    ((Fn2)VT(a)[0x78 / 4])(a, get1(b));
    Fn1 get2 = (Fn1)VT(b)[0x390 / 4];
    ((Fn2)VT(a)[0x74 / 4])(a, get2(b));
}
