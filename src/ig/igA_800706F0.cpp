// Engine unit .text 0x800706F0..0x80070824: class registration with four
// callback fields and a default-value field (1 function, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233CA8;  /* object of the registered class */
extern char lbl_801FD248[];  /* registration data of this class */

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
char* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80071A18(char* field, igS32 value);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80031D30(void* field, char* name);
void fn_80070938();
void fn_80070824();
void fn_80070880();
void fn_800708DC();
void fn_8003F17C();
}

// Registered object: the class callback at 0x3C.
struct RegObj {
    igU8 _00[0x3C];
    void (*cb3C)();
};

// Registered field: the callback at 0x34.
struct CallbackField {
    igU8 _00[0x34];
    void (*cb34)();
};

extern "C" void fn_800706F0() {
    igMetaObject* meta = (igMetaObject*)lbl_80233CA8;
    char* base = lbl_801FD248;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x0C, 0xA);

    CallbackField* field = (CallbackField*)fn_80056674(meta, n);
    fn_80031D30(field, base + 0x110);
    field->cb34 = fn_80070938;

    field = (CallbackField*)fn_80056674(meta, n + 1);
    fn_80031D30(field, base + 0x114);
    field->cb34 = fn_80070824;

    field = (CallbackField*)fn_80056674(meta, n + 2);
    fn_80031D30(field, base + 0x118);
    field->cb34 = fn_80070880;

    field = (CallbackField*)fn_80056674(meta, n + 3);
    fn_80031D30(field, base + 0x11C);
    field->cb34 = fn_800708DC;

    fn_80071A18(fn_80056674(meta, n + 6), 0x1000);
    fn_80056738(meta, base + 0x98, base + 0xC0, base + 0xE8, n);
    ((RegObj*)lbl_80233CA8)->cb3C = fn_8003F17C;
}
