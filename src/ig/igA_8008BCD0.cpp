// Engine unit .text 0x8008BCD0..0x8008BDD0: attribute registration with one
// field and a type-checked teardown (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_802393E0;
extern char lbl_802000E0[];

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80031D30(void* field, const char* name);
void fn_800C8208();
igS32 fn_8005645C(void* meta, igS32 value);
void fn_80058A5C(void* self);
}

struct Field {
    igU8 _00[0x34];
    void* p34;      // 0x34
};

extern "C" void fn_8008BCD0() {
    igMetaObject* meta = lbl_802393E0;
    char* const base = lbl_802000E0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x10, 2);

    Field* field = (Field*)fn_80056674(meta, n + 1);
    fn_80031D30(field, base + 0x44);
    field->p34 = (void*)fn_800C8208;

    fn_80056738(meta, base + 0x2C, base + 0x34, base + 0x3C, n);
}

extern "C" void fn_8008BD6C(void* self) {
    void* meta = ((void* (*)(void*))VT(self)[0x4C / 4])(self);
    if (fn_8005645C(meta, 1) == 0)
        ((void (*)(void*))VT(self)[0x64 / 4])(self);
    fn_80058A5C(self);
}
