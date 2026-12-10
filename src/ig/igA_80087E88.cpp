// Engine unit .text 0x80087E88..0x80088008: attribute registration with
// three fields whose defaults come from lazily created globals, plus a
// post-registration callback (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_802392A8;
extern char lbl_801FEC40[];
extern void* lbl_80232AD8;
extern void* lbl_802392D8;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* context);
void fn_80056B24(void* callback);
void fn_80088028();
}

/* Attribute field: default pointer at +0x38, flags byte at +0x34. */
struct Field {
    igU8 _00[0x34];
    igU8 flag;      // 0x34
    igU8 _35[3];
    void* value;    // 0x38
};

/* The shared default object is created on first use from the engine context. */
static void* shared(void*& global) {
    if (!global)
        global = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    return global;
}

extern "C" void fn_80087E88() {
    igMetaObject* meta = lbl_802392A8;
    char* const base = lbl_801FEC40;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 3);

    Field* field = (Field*)fn_80056674(meta, n);
    field->value = shared(lbl_80232AD8);
    field->flag = 1;

    field = (Field*)fn_80056674(meta, n + 1);
    field->value = shared(lbl_80232AD8);
    field->flag = 1;

    field = (Field*)fn_80056674(meta, n + 2);
    field->value = shared(lbl_802392D8);
    field->flag = 1;

    fn_80056738(meta, base + 0x58, base + 0x64, base + 0x70, n);
    fn_80056B24((void*)fn_80088028);
}
