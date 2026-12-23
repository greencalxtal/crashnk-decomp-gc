// REL unit .text 0x220B3C..0x220BAC: fn_1_220B3C, the static initializer of the
// float limits block (retail lbl_1_bss_5E5A0) and the global object it registers
// with its destructor fn_1_220BAC.
#include "rel/vv_ref.h"

struct Bss5E5A0 {
    u8 pad0[0x478];
    float epsilon;   // 0x478
    float maxValue;  // 0x47C
    float minValue;  // 0x480
    u8 pad484[0x5A0 - 0x484];
    u32 dsoHandle;   // 0x5A0
    u8 pad5A4[0x5AC - 0x5A4];
    u32 object;      // 0x5AC
};

extern "C" {
extern float __float_epsilon;
extern float __float_max;
extern float __float_min;
void __register_global_object(void* obj, void* dtor, void* handle);
void fn_1_220BAC(void* self);
extern Bss5E5A0 lbl_1_bss_5E5A0;
}

extern "C" void fn_1_220B3C() {
    lbl_1_bss_5E5A0.epsilon = __float_epsilon;
    lbl_1_bss_5E5A0.maxValue = __float_max;
    lbl_1_bss_5E5A0.minValue = __float_min;
    lbl_1_bss_5E5A0.object = 0;
    __register_global_object(&lbl_1_bss_5E5A0.object, (void*)fn_1_220BAC, &lbl_1_bss_5E5A0.dsoHandle);
}
