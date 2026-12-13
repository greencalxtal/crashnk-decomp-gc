// Engine unit .text 0x8008C7AC..0x8008C89C: attribute registration with one
// field and a forwarding helper (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

#define VT(obj) (*(void***)(obj))
typedef void* (*FnGet)(void*);
typedef void (*FnSet)(void*, void*);

extern "C" {
extern igMetaObject* lbl_80239408;
extern char lbl_802003F0[];

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80031D30(void* field, const char* name);
void fn_800C8264();
}

struct Field {
    igU8 _00[0x34];
    void* p34;      // 0x34
};

extern "C" void fn_8008C7AC() {
    igMetaObject* meta = lbl_80239408;
    char* const base = lbl_802003F0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 1);

    Field* field = (Field*)fn_80056674(meta, n);
    fn_80031D30(field, base + 0x2C);
    field->p34 = (void*)fn_800C8264;

    fn_80056738(meta, base + 0x20, base + 0x24, base + 0x28, n);
}

extern "C" void fn_8008C848(void* self, void* arg) {
    ((igObjectVtBig*)self)->v0x074(((igObjectVtBig*)arg)->v0x398(arg));
}
