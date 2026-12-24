// ig unit .text 0x800C1AB8-0x800C1B14
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023A690;
extern char lbl_8020A310[];
void* fn_80054328(void* a, void* b, void* c, igS32 n);
}

extern "C" void* fn_800C1AB8() {
    char* const base = lbl_8020A310;
    if (!lbl_8023A690)
        lbl_8023A690 = fn_80054328(base + 0x554, base + 0x47C, base + 0x4E8, 0x1B);
    return lbl_8023A690;
}
