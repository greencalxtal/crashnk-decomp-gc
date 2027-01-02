// ig unit .text 0x80045F2C-0x80045F98
// Engine unit (1 function): frees the block at +8 through the object's pool
// unless the class at lbl_80233398 has flag 4. Equivalent C.
#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
extern void* lbl_80233398;
void* fn_8005A8B4(void* self);
}

// Vtable view: 55 dummy slots, so the slot sits at vtable offset 0xE4.
struct VtView55 {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5();
    virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17();
    virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
    virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41();
    virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47();
    virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53();
    virtual void d54();
    virtual void slot(void* a);
};

extern "C" void fn_80045F2C(void* self) {
    void* meta = lbl_80233398;
    if (!meta || !(FLD(igU32, meta, 0x24) & 4)) {
        void* pool = fn_8005A8B4(self);
        ((VtView55*)pool)->slot(FLD(void*, self, 8));
        FLD(void*, self, 8) = 0;
    }
}
