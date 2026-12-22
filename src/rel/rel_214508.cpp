// REL unit .text 0x214508..0x214578: recreates the shared string table
// lbl_1_bss_5D564 (refcounted) from the current memory pool.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

#include "ig/ig_object.h"

extern "C" {
extern igObject* lbl_1_bss_5D564;
void* fn_8004E1C0();
igObject* fn_8006D214(void* pool);
}

extern "C" void fn_1_214508() {
    void* pool = fn_8004E1C0();
    if (lbl_1_bss_5D564)
        lbl_1_bss_5D564->release();
    lbl_1_bss_5D564 = fn_8006D214(pool);
}
