// Engine unit .text 0x800BAAB8..0x800BAB5C: igCustomVectorState field
// registration. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

struct Table {
    char _00[0x14];
    char name[0xC]; /* +0x14 */
    char a[4];      /* +0x20 */
    char b[4];      /* +0x24 */
    char c[4];      /* +0x28 */
};

extern "C" {
extern igMetaObject* lbl_8023A2E0;
extern char lbl_802091C8[];
extern const igF32 lbl_801E72F0[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, igS32 index);
void fn_800AEF1C(void* field, igF32* vector);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
}

struct Vector4 {
    igF32 v[4];
};

extern "C" void fn_800BAAB8() {
    igMetaObject* meta = lbl_8023A2E0;
    Table* table = (Table*)lbl_802091C8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, table->name, 1);
    void* field = fn_80056674(meta, n);
    Vector4 value;
    igF32 init = lbl_801E72F0[0];
    value.v[0] = init;
    value.v[1] = init;
    value.v[2] = init;
    value.v[3] = init;
    fn_800AEF1C(field, value.v);
    fn_80056738(meta, table->a, table->b, table->c, n);
}
