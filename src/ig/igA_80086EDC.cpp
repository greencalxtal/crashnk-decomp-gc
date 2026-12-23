// Engine unit .text 0x80086EDC..0x80086FB0: base-class id reset and the
// registry/flag check that assigns the next mirror id (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
void fn_80058A54();
igS32 fn_8005695C(void* self, void* meta);
void fn_80088048();
extern void* lbl_802392B8;
extern igS16 lbl_80239288;
}

/* Meta field object: id word at +8, flag byte at +0x1A.  The id reset
 * (fn_80086EDC) stores only its low halfword; the assign
 * (fn_80086F24) stores the whole sign-extended word. */
struct Field {
    igU8 _00[8];
    igS32 id;       // 0x08
    igU8 _0C[0x1A - 0x0C];
    igU8 flag;      // 0x1A
};

extern "C" void fn_80086EDC(Field* self) {
    fn_80058A54();
    void* meta = ((void* (*)(void*))VT(self)[0x4C / 4])(self);
    *(igS16*)((char*)self + 8) = (igS16)*(igS32*)((char*)meta + 8);
}

extern "C" void fn_80086F24(Field* self) {
    void* registry = lbl_802392B8;
    if (!registry || !(*(igU32*)((char*)registry + 0x24) & 4))
        fn_80088048();
    if ((igU8)fn_8005695C(self, lbl_802392B8) && !self->flag) {
        igS16 id = lbl_80239288;
        lbl_80239288 = id + 1;
        self->id = id;
    }
}
