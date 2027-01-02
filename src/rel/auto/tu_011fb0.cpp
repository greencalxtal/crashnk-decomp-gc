// main_rel unit .text 0x11FB0-0x12048
// Walks a child list owned by one of two pointers in self and calls its virtual slot 0x9c
// (entry 39) once per child, passing the child index and &self[0x18].

// Dummy virtuals put the call slot at retail offset 0x9c (8 + 4 * 37).
#include "ig/ig_vtable_header.h"

struct ChildVt {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34();
    virtual void d35(); virtual void d36();
    virtual void call(int index, void* arg);
};

extern "C" void fn_1_11FB0(unsigned char* self) {
    if (*(unsigned long*)(self + 0x2c) == 0) {
        return;
    }
    // +0x40 selects which of the two owner slots (+0x3c or +0x38) is used.
    void** slot = (*(int*)(self + 0x40) != 0) ? (void**)(self + 0x3c) : (void**)(self + 0x38);
    unsigned char* owner = (unsigned char*)*slot;
    void* list = *(void**)(owner + 0xc);
    if (list == 0) {
        return;
    }
    int count = *(int*)((unsigned char*)list + 0xc);
    for (int i = 0; i < count; i++) {
        // Reload the child each time: the call may change owner->0xc.
        void* obj = *(void**)(owner + 0xc);
        ((ChildVt*)obj)->call(i, self + 0x18);
    }
}
