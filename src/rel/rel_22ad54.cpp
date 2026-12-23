// REL unit .text 0x22AD54..0x22AE1C: fn_1_22AD54. Clears the global slot
// lbl_604D4, takes a handle from fn_80100948(0), makes sure the global
// lbl_5FCA4 is set up (fn_1_22978C otherwise), registers fn_1_22AD24 with
// fn_801361BC and releases the handle.
#include "rel/twins.h"

extern "C" {
void fn_1_22978C();
void fn_1_22AD24();
void* fn_80100948(void* arg);
void fn_801361BC(void* a, void* b, void* c);
void fn_800590E4(void* p);
extern void* lbl_1_bss_604D4;
extern void* lbl_1_bss_5FCA4;
}

#define FIELD(T, base, off) (*(T*)((char*)(base) + (off)))

static void rc_release(void* p) {
    u32* refs = &FIELD(u32, p, 4);
    *refs -= 1;
    if ((*refs & 0x7FFFFF) == 0) {
        fn_800590E4(p);
    }
}

extern "C" void fn_1_22AD54() {
    lbl_1_bss_604D4 = 0;
    void* h = fn_80100948(0);
    if (lbl_1_bss_5FCA4 == 0 || (FIELD(u32, lbl_1_bss_5FCA4, 0x24) & 4) == 0) {
        fn_1_22978C();
    }
    fn_801361BC(h, lbl_1_bss_5FCA4, (void*)fn_1_22AD24);
    if (h != 0) {
        rc_release(h);
    }
}
