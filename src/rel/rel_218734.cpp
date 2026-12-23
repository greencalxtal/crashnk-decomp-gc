// main_rel unit .text 0x218734-0x2188E8
// Instantiate vvSortNode.
#include "rel/vv_sortable.h"

extern "C" void* lbl_1_data_31108[];

struct SortNode : ChainC<StrFlat> {
    u32 otOffset;     // 0x20
    float fOffset;    // 0x24
    s32 sorterMode;   // 0x28
    u32 package;      // 0x2C
    SortNode() { vt = lbl_1_data_31108; }
    ~SortNode() { vt = lbl_1_data_31108; }
};

INSTANTIATE(fn_1_218734, SortNode)
