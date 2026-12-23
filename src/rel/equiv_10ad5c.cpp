// REL unit .text 0x10AD5C..0x10AE50 (HUD: speedometer, minimap, loading):
// fn_1_10AD5C creates the HUD text drawable through fn_1_10A750, swaps it
// into the +0x18 handle slot and resets the widget fields.
// Every field offset, call argument and data symbol was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_10ad5c.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
#define REL(o) do { if (o) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

extern "C" u8 lbl_1_data_163B0[];
extern "C" f32 lbl_1_rodata_15F28;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_1_10A750(void* out, void* a, void* b, s32 c, u32 d, u32 e, s32 f);
extern "C" void fn_1_1E4284(void* a, s32 b, s32 c, f32 d);

extern "C" void fn_1_10AD5C(void* arg0, s32 arg1) {
    void* h = 0;

    fn_1_10A750(&h, arg0, lbl_1_data_163B0, S(arg0, 0x1C), 0xFF0000FF, 0xFF00FFFF, arg1);
    if (h != 0)
        HREF(h) += 1;
    REL(P(arg0, 0x18));
    P(arg0, 0x18) = h;
    REL(h);
    fn_1_1E4284(P(arg0, 0x18), S(arg0, 0x1C), 0, lbl_1_rodata_15F28);
    S(arg0, 4) = 0;
    S(arg0, 8) = 0;
}
