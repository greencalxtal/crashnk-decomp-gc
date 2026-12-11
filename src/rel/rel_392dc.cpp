// REL unit .text 0x392DC..0x392F0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): element accessor, base +
// 0xF4 + index * 0x18 (mulli by 0x18, add the 0xF4 header, add the base).

typedef unsigned int u32;

extern "C" void* fn_1_392DC(void* base, u32 index) {
    return (char*)base + 0xF4 + index * 0x18;
}
