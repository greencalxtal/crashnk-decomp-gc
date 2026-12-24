// Engine unit .text 0x800BA504..0x800BA57C: igCustomMatrixState field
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
extern igMetaObject* lbl_8023A2D0;
extern char lbl_80208FD0[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
}

extern "C" void fn_800BA504() {
    igMetaObject* meta = lbl_8023A2D0;
    Table* table = (Table*)lbl_80208FD0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, table->name, 1);
    fn_80056738(meta, table->a, table->b, table->c, n);
}
