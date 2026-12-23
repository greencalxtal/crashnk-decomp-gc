// REL unit .text 0x18B804..0x18B8D0: registers a field group of the global
// meta object (bss 4A0B8) under the data table at lbl_1_data_20160 and caches
// the class meta of lbl_802329D0->_34 in lbl_802399C8 on first use.
#include "ig/ig_twins.h"

extern "C" void* lbl_1_bss_4A0B8;
extern "C" char lbl_1_data_20160[];
extern "C" void* lbl_802399C8;
extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* table, igS32 count);
extern "C" igU8* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 value);

extern "C" void fn_1_18B804() {
    void* obj = lbl_1_bss_4A0B8;
    char* base = lbl_1_data_20160;
    igS32 value = fn_80056B18(obj);
    fn_800566BC(obj, base + 0x5F8, 3);
    igU8* item = fn_80056674(obj, value + 2);
    if (lbl_802399C8 == 0)
        lbl_802399C8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(item + 0x38) = lbl_802399C8;
    item[0x34] = 1;
    fn_80056738(obj, base + 0x610, base + 0x61C, base + 0x628, value);
}
