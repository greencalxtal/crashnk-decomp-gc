// REL unit .text 0xC009C..0xC0604 (weapons: item effect state update, hot
// census function; whole auto unit tu_c009c).
//
// fn_1_C009C: lazily seeds four globals (fade colour pair, two scale vectors
// and the 0x12C timer). When the descriptor's +0x4 has flag 0x10 it switches
// the two sub-objects on, feeds their transform handles and registers the
// item position with the fn_1_1031B8 family once (+0x14 handle), then fades
// +0x18 up or down by +0x9C. Otherwise it switches them off and releases the
// handle. Finally it lerps the two colour vectors and pushes the result into
// both sub-objects (+0xEC..+0xF4) and fn_1_184708.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_c009c.s. Every call's arguments were
// traced in the asm (the 0x1031B8 calls are written with a variadic
// prototype because retail passes only 7 of its 12 arguments on some paths).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct VecC00 {
    f32 x, y, z;
};

struct HolderC00 {
    void* target;  // 0x00
};

struct SubC00 {
    u8 pad0[0x1C];
    void* f1C;  // 0x1C
    u8 pad20[0xC8 - 0x20];
    s32 fC8;  // 0xC8
    u8 padCC[0xEC - 0xCC];
    f32 fEC, fF0, fF4;  // 0xEC
    u8 bF8;            // 0xF8
};

struct InnerC00 {
    u8 pad0[0xC];
    u8 bC;  // 0x0C
    u8 padD[0x10 - 0xD];
    u32 f10;  // 0x10
    u8 pad14[0x38 - 0x14];
    HolderC00* f38;  // 0x38
    u8 pad3C[4];
    HolderC00* f40;  // 0x40
    u8 pad44[0x58 - 0x44];
    f32 x, y, z;     // 0x58
    u8 pad64[0x8B0 - 0x64];
    s32 f8B0;  // 0x8B0
};

struct DescC00 {
    u8 pad0[4];
    u32 f4;  // 0x04
};

struct SelfC00 {
    u8 pad0[4];
    InnerC00* f4;  // 0x04
    DescC00* f8;   // 0x08
    u8 padC[0x11 - 0xC];
    u8 b11;  // 0x11
    u8 pad12[0x14 - 0x12];
    s32 f14;  // 0x14
    s32 f18;  // 0x18
    u8 b1C;   // 0x1C
    u8 pad1D[0x9C - 0x1D];
    s32 f9C;  // 0x9C
};

struct GlobC00 {
    u8 pad0[0x581];
    u8 b581;  // 0x581
    u8 pad582[0x584 - 0x582];
    f32 f584, f588, f58C;  // 0x584
    u8 b590;              // 0x590
    u8 pad591[0x594 - 0x591];
    f32 f594, f598, f59C;  // 0x594
    u32 f5A0;             // 0x5A0
    u8 b5A4;              // 0x5A4
    u8 pad5A5[0x5A8 - 0x5A5];
    f32 f5A8;  // 0x5A8
    u8 b5AC;   // 0x5AC
};

