// REL unit .text 0x1B8D78..0x1B8DCC (inside auto/tu_1b8d78): fetches the boot
// manager at lbl_1_bss_730+0x54 and forwards self to its virtual slot 0x1C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

#include "ig/ig_vtable_header.h"

extern "C" {
extern char* lbl_1_bss_730;

char* fn_1_136A10(char* arg, int mode);

void* fn_1_1B8D78(char* self);
}

struct Manager {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* slot1C(char* self);  // 0x1C
};

void* fn_1_1B8D78(char* self) {
    char* manager = fn_1_136A10(*(char**)(lbl_1_bss_730 + 0x54), 0);
    return ((Manager*)manager)->slot1C(self);
}
