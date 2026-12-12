// REL unit .text 0x2469E8..0x246A64 (Havok physics): constructor of a small
// Havok registry object: two base vtables (lbl_1_data_3CF0 then
// lbl_1_data_34D10), +8/+0xC/+0x10 cleared, one singleton from fn_1_25014C
// appended through fn_1_23A1C8(&vec at +8, end, 1, &value); returns self.
// Read from build/GCNE7D/main_rel/asm/auto/tu_2469e8.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8 lbl_1_data_3CF0[];
extern "C" u8 lbl_1_data_34D10[];
extern "C" void* fn_1_25014C(void);
extern "C" void fn_1_23A1C8(void* vec, void* pos, u32 n, void* item);

extern "C" void* fn_1_2469E8(void* self) {
    W(self, 0) = (u32)lbl_1_data_3CF0;
    W(self, 0) = (u32)lbl_1_data_34D10;
    W(self, 8) = 0;
    W(self, 0xC) = 0;
    W(self, 0x10) = 0;
    void* v = fn_1_25014C();
    fn_1_23A1C8((u8*)self + 8, (u8*)W(self, 0x10) + 4 * W(self, 0xC), 1, &v);
    return self;
}
