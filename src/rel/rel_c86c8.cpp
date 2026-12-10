// REL unit .text 0xC86C8..0xC8740 (weapons: propagate an id to a listener).
//
// When self+0x70 differs from the cached value at other+0xDC, updates the
// cache, resolves the id through fn_1_2EB74 (two output words) and forwards
// the pair plus the id to fn_1_27264.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c86c8.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    unsigned char pad0[0x70];
    u32 unk70;        // 0x70
};

struct Other {
    unsigned char pad0[0xDC];
    u32 unkDC;        // 0xDC
};

extern "C" {
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_8904;
u8 fn_1_2EB74(void* a, void* b, u32* c, u32* d);
void fn_1_27264(void* a, u32 b, u32 c, u32 d);

void fn_1_C86C8(Obj* self, Other* other) {
    u32 id = self->unk70;
    if (id != other->unkDC) {
        u32 a;
        u32 b;
        other->unkDC = id;
        if (fn_1_2EB74(lbl_1_bss_967C, other, &a, &b)) {
            fn_1_27264(lbl_1_bss_8904, b, a, self->unk70);
        }
    }
}
}
