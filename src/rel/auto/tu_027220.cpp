// REL unit .text 0x27220..0x27264 (Input and controls): fn_1_27220 stores
// v into the sub-record found by fn_1_2756C(obj, idx, k) at +0x14, then
// calls fn_1_272A8(obj).
//
// EQUIVALENT, not matching (see the equivalents log): same calls and offsets
// as build/GCNE7D/main_rel/asm/auto/tu_027220.s. Register allocation differs.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
void* fn_1_2756C(void* obj, s32 idx, s32 k);
void fn_1_272A8(void* obj);

void fn_1_27220(void* obj, s32 idx, s32 k, s32 v) {
    *(s32*)((u8*)fn_1_2756C(obj, idx, k) + 0x14) = v;
    fn_1_272A8(obj);
}
}
