// REL unit .text 0x169420..0x1694F8 (inside auto/tu_1690b4): releases the
// three owned handles at +4, +8 and +0xC (each through its own teardown and
// virtual slot 0x2C), clearing the slot.

// Object at *o: 9 dummies (0x08..0x28), slot 0x2C is the teardown.
#include "ig/ig_vtable_header.h"

struct Handle {
    IG_MWCC_VT_HEADER();
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void slot2C(char* o);
};

extern "C" {
void fn_1_1729AC(void*, int);
void fn_1_16AAA8(void*, int);
void fn_1_16F0E0(void*, int);

void fn_1_169420(char* self) {
    char* o = *(char**)(self + 4);
    if (o != 0) {
        fn_1_1729AC(o, -1);
        ((Handle*)*(void**)o)->slot2C(o);
        *(void**)(self + 4) = 0;
    }
    o = *(char**)(self + 8);
    if (o != 0) {
        fn_1_16AAA8(o, -1);
        ((Handle*)*(void**)o)->slot2C(o);
        *(void**)(self + 8) = 0;
    }
    o = *(char**)(self + 0xC);
    if (o != 0) {
        fn_1_16F0E0(o, -1);
        ((Handle*)*(void**)o)->slot2C(o);
        *(void**)(self + 0xC) = 0;
    }
}
}
