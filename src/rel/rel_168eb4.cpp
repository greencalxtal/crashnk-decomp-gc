// REL unit .text 0x168EB4..0x168F2C (auto/tu_168eb4).
// A rate getter: query fn_1_168DAC, clamp to the cap at 0x34, scale by 0x38
// and divide by 100; and its setter, which stores 1000/value at 0x34 (0 for a
// zero divisor). Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_168eb4.s;
// names are local placeholders, only the offsets are verified from retail.
typedef unsigned int u32;

extern "C" {

u32 fn_1_168DAC(void* self, void* b);

u32 fn_1_168EB4(void* self, void* b) {
    u32 value = fn_1_168DAC(self, b);
    u32 cap = *(u32*)((char*)self + 0x34);
    if (cap != 0 && value > cap) {
        value = cap;
    }
    return value * *(u32*)((char*)self + 0x38) / 100;
}

void fn_1_168F08(void* self, u32 value) {
    if (value == 0) {
        *(u32*)((char*)self + 0x34) = 0;
    } else {
        *(u32*)((char*)self + 0x34) = 1000 / value;
    }
}

}
