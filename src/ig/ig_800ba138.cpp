// Engine unit .text 0x800BA138..0x800BA364: igClut field registration and the
// default-value instance of a named class (0x4C bytes).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

struct MetaField {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    void* _34;
    igU8 _38[4];
    void* _3C;
    void setFlag(igU8 value) { _26 = value; }
};

struct Table {
    char _00[0x8];
    char fields[0x68]; /* +0x08 */
    char a[0x1C];      /* +0x70 */
    char b[0x1C];      /* +0x8C */
    char c[0x1C];      /* +0xA8 */
    char name[4];      /* +0xC4 */
};

extern "C" {
extern void* lbl_8023A2B0;
extern char lbl_80208F08[];
extern void* lbl_80233D1C;
extern char __vt__13igNamedObject[];
extern char lbl_80209050[];
extern char lbl_80208FFC[];
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* name, int n);
MetaField* fn_80056674(void* meta, igS32 index);
void fn_80031D30(void* field, const char* name);
void fn_8001CBF4(void);
void fn_80045A94(void* field, igS32 value);
void fn_80071258(void);
void fn_8001F2FC(void* field, igS32 n);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 idx);
void fn_800A66FC(void* p);
}

extern "C" void fn_800BA138(void) {
    void* meta = lbl_8023A2B0;
    Table* table = (Table*)lbl_80208F08;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, table->fields, 7);
    MetaField* field = fn_80056674(meta, n);
    fn_80031D30(field, table->name);
    field->_34 = (void*)fn_8001CBF4;
    fn_80045A94(fn_80056674(meta, n + 2), -1);
    field = fn_80056674(meta, n + 3);
    if (lbl_80233D1C == 0)
        fn_80071258();
    field->_3C = lbl_80233D1C;
    fn_80045A94(fn_80056674(meta, n + 4), -1);
    field = fn_80056674(meta, n + 5);
    fn_8001F2FC(field, 1);
    field->setFlag(0);
    fn_80056674(meta, n + 6)->setFlag(0);
    fn_80056738(meta, table->a, table->b, table->c, n);
}

struct NamedInstance {
    void* vtable;
    igU32 refCount;
    igStringRef name; /* +0x08 */
    igU8 _0C[0x4C - 0x0C];
};

static inline void construct(NamedInstance* self) {
    self->vtable = lbl_80208FFC;
    fn_800A66FC(self->_0C);
}

extern "C" void* fn_800BA264() {
    NamedInstance* obj = (NamedInstance*)__nw__8igObjectFUlP12igMemoryPool(0x4C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vtable = __vt__13igNamedObject;
        *(void**)&obj->name = 0;
        obj->vtable = lbl_80209050;
        construct(obj);
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vtable = lbl_80208FFC;
        if (obj) {
            obj->vtable = lbl_80209050;
            if (obj) {
                obj->vtable = __vt__13igNamedObject;
                obj->name.~igStringRef();
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
