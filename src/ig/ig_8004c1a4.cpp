// ig unit .text 0x8004C1A4-0x8004C214: forwards self to the engine hook at lbl_80233B78, or fn_80073644 when it is unset.
#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_8003DA40();
extern "C" void* fn_80073644(void* self);
extern "C" igU8 fn_8005A5AC(void* obj, void* meta);
extern "C" void* lbl_80233B78;
extern "C" void* lbl_80233940;
extern "C" void* lbl_802335F0;
extern "C" void* lbl_80233838;
extern "C" void* lbl_80233850;

// Dummy virtuals put call() at retail slot 0x10 (8 + 4 * 2).
struct HookVt {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1();
    virtual void* call(void* self);
};

extern "C" void* fn_8004C1A4(void* self) {
    if (lbl_80233B78 == 0)
        fn_8003DA40();
    void* hook = lbl_80233B78;
    if (hook)
        return ((HookVt*)hook)->call(self);
    return fn_80073644(self);
}
