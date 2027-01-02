// ig unit .text 0x8004E1FC-0x8004E2A4: appends self to the list at lbl_802334F0 (vt 0x68 true) or lbl_802334EC,
// or stores it into a free slot when the list has 0x1F entries.
#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_8004F888(void* vec, void* item);
extern "C" igS32 fn_8004F844(void* pool, void* item);
extern "C" void* lbl_802334EC;
extern "C" void* lbl_802334F0;

struct Ig8004Obj {
    IG_MWCC_VT_HEADER();
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual igU8 kind();
};

extern "C" void fn_8004E1FC(void* self) {
    igU8 kind = ((Ig8004Obj*)self)->kind();
    void* list = kind ? lbl_802334F0 : lbl_802334EC;
    if (FLD(igS32, list, 0x4) < 0x1F) {
        fn_8004F888(list, self);
        return;
    }
    igS32 idx = fn_8004F844(list, 0);
    if (idx == -1)
        fn_8004F888(list, self);
    else
        FLD(void**, list, 0)[idx] = self;
}
