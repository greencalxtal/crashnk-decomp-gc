// Engine unit .text 0x8008AE10..0x8008AFA0: attribute registration with two
// fields, byte-vector accessors and a vtable-driven byte reader (4
// functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_80239380;
extern char lbl_801FFB20[];
extern igF32 lbl_801E6EE8;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800AEF1C(void* field, igF32* vector);
void fn_80071A18(void* field, igS32 value);
void fn_8008AB38(void* self);
void fn_800E4608(void* arg, igU8 a, igU8 b, igU8 c, igU8 d);
}

struct Field {
    igU8 _00[0x26];
    igU8 b26;       // 0x26
    igU8 _27[0x30 - 0x27];
    void* p30;      // 0x30
};

extern "C" void fn_8008AE10() {
    igMetaObject* meta = lbl_80239380;
    char* const base = lbl_801FFB20;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x0C, 2);

    Field* field = (Field*)fn_80056674(meta, n);
    igF32 v[4];
    v[0] = lbl_801E6EE8;
    v[1] = lbl_801E6EE8;
    v[2] = lbl_801E6EE8;
    v[3] = lbl_801E6EE8;
    fn_800AEF1C(field, v);
    field->p30 = (void*)fn_8008AB38;

    field = (Field*)fn_80056674(meta, n + 1);
    fn_80071A18(field, -1);
    field->b26 = 0;

    fn_80056738(meta, base + 0x2C, base + 0x34, base + 0x3C, n);
}

struct Bytes {
    igU8 _00[0x0C];
    igU8 b0C;       // 0x0C
    igU8 b0D;       // 0x0D
    igU8 b0E;       // 0x0E
    igU8 b0F;       // 0x0F
};

extern "C" void fn_8008AEE8(Bytes* self, igU8 a, igU8 b, igU8 c, igU8 d) {
    self->b0C = a;
    self->b0D = b;
    self->b0E = c;
    self->b0F = d;
}

extern "C" void fn_8008AEFC(Bytes* self, void* arg) {
    fn_800E4608(arg, self->b0C, self->b0D, self->b0E, self->b0F);
}

extern "C" void fn_8008AF34(Bytes* self, void* arg) {
    igU8 a, b, c, d;
    ((void (*)(void*, igU8*, igU8*, igU8*, igU8*))VT(arg)[0x378 / 4])(arg, &a, &b, &c, &d);
    self->b0C = a;
    self->b0D = b;
    self->b0E = c;
    self->b0F = d;
}
