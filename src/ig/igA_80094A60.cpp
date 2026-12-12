// Engine unit .text 0x80094A60..0x80094BA4: registers one field of a meta
// class with a handler, plus a float setter and two stream helpers
// (4 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_802395C8;
extern char lbl_80202450[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80031D30(void* field, const char* name);
void fn_800E3978(igS32 handle, igS32 mode, void* buffer);
void fn_800A66FC(void* out);
void fn_800C803C();
}

extern "C" void fn_80094A60() {
    igMetaObject* meta = lbl_802395C8;
    char* const base = lbl_80202450;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 1);
    void* field = fn_80056674(meta, n);
    fn_80031D30(field, base + 0x38);
    *(void**)((char*)field + 0x34) = (void*)fn_800C803C;
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}

extern "C" void fn_80094AFC(void* self, igF32 value) {
    *(igF32*)((char*)self + 0x1C) = value;
}

extern "C" void fn_80094B04(void* self, igS32 handle) {
    fn_800E3978(handle, 0, (char*)self + 0x0C);
}

extern "C" void fn_80094B34(void** self, void** arg) {
    igF32 buf[16];
    fn_800A66FC(buf);
    ((void (*)(void*, igS32, void*))(*(void***)arg)[0x330 / 4])(arg, 0, buf);
    ((void (*)(void*, void*))(*(void***)self)[0x74 / 4])(self, buf);
}
