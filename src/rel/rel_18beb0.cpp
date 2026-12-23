// REL unit .text 0x18BEB0..0x18BF28: field group registration of the global
// meta object (bss 4A0D0) under lbl_1_data_20160 (count 2 table).
#include "ig/ig_twins.h"

extern "C" void* lbl_1_bss_4A0D0;
extern "C" char lbl_1_data_20160[];
extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* table, igS32 count);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 value);

extern "C" void fn_1_18BEB0() {
    char* base = lbl_1_data_20160;
    void* obj = lbl_1_bss_4A0D0;
    igS32 value = fn_80056B18(obj);
    fn_800566BC(obj, base + 0x658, 2);
    fn_80056738(obj, base + 0x660, base + 0x668, base + 0x670, value);
}
