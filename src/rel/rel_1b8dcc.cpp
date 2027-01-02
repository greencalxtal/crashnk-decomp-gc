// REL unit .text 0x1B8DCC..0x1B8E20 (inside auto/tu_1b8c28): fetch the boot
// manager at lbl_1_bss_730+0x54 and forward self to its virtual slot 0x2C.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

extern "C" {
extern char* lbl_1_bss_730;

char* fn_1_136A10(char* arg, int mode);

void fn_1_1B8DCC(char* self);
}

// Manager vtable: 9 dummies (0x08..0x28), slot 0x2C is forward(self).
struct Manager {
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
    virtual void forward(char* self);
};

void fn_1_1B8DCC(char* self) {
    Manager* manager = (Manager*)fn_1_136A10(*(char**)(lbl_1_bss_730 + 0x54), 0);
    manager->forward(self);
}
