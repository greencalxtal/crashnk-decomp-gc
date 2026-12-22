// REL unit .text 0xC8C78..0xC8D70 (weapons: update).
//
// When the id at +0x40 of the object at +8 changes, stores it at +0x50: id 0
// refreshes the inner object with lbl_1_rodata_15498 and configures it with
// 3, another id looks the resource up with fn_1_E82DC and copies its floats;
// then runs the base update fn_1_C325C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c8c78.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Inner {
    unsigned char pad0[0x1C];
    void* unk1C;      // 0x1C
    unsigned char pad20[0xEC - 0x20];
    float fEC;        // 0xEC
    float fF0;        // 0xF0
    float fF4;        // 0xF4
    u8 unkF8;         // 0xF8
};

struct Sub {
    unsigned char pad0[0x40];
    long unk40;       // 0x40
};

struct Obj {
    unsigned char pad0[8];
    Sub* unk8;        // 0x08
    unsigned char padC[0x14 - 0xC];
    void* unk14;      // 0x14
    unsigned char pad18[0x50 - 0x18];
    long unk50;       // 0x50
};

struct Res {
    float f0;         // 0x00
    float f4;         // 0x04
    float f8;         // 0x08
};

extern "C" {
extern char lbl_1_bss_3AEC0;
extern float lbl_1_rodata_15498;
Res* fn_1_E82DC(void* pool, u32 id, int a);
void fn_1_184708(void* self, void* arg);
void fn_1_6C160(void* p, int a, int b);
void fn_1_C325C(void* self);

static inline void setColor(Inner* in, float r, float g, float b) {
    in->fEC = r;
    in->fF0 = g;
    in->fF4 = b;
}

void fn_1_C8C78(Obj* self) {
    long id = self->unk8->unk40;

    if (self->unk50 != id) {
        Inner* in;
        self->unk50 = id;
        if (self->unk50 == 0) {
            float f = lbl_1_rodata_15498;
            in = *(Inner**)self->unk14;
            in->unkF8 = 1;
            in = *(Inner**)self->unk14;
            setColor(in, f, f, f);
            fn_1_184708((void*)in->unk1C, in);
            fn_1_6C160(self->unk14, 3, 0);
        } else {
            Res* r = fn_1_E82DC(*(void**)&lbl_1_bss_3AEC0, self->unk50, -1);
            in = *(Inner**)self->unk14;
            in->unkF8 = 1;
            in = *(Inner**)self->unk14;
            setColor(in, r->f0, r->f4, r->f8);
            fn_1_184708((void*)in->unk1C, in);
            fn_1_6C160(self->unk14, 0, 0);
        }
    }
    fn_1_C325C(self);
}
}
