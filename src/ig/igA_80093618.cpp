// Engine unit .text 0x80093618..0x800936D4: registers one field of a meta
// class and forwards a buffer to a stream (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239578;
extern char lbl_80201D90[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_8001F2FC(void* field, igS32 n);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800E3978(igS32 handle, igS32 mode, void* buffer);
}

extern "C" void fn_80093618() {
    igMetaObject* meta = lbl_80239578;
    char* const base = lbl_80201D90;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 1);
    void* field = fn_80056674(meta, n);
    fn_8001F2FC(field, 1);
    fn_80056738(meta, base + 0x28, base + 0x2C, base + 0x30, n);
}

extern "C" void fn_800936A4(void* self, igS32 handle) {
    fn_800E3978(handle, 1, (char*)self + 0x0C);
}
