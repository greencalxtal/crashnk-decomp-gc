// main_rel unit .text 0x7AE54-0x7AEB0
#include "dolphin/types.h"

extern "C" void fn_1_AE7C0(void* p);
extern "C" char lbl_1_data_E95C[];

// Sub-object constructor: factory word, sub-object init at +4, two vtables
// (E95C at +0xc and +4 is E95C+8), cleared flags. Returns self.
extern "C" void* fn_1_7AE54(void* self, void* arg) {
    char* s = (char*)self;
    *(void**)s = arg;
    fn_1_AE7C0(s + 4);
    *(char**)(s + 0xc) = lbl_1_data_E95C;
    *(char**)(s + 4) = lbl_1_data_E95C + 8;
    *(u8*)(s + 0x10) = 0;
    *(s32*)(s + 0x24) = 0;
    *(s32*)(s + 0x28) = 0;
    return self;
}