extern "C" {

extern GlobC00 lbl_1_bss_2EE40;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_11540[];
extern const f32 lbl_1_rodata_152F0;
extern const f32 lbl_1_rodata_152F4;

s32 fn_1_1031B8(void* h, void* d, VecC00* v, s32 a, s32 b, f32 f1, f32 f2,
                ...);
void fn_1_1032D0(void* h, s32 idx, VecC00* v, f32 f1, f32 f2, s32 c);
void fn_1_103308(void* h, s32 id);
void fn_1_1035B0(void* h, VecC00* v, s32 a, s32 b);
void fn_1_184708(void* a, void* b);
s32 fn_1_59A10(u8 v);
void fn_1_6C43C(void* p, s32 v);
void fn_1_6C5CC(void* p, f32 f);
void fn_800AD840(VecC00* out, void* a, void* b, f32 t);

void fn_1_C009C(SelfC00* self) {
    InnerC00* in = self->f4;
    void* h = *(void**)&lbl_1_bss_43CDC;
    u8 flag = 0;
    VecC00 v;

    if (lbl_1_bss_2EE40.b581 == 0) {
        lbl_1_bss_2EE40.f584 = 0.0f;
        lbl_1_bss_2EE40.f588 = 0.0f;
        lbl_1_bss_2EE40.f58C = 1.0f;
        lbl_1_bss_2EE40.b581 = 1;
    }
    if (lbl_1_bss_2EE40.b590 == 0) {
        lbl_1_bss_2EE40.f594 = 0.3f;
        lbl_1_bss_2EE40.f598 = 0.85f;
        lbl_1_bss_2EE40.f59C = 0.95f;
        lbl_1_bss_2EE40.b590 = 1;
    }
    if (lbl_1_bss_2EE40.b5A4 == 0) {
        lbl_1_bss_2EE40.f5A0 = 0x12C;
        lbl_1_bss_2EE40.b5A4 = 1;
    }
    if (lbl_1_bss_2EE40.b5AC == 0) {
        lbl_1_bss_2EE40.b5AC = 1;
        lbl_1_bss_2EE40.f5A8 = 0.175f;
    }
    if ((self->f8->f4 & 0x10) != 0) {
        if (self->b11 == 0) {
            self->b1C = 0;
            self->f18 = lbl_1_bss_2EE40.f5A0;
            self->b11 = 1;
            ((SubC00*)in->f38->target)->bF8 = 1;
            fn_1_6C5CC(in->f38, lbl_1_bss_2EE40.f5A8);
            ((SubC00*)in->f40->target)->bF8 = 1;
            fn_1_6C5CC(in->f40, lbl_1_bss_2EE40.f5A8);
            if (in->f8B0 == -1) {
                fn_1_6C43C(in->f38, 1);
            } else {
                ((SubC00*)in->f38->target)->fC8 = in->f8B0;
                ((SubC00*)in->f40->target)->fC8 = in->f8B0;
            }
            if (self->f14 == -1) {
                v.x = in->x;
                v.y = in->y;
                v.z = in->z;
                self->f14 = fn_1_1031B8(h, lbl_1_data_11540 + 0x20, &v, 0, 0,
                                        lbl_1_rodata_152F4,
                                        lbl_1_rodata_152F0, v.y, v.x, v.z,
                                        v.y, v.x);
                fn_1_1031B8(h, lbl_1_data_11540 + 0x34, &v, 0, 0,
                             lbl_1_rodata_152F4, lbl_1_rodata_152F0);
                fn_1_1035B0(h, &v, fn_1_59A10(in->bC), 3);
            }
        } else if (self->f14 != -1) {
            v.x = in->x;
            v.y = in->y;
            v.z = in->z;
            fn_1_1032D0(h, self->f14, &v, lbl_1_rodata_152F4,
                        lbl_1_rodata_152F0, 0);
        }
        if (self->b1C != 0) {
            self->f18 += self->f9C;
            if (self->f18 >= (s32)lbl_1_bss_2EE40.f5A0) {
                self->f18 = lbl_1_bss_2EE40.f5A0;
                self->b1C = self->b1C == 0;
            }
        } else {
            self->f18 -= self->f9C;
            if (self->f18 <= 0) {
                self->f18 = 0;
                self->b1C = self->b1C == 0;
            }
        }
        flag = 1;
    } else if (self->b11 != 0) {
        self->b11 = 0;
        ((SubC00*)in->f38->target)->bF8 = 0;
        fn_1_6C5CC(in->f38, 1.0f);
        ((SubC00*)in->f40->target)->bF8 = 0;
        fn_1_6C5CC(in->f40, 1.0f);
        if (in->f8B0 == -1) {
            fn_1_6C43C(in->f38, 0);
        } else {
            ((SubC00*)in->f38->target)->fC8 = -1;
            ((SubC00*)in->f40->target)->fC8 = -1;
        }
        if (self->f14 != -1) {
            v.x = in->x;
            v.y = in->y;
            v.z = in->z;
            fn_1_103308(h, self->f14);
            fn_1_1031B8(h, lbl_1_data_11540 + 0x4C, &v, 0, 0,
                         lbl_1_rodata_152F4, lbl_1_rodata_152F0);
            self->f14 = -1;
        }
    }
    if (flag != 0) {
        VecC00 m;
        SubC00* s;
        fn_800AD840(&m, &lbl_1_bss_2EE40.f584, &lbl_1_bss_2EE40.f594,
                    (f32)self->f18 / (f32)lbl_1_bss_2EE40.f5A0);
        s = (SubC00*)in->f38->target;
        s->fEC = m.x;
        s->fF0 = m.y;
        s->fF4 = m.z;
        fn_1_184708(s->f1C, s);
        s = (SubC00*)in->f40->target;
        s->fEC = m.x;
        s->fF0 = m.y;
        s->fF4 = m.z;
        fn_1_184708(s->f1C, s);
    }
}

}  // extern "C"
