// Engine unit .text 0x8008D5E4..0x8008D6B0: attribute registration with one
// field backed by a lazily created global, and a byte forwarder (2
// functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))
typedef void (*FnSet)(void*, void*);

extern "C" {
extern igMetaObject* lbl_80239430;
extern char lbl_80200888[];
extern void* lbl_802392D0;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* context);
}

struct Field {
    igU8 _00[0x34];
    igU8 b34;       // 0x34
    igU8 _35[3];
    void* p38;      // 0x38
};

extern "C" void fn_8008D5E4() {
    igMetaObject* meta = lbl_80239430;
    char* const base = lbl_80200888;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 1);

    Field* field = (Field*)fn_80056674(meta, n);
    if (!lbl_802392D0)
        lbl_802392D0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    field->p38 = lbl_802392D0;
    field->b34 = 1;

    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}

extern "C" void fn_8008D6DC(void* self, void* arg) {
    ((FnSet)VT(self)[0x74 / 4])(self, (void*)*(igU8*)((char*)arg + 0x130));
}
