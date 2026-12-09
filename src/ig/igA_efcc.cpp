// Engine unit .text 0x8005EFCC..0x8005F028: lazy singleton getter
// (1 function): builds the object once and caches it in .bss.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802338E0;
extern char lbl_801FAE20[];
void* fn_80054328(void* a, void* b, void* c, igS32 n);
}

extern "C" void* fn_8005EFCC() {
    char* base = lbl_801FAE20;
    if (!lbl_802338E0)
        lbl_802338E0 = fn_80054328(base + 0x4C, base + 0x34, base + 0x40, 3);
    return lbl_802338E0;
}
