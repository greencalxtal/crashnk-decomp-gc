// Engine unit .text 0x80148C68..0x80148D9C: event dispatch by id to on/off virtual handlers.
// Vtable: 21 dummy slots put the handlers at 0x5C..0x78 (8 + 4 * n).
#include "ig/ig_twins.h"
#include "ig/ig_vtable_header.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" igU32 lbl_80242718, lbl_8024271C, lbl_80242720, lbl_80242724;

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
    virtual void d20();
    virtual void h5c();
    virtual void h60();
    virtual void h64();
    virtual void h68();
    virtual void h6c();
    virtual void h70();
    virtual void h74();
    virtual void h78();
};

extern "C" void fn_80148C68(void* self, const void* ev) {
    igU32 id = FLD(const igU32, ev, 0x8);
    igU8* data = FLD(igU8*, self, 0x8);
    V* v = (V*)self;
    if (id == lbl_80242718) {
        if (data[0xC])
            v->h5c();
        else
            v->h60();
    } else if (id == lbl_8024271C) {
        if (data[0xD])
            v->h64();
        else
            v->h68();
    } else if (id == lbl_80242720) {
        if (data[0xE])
            v->h6c();
        else
            v->h70();
    } else if (id == lbl_80242724) {
        if (data[0xF])
            v->h74();
        else
            v->h78();
    }
}
