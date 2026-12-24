// REL unit .text 0x392F0..0x39360 (Front end: menu logic, saves, network setup).
// fn_1_392F0 is the twin of fn_1_39238 for the list at self+0xF0: it stores a
// and b at +0x30/+0x34 of the next 0x18-byte record and copies the 0x10-byte
// string c to +0x38.
//
// EQUIVALENT, not matching (equivalents log): same offsets and call
// arguments as build/GCNE7D/main_rel/asm/auto/tu_0392f0.s.

typedef unsigned char u8;
typedef signed int s32;

#define S(p, o) (*(s32*)((u8*)(p) + (o)))

extern "C" void fn_1_13A368(u8* dst, const u8* src, s32 size);

// r4 is not read by the retail code (c arrives in r7 and is moved to r4).
extern "C" void fn_1_392F0(u8* self, void* unused, s32 a, s32 b, const u8* c) {
    u8* rec = self + S(self, 0xF0) * 0x18;
    S(rec, 0x30) = a;
    S(rec, 0x34) = b;
    fn_1_13A368(rec + 0x38, c, 0x10);
    S(self, 0xF0) = S(self, 0xF0) + 1;
}
