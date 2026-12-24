// Engine unit .text 0x80023630..0x80023710: attribute registration with
// three fields on the global meta object (1 function).
#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80232A60;
extern char lbl_801F16A0[];
extern void* lbl_80232A44;
extern void* lbl_80233650;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80069550(void* field, const char* name);
void fn_80021798();
}

/* Attribute field: flags byte at +0x35, default pointers at +0x38 / +0x3C. */
struct Field {
    igU8 _00[0x35];
    igU8 flag;      // 0x35
    igU8 _36[2];
    void* value;    // 0x38
    void* value2;   // 0x3C
};

extern "C" void fn_80023630() {
    igMetaObject* meta = lbl_80232A60;
    char* const base = lbl_801F16A0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 3);

    Field* field = (Field*)fn_80056674(meta, n);
    field->value = lbl_80233650;

    field = (Field*)fn_80056674(meta, n + 1);
    fn_80069550(field, 0);
    field->flag = 1;

    field = (Field*)fn_80056674(meta, n + 2);
    if (lbl_80232A44 == 0)
        fn_80021798();
    field->value2 = lbl_80232A44;

    fn_80056738(meta, base + 0x40, base + 0x4C, base + 0x58, n);
}
