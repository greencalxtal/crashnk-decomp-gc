// Engine unit .text 0x801488C4..0x80148940: event dispatch to virtual handlers.
// Vtable: 20 dummy slots put the handlers at 0x58, 0x5C, 0x60 (8 + 4 * n).
#include "ig/ig_twins.h"
#include "ig/ig_vtable_header.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

struct V {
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
    virtual void h58(const igS32* ev);
    virtual void h5c(const igS32* ev);
    virtual void h60(const igS32* ev);
};

extern "C" void fn_801488C4(void* self, const igS32* ev) {
    switch (*ev) {
    case 0:
        ((V*)self)->h58(ev);
        break;
    case 1:
        ((V*)self)->h5c(ev);
        break;
    default:
        if (FLD(void*, self, 0x8))
            ((V*)self)->h60(ev);
        break;
    }
}
