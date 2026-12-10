// REL unit .text 0xC7C20..0xC7CA4 (weapons: armed check).
//
// When the float at +0x78 is at least lbl_1_rodata_15474 and the three counters
// at 0xA0/0x90/0x94 of the second object are all non-positive, marks the
// second object and resets this one.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c7c20.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef long s32;

struct Obj {
    unsigned char pad0[0x60];
    u8 unk60;         // 0x60
    unsigned char pad61[0x78 - 0x61];
    float f78;        // 0x78
};

struct Other {
    unsigned char pad0[0x90];
    s32 unk90;        // 0x90
    s32 unk94;        // 0x94
    unsigned char pad98[0xA0 - 0x98];
    s32 unkA0;        // 0xA0
};

extern "C" {
extern float lbl_1_rodata_15474;
void fn_1_5739C(void* o, int flag);
void fn_1_27E48(void* p, int a);

void fn_1_C7C20(Obj* self, Other* o) {
    if (self->f78 < lbl_1_rodata_15474)
        return;
    if (o->unkA0 > 0)
        return;
    if (o->unk90 > 0)
        return;
    if (o->unk94 > 0)
        return;
    fn_1_5739C(o, 1);
    fn_1_27E48((char*)self + 0x10, 0);
    self->unk60 = 1;
}
}
