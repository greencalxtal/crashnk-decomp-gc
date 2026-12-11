// Engine unit .text 0x80067E44..0x80068090: class registration, a descriptor
// query and small buffer helpers (5 functions). Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_class.h"

typedef void (*FnV)(void*);
typedef igU8 (*FnU8)(void*);

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_802339F0;
extern char lbl_801FC168[];
extern void* lbl_80232EC0;
void* fn_800575B0(void* arg);
void fn_80072D28(void* field, igS32 v);
void fn_800600C0(void* o);
igU32 fn_8005A648(void* self, igU32 size);
void fn_8005A814(void* self, void* p);
}

extern "C" void fn_80067E44() {
    igMetaObject* meta = lbl_802339F0;
    char* base = lbl_801FC168;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 9);
    fn_80072D28(fn_80056674(meta, n), 4);
    void* field = fn_80056674(meta, n + 8);
    if (lbl_80232EC0 == 0)
        lbl_80232EC0 = fn_800575B0(lbl_802329D0->_34);
    *(igU32*)((char*)field + 0x38) = (igU32)lbl_80232EC0;
    fn_80056738(meta, base + 0xBC, base + 0xE0, base + 0x104, n);
}

extern "C" void fn_80067F18(void* self) {
    igU32 out18, out14, out10, outC, out8;
    void* o = *(void**)((char*)self + 0xC);
    ((void (*)(void*, void*))VT(o)[0x50 / 4])(&out18, o);
    o = *(void**)((char*)self + 0x10);
    ((void (*)(void*, void*))VT(o)[0x50 / 4])(&out14, o);
    o = *(void**)((char*)self + 0x14);
    ((void (*)(void*, void*, igS32))VT(o)[0x5C / 4])(&out10, o, 0);
    o = *(void**)((char*)self + 0x14);
    ((void (*)(void*, void*, igS32))VT(o)[0x64 / 4])(&outC, o, 0x7FFFFFFF);
    o = *(void**)((char*)self + 0x14);
    ((void (*)(void*, void*))VT(o)[0x50 / 4])(&out8, o);
}

extern "C" void fn_80067FC4(void* a) {
    if (((FnU8)VT(a)[0x58 / 4])(a) != 0)
        ((FnV)VT(a)[0x54 / 4])(a);
    fn_800600C0(a);
}

extern "C" void fn_80068020(void* self) {
    *(igU32*)((char*)self + 0x24) = fn_8005A648(self, *(igU32*)((char*)self + 0x18) * 4);
}

extern "C" void fn_80068058(void* self) {
    fn_8005A814(self, *(void**)((char*)self + 0x24));
    *(igU32*)((char*)self + 0x24) = 0;
}
