// Engine unit .text 0x8008CEA4..0x8008CF90: attribute registration with one
// field and two byte-range forwarders (3 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239418;
extern char lbl_80200630[];

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_8001F2FC(void* field, igS32 value);
void fn_800E4B5C(void* arg, igU8 a, igU8 b);
void fn_800E4B8C(void* arg, igU8* a, igU8* b);
}

struct Bytes {
    igU8 _00[0x0C];
    igU8 b0C;       // 0x0C
    igU8 b0D;       // 0x0D
};

extern "C" void fn_8008CEA4() {
    igMetaObject* meta = lbl_80239418;
    char* const base = lbl_80200630;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 1);
    void* field = fn_80056674(meta, n);
    fn_8001F2FC(field, 1);
    fn_80056738(meta, base + 0x28, base + 0x2C, base + 0x30, n);
}

extern "C" void fn_8008CF30(Bytes* self, void* arg) {
    fn_800E4B5C(arg, self->b0C, self->b0D);
}

extern "C" void fn_8008CF60(Bytes* self, void* arg) {
    fn_800E4B8C(arg, &self->b0C, &self->b0D);
}
