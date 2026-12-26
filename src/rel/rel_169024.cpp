// REL unit .text 0x169024..0x169060 (auto/tu_169024).
// Reads the rate at +0x34 through fn_1_168EB4 and returns it unless the byte
// at +0x3C is set. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_169024.s; names are local placeholders,
// only the offsets and the call target are verified from retail.
typedef unsigned int u32;

extern "C" {

u32 fn_1_168EB4(void* self, void* b);

u32 fn_1_169024(void* self, void* b) {
    u32 value = fn_1_168EB4(self, b);
    if (*(unsigned char*)((char*)self + 0x3C) != 0) {
        value = 0;
    }
    return value;
}

}
