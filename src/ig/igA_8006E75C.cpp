// Engine unit .text 0x8006E75C..0x8006E94C: class registration with nine
// fields, four of them backed by lazily created value descriptors (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80233B50;  /* meta object of the registered class */
extern igU32 lbl_80232B20;          /* lazily created value descriptors */
extern igU32 lbl_80232AF8;
extern igU32 lbl_80233B28;
extern char lbl_801FCC28[];         /* registration data of this class */

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
char* fn_80056674(igMetaObject* meta, igS32 index, ...);
void fn_80071A18(char* field, igS32 value);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
igU32 fn_800575B0(void* pool);
}

// Registered field: the attribute flag at 0x34 and the value descriptor at
// 0x38.
struct MetaField {
    igU8 _00[0x34];
    igU8 attr34;
    igU8 _35[3];
    igU32 value38;
};

extern "C" void fn_8006E75C() {
    igMetaObject* meta = lbl_80233B50;
    char* base = lbl_801FCC28;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 9);
    fn_80071A18(fn_80056674(meta, n + 3), -1);
    fn_80071A18(fn_80056674(meta, n + 4), 1);

    MetaField* field = (MetaField*)fn_80056674(meta, n + 5);
    if (lbl_80232B20 == 0)
        lbl_80232B20 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_80232B20;
    field->attr34 = 1;

    field = (MetaField*)fn_80056674(meta, n + 6, lbl_80232B20);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_80232AF8;
    field->attr34 = 1;

    field = (MetaField*)fn_80056674(meta, n + 7, lbl_80232AF8);
    if (lbl_80233B28 == 0)
        lbl_80233B28 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_80233B28;
    field->attr34 = 1;

    field = (MetaField*)fn_80056674(meta, n + 8, lbl_80233B28);
    if (lbl_80233B28 == 0)
        lbl_80233B28 = fn_800575B0(lbl_802329D0->_34);
    field->value38 = lbl_80233B28;
    field->attr34 = 1;

    fn_80056738(meta, base + 0xC8, base + 0xEC, base + 0x110, n);
}
