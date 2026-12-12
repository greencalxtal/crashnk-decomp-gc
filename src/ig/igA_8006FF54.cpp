// Engine unit .text 0x8006FF54..0x800700A4: class registration with two
// fields and a callback install (1 function, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233C88;  /* object of the registered class */
extern igU32 lbl_80233CA0;  /* lazily created value descriptors */
extern igU32 lbl_802339E0;
extern char lbl_801FD058[]; /* registration data of this class */

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
char* fn_80056674(igMetaObject* meta, igS32 index, ...);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
igU32 fn_800575B0(void* pool);
void fn_80056B24(void (*callback)(), void* object);
void fn_8003EE40();
void fn_800700C4();
}

// Registered object: the class flag at 0x18 and the callback at 0x3C.
struct RegObj {
    igU8 _00[0x18];
    igU8 flag18;
    igU8 _19[0x3C - 0x19];
    void (*cb3C)();
};

// Registered field: the attribute flag at 0x34 and the value descriptor at
// 0x38.
struct MetaField {
    igU8 _00[0x34];
    igU8 attr34;
    igU8 _35[3];
    igU32 value38;
};

extern "C" void fn_8006FF54() {
    RegObj* obj = (RegObj*)lbl_80233C88;
    obj->flag18 = 1;
    igMetaObject* meta = (igMetaObject*)lbl_80233C88;
    char* base = lbl_801FD058;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 2);

    MetaField* field = (MetaField*)fn_80056674(meta, n);
    if (lbl_80233CA0 == 0)
        lbl_80233CA0 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_80233CA0;
    field->attr34 = 1;

    field = (MetaField*)fn_80056674(meta, n + 1, lbl_80233CA0);
    if (lbl_802339E0 == 0)
        lbl_802339E0 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_802339E0;
    field->attr34 = 1;

#ifdef PORT
    // The port copies only the data objects some unit references, so the
    // retail layout around lbl_801FD058 is not preserved (the table words at
    // +0x38 live inside lbl_801FD088). Address them through their symbols.
    extern char lbl_801FD088[];
    char* tables = lbl_801FD088;
    fn_80056738(meta, tables + 0x08, tables + 0x10, tables + 0x18, n);
#else
    fn_80056738(meta, base + 0x38, base + 0x40, base + 0x48, n);
#endif
    obj->cb3C = fn_8003EE40;
    fn_80056B24(fn_800700C4, lbl_80233C88);
}
