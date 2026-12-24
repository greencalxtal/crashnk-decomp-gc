// ig unit .text 0x8004C29C-0x8004C3E8: resolves the child object for self (table at +0x2C or the list at obj+0xA8),
// then calls the virtual at self+0x50 with the object from obj+0x104. The refcounts on ctx are kept as in retail.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_8003DA40();
extern "C" void fn_80073644(void* self);
extern "C" igU8 fn_8005A5AC(void* obj, void* meta);
extern "C" void* lbl_80233B78;
extern "C" void* lbl_80233940;
extern "C" void* lbl_802335F0;
extern "C" void* lbl_80233838;
extern "C" void* lbl_80233850;

extern "C" void fn_800590E4(igObject* object);

extern "C" void fn_8004C29C(void* self, void* obj) {
    void* ctx = FLD(void*, obj, 0xDC);
    void* list = FLD(void*, obj, 0xA8);
    igS32 r6 = 0x10;
    ADDREF(ctx);
    igS32 idx = FLD(igS32, self, 0x2C);
    if (idx >= 0) {
        r6 = ((igS32*)FLD(void*, ctx, 0x10))[idx];
    } else if (list && FLD(igS32, self, 0x28) >= 0) {
        igS32 slot = FLD(igS32, self, 0x28);
        void* child = ((void**)FLD(void*, list, 0x10))[slot];
        FLD(void*, self, 0x24) = child;
        r6 = ((igS32 (*)(void*))VFN(child, 0x60))(child);
    }
    if (r6 <= 4) {
        void* o = FLD(void*, obj, 0x104);
        void* res = ((void* (*)(void*, void*))VFN(o, 0xB4))(o, FLD(void*, self, 0x1C));
        ((void (*)(void*, void*))VFN(self, 0x50))(self, res);
    } else {
        void* o = FLD(void*, obj, 0x104);
        void* res = ((void* (*)(void*, void*, igU32))VFN(o, 0xB8))(o, FLD(void*, self, 0x1C), (igU16)r6);
        ((void (*)(void*, void*))VFN(self, 0x50))(self, res);
    }
    RELEASE(ctx);
}
