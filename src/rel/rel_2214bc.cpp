// REL unit .text 0x2214BC..0x221618: vvCorona_getMetaObject, the once-only setup
// of the corona class registry (lbl_1_bss_5EB70). It registers the class with
// its factory, field table and hooks, then returns the class object through out.
#include "rel/vv_ref.h"

struct Bss5EB70 {
    u8 pad0[0x495];
    u8 flag;      // 0x495
    s8 guard;     // 0x496
    u8 pad497[0x4A8 - 0x497];
};

extern "C" {
extern Bss5EB70 lbl_1_bss_5EB70;
void fn_80112058();
void fn_1_ECF20();
void fn_1_221618();
void* fn_1_221150();
void fn_1_22166C();
void fn_1_2218F0();
extern char lbl_1_data_31EB0[];
extern char lbl_1_data_31EC0[];
}

extern "C" void vvCorona_getMetaObject(FRt** out) {
    if (lbl_1_bss_5EB70.guard == 0) {
        lbl_1_bss_5EB70.flag = 0;
        lbl_1_bss_5EB70.guard = 1;
    }
    if (lbl_1_bss_5EB70.flag == 0) lbl_1_bss_5EB70.flag = 1;

    FRt* tmp = 0;
    fn_80057240(&tmp, 0, (u8*)&lbl_1_bss_5EB70 + 0x4A8, (void*)fn_80112058, (void*)fn_1_ECF20,
                (void*)fn_1_221618, lbl_1_data_31EC0, 0x80, (void*)fn_1_221150, 0,
                (void*)fn_1_22166C, (void*)fn_1_2218F0, lbl_1_data_31EB0);
    FRt* t = tmp;
    if (t) t->addRef();
    if (tmp) tmp->release();
    *out = t;
    if (*out) (*out)->addRef();
    if (t) t->release();
}
