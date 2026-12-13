// Engine unit .text 0x8008D1F0..0x8008D354: two-field attribute registration
// and two container walks that call one vtable slot per element (3 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_80239420;
extern char lbl_80200750[];

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800710F8(void* field, igS32 n);
}

/* A list of objects: element count at +8, storage at +0x10. */
struct Node {
    void* vt;
};

struct List {
    igU8 _00[8];
    igS32 count;    // 0x08
    igU8 _0C[4];
    Node** items;   // 0x10
};

struct Owner {
    igU8 _00[0x0C];
    List* list;     // 0x0C
};

typedef void (*FnCall)(void*, void*);

extern "C" void fn_8008D1F0() {
    igMetaObject* meta = lbl_80239420;
    char* const base = lbl_80200750;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 2);
    void* field = fn_80056674(meta, n + 1);
    fn_800710F8(field, 0xFF);
    fn_80056738(meta, base + 0x34, base + 0x3C, base + 0x44, n);
}

extern "C" void fn_8008D27C(Owner* self, void* arg) {
    List* list = self->list;
    Node** p = list->items;
    Node** end = p + list->count;
    while (p < end) {
        Node* node = *p;
        ((igObjectVt*)node)->v0x054(arg);
        p++;
    }
}

extern "C" void fn_8008D2E8(Owner* self, void* arg) {
    List* list = self->list;
    Node** p = list->items;
    Node** end = p + list->count;
    while (p < end) {
        Node* node = *p;
        ((igObjectVt*)node)->v0x068(arg);
        p++;
    }
}
