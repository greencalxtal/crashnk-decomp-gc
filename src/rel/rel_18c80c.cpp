// REL unit .text 0x18C80C..0x18C8D8: registers a field of the global meta
// object (bss 4A0F8) and caches the class meta of lbl_802329D0->_34 in
// lbl_80233838 on first use.
#include "ig/ig_twins.h"

extern "C" void* lbl_1_bss_4A0F8;
extern "C" char lbl_1_data_20160[];
extern "C" void* lbl_80233838;
extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* table, igS32 count);
extern "C" igU8* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 value);

extern "C" void fn_1_18C80C() {
    void* obj = lbl_1_bss_4A0F8;
    char* base = lbl_1_data_20160;
    igS32 value = fn_80056B18(obj);
    fn_800566BC(obj, base + 0x6E8, 1);
    igU8* item = fn_80056674(obj, value);
    if (lbl_80233838 == 0)
        lbl_80233838 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(item + 0x38) = lbl_80233838;
    item[0x34] = 1;
    fn_80056738(obj, base + 0x6EC, base + 0x6F0, base + 0x6F4, value);
}
