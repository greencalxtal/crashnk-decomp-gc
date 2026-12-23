// main_rel unit .text 0x219988-0x219B3C
// Instantiate.
#include "rel/vv_sortable.h"

extern "C" {
extern void* lbl_1_data_30F50[];
}

struct Cls219988 : ChainC<StrFlat> {
    u32 pad20;
    Cls219988() { vt = lbl_1_data_30F50; }
    ~Cls219988() { vt = lbl_1_data_30F50; }
};

INSTANTIATE(fn_1_219988, Cls219988)
