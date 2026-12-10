// Engine unit .text 0x8008FEE4..0x8008FFA4: registers one field of a meta
// class and stores a lazily built global into it (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239480;
extern char lbl_80200E58[];
extern igU32 lbl_8023ACC8;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
igU32 fn_800575B0(void* arg);
}

struct Field {
    igU8 _00[0x38];
    igU32 w38;  // 0x38
};

extern "C" void fn_8008FEE4() {
    igMetaObject* meta = lbl_80239480;
    char* const base = lbl_80200E58;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 1);
    Field* field = (Field*)fn_80056674(meta, n);
    if (lbl_8023ACC8 == 0)
        lbl_8023ACC8 = fn_800575B0(lbl_802329D0->_34);
    field->w38 = lbl_8023ACC8;
    fn_80056738(meta, base + 0x30, base + 0x34, base + 0x38, n);
}
