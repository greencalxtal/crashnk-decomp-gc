// REL unit .text 0xC6CA0..0xC706C (weapons: item colour write and state).
//
// fn_1_C6CA0 runs the fn_1_C2BC0 base write, converts the item's +0x74
// intensity into a 0..255 byte over the +0xC limit (0 when the +0x100 flag is
// clear or the result is not positive), writes that byte to the stream
// bit-by-bit (source byte MSB first, destination bits LSB first) and then one
// bit from +0x70. fn_1_C6F1C returns -1.0f while the manager state is 0xB or
// fn_1_D9010 reports busy, else clears +0x100 and returns 1.0f. fn_1_C6F9C
// handles the state-6 event and the release path (fn_1_577C0 when the target
// counters are exhausted).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c6ca0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Obj {
    u8 pad0[0x60];
    s32 unk60;     // 0x60
    u8 pad64[0x70 - 0x64];
    u8 b70;        // 0x70
    u8 pad71[0x74 - 0x71];
    f32 f74;       // 0x74
    f32 f78;       // 0x78
    u8 pad7C[0x100 - 0x7C];
    u8 b100;       // 0x100
};

struct StreamW {
    u8 pad0[4];
    u8* data;      // 0x04
    u32 cap;       // 0x08
    u8 padC[4];
    u32 bit;       // 0x10
};

struct Limiter {
    u8 pad0[0xC];
    f32 fC;        // 0x0C
};

struct Mgr {
    u8 pad0[0x54];
    s32 u54;       // 0x54
    s32 u58;       // 0x58
};

struct Arg1 {
    u8 pad0[0x90];
    s32 u90;       // 0x90
    s32 u94;       // 0x94
    u8 pad98[0xA0 - 0x98];
    s32 uA0;       // 0xA0
};

extern "C" {
extern Limiter* lbl_1_bss_3ECF0;
extern Mgr* lbl_1_bss_27C0;
extern void* lbl_1_bss_1E6F0;
extern void* lbl_1_bss_36DB4;

void fn_1_C2BC0(void* self, void* stream);
s32 fn_1_7D48C(void* p);
void fn_1_7D838(void* p, s32 a);
u32 fn_1_D9010(void* p);
void fn_1_577C0(void* p);

static void write_bits(StreamW* s, u32 v, s32 n) {
    if (s->bit + (u32)n <= s->cap) {
        for (s32 i = 0; i < n; i++) {
            u32 p = s->bit + i;
            u8 mask = 1 << (p & 7);
            if ((v >> (n - 1 - i)) & 1)
                s->data[p >> 3] |= mask;
            else
                s->data[p >> 3] &= ~mask;
        }
        s->bit += n;
    }
}

void fn_1_C6CA0(Obj* self, StreamW* s) {
    fn_1_C2BC0(self, s);
    f32 max = lbl_1_bss_3ECF0->fC;
    f32 v = self->b100 != 0 ? self->f74 : 0.0f;
    f32 c = v < max ? v : max;
    if (c > 0.0f) {
        if (!(v < max))
            v = max;
    } else {
        v = 0.0f;
    }
    u32 val = (u32)((v - 0.0f) * (255.0f / (max - 0.0f)));
    write_bits(s, val, 8);
    u32 pos = s->bit;
    if (pos + 1 <= s->cap) {
        s->bit = pos + 1;
        if (self->b70 != 0)
            s->data[pos >> 3] |= 1 << (pos & 7);
        else
            s->data[pos >> 3] &= ~(1 << (pos & 7));
    }
}

f32 fn_1_C6F1C(Obj* self) {
    if (lbl_1_bss_27C0->u58 == 0xB)
        return -1.0f;
    if (fn_1_D9010(lbl_1_bss_36DB4) != 0)
        return -1.0f;
    self->b100 = 0;
    return 1.0f;
}

void fn_1_C6F9C(Obj* self, Arg1* arg1) {
    if (lbl_1_bss_27C0->u54 == 6) {
        if (fn_1_7D48C(lbl_1_bss_1E6F0) == 0xA) {
            fn_1_7D838(lbl_1_bss_1E6F0, 6);
            self->unk60 = 1;
        }
    } else if (self->b100 != 0 && !(self->f78 < 1.0f) &&
               arg1->uA0 <= 0 && arg1->u90 <= 0) {
        if (arg1->u94 > 0)
            return;
        fn_1_577C0(arg1);
        self->unk60 = 1;
    }
}
}
