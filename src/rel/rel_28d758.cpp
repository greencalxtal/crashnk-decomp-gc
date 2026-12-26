// REL unit .text 0x28D758..0x28DC6C region:
// fn_1_28D758(arg0,arg1): AABB overlap of arg0
// bounds (+0x20..+0x38) against arg1+0xF0 and
// (arg1+0x90)+0x50..0x68; on overlap, transform
// arg0+0x150 through fn_1_2F1884, build the query
// through fn_1_28C830, test with fn_1_280CE4 on a
// segment struct (vt 33E14, floats from
// lbl_1_rodata_1AEE8, -1 at +0x24 from
// lbl_1_rodata_1AEEC), and on hit emit a record
// through slot 0xC on arg1. Vt restamps follow the
// retail sequence on both paths.
// fn_1_28DA10 builds the arg0 vec4 pair from arg1.
// fn_1_28DA5C builds the box at arg0 from the BSS
// bounds and mesh bounds through fn_1_262018
// (ambient = lbl_1_bss_68C50[2], left in f1 across
// fn_1_28EE64), then expands by half the scaled
// size through fn_1_2F1884/fn_1_2F1E90; the w
// components come from an uninitialized local
// (the saved f26 register in retail).

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_33DF8[];
extern char lbl_1_data_33E14[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_1AEE8;
extern float lbl_1_rodata_1AEEC;
extern float lbl_1_rodata_1AEF0;
extern float lbl_1_rodata_1AEF4;
extern float lbl_1_bss_68C50[];

typedef void (*SlotCFn)(void* self, void* rec, f32 a, f32 b,
                        f32 c, f32 d, f32 e, f32 f);

extern "C" {
s32 fn_1_28D758(void* arg0, void* arg1);
void fn_1_28DA10(void* arg0, void* arg1, f32 unused_f1, f32 farg0);
void fn_1_28DA5C(void* arg0, f32 farg0);
void fn_1_28EE64(void* obj);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1D44(f32* out, void* a, void* b);
void fn_1_28C830(void* out, void* sub, f32* table, f32 a,
                 f32 b, f32 c, f32 d, f32 e, f32 f, f32 g,
                 f32 h, f32 i, f32 j, f32 k);
s32 fn_1_280CE4(void* arg0, void* arg1, void* arg2);
void fn_1_262018(void* box, void* transform, f32 ambient);
void fn_1_2F1E90(void* transform, f32* point);
}

extern "C" s32 fn_1_28D758(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* sub = arg1 + 0x90;
    u8 overlap = 0;
    if (!( *(f32*)(arg0 + 0x20) > *(f32*)(arg1 + 0xF0)) &&
        !( *(f32*)(arg0 + 0x30) < *(f32*)(sub + 0x50)) &&
        !( *(f32*)(arg0 + 0x24) > *(f32*)(sub + 0x64)) &&
        !( *(f32*)(arg0 + 0x34) < *(f32*)(sub + 0x54)) &&
        !( *(f32*)(arg0 + 0x28) > *(f32*)(sub + 0x68)) &&
        !( *(f32*)(arg0 + 0x38) < *(f32*)(sub + 0x58))) {
        overlap = 1;
    }
    if (overlap == 0) {
        return 0;
    }
    {
        f32 local50[12];
        f32 localC0[12];
        f32 local100[32];
        struct Seg {
            void* vt;      // 0x00
            void* pad4;    // 0x04
            f32 f8;        // 0x08
            f32 padC;      // 0x0C (uninitialized in retail)
            f32 f10;       // 0x10
            f32 f14;       // 0x14
            f32 f18;       // 0x18
            void* pad1C;   // 0x1C
            s32 i20;       // 0x20
            f32 f24;       // 0x24
            s32 i28;       // 0x28
        };
        Seg seg;
        char* xform = arg0 + 0x150;
        fn_1_28EE64(arg0_);
        fn_1_2F1884(local50, xform);
        localC0[0] = local50[0];
        localC0[1] = local50[1];
        localC0[2] = local50[2];
        localC0[3] = local50[3];
        localC0[4] = local50[4];
        localC0[5] = local50[5];
        localC0[6] = local50[6];
        localC0[7] = local50[7];
        localC0[8] = local50[8];
        localC0[9] = local50[9];
        localC0[10] = local50[10];
        localC0[11] = local50[11];
        fn_1_28C830(local100, sub, localC0, local50[10],
                    local50[9], local50[8], local50[7],
                    local50[6], local50[5], local50[4],
                    local50[3], local50[2], local50[1],
                    local50[0]);
        seg.vt = lbl_1_data_3CF0;
        seg.vt = lbl_1_data_33E14;
        seg.f8 = lbl_1_rodata_1AEE8;
        seg.f10 = lbl_1_rodata_1AEE8;
        seg.f14 = lbl_1_rodata_1AEE8;
        seg.f18 = lbl_1_rodata_1AEE8;
        seg.i20 = 0;
        seg.f24 = lbl_1_rodata_1AEEC;
        seg.i28 = -1;
        if (fn_1_280CE4(*(void**)(arg0 + 0x1E0), local100,
                        &seg) != 0) {
            f32 local10[4];
            struct Rec {
                void* vt;    // 0x00
                void* pad4;  // 0x04
                f32 f8;      // 0x08
                void* padC;  // 0x0C
                f32 f10;     // 0x10
                f32 f14;     // 0x14
                f32 f18;     // 0x18
                f32 f1C;     // 0x1C
                void* p20;   // 0x20
                f32 f24;     // 0x24
                s32 i28;     // 0x28
            };
            Rec rec;
            if (seg.f24 == lbl_1_rodata_1AEEC) {
                seg.f24 = *(f32*)(*(char**)(arg0 + 0x18) + 0x1B8);
            }
            fn_1_2F1D44(local10, xform, &seg.f10);
            rec.vt = lbl_1_data_3CF0;
            rec.vt = lbl_1_data_33E14;
            rec.f8 = seg.f8;
            rec.f10 = local10[0];
            rec.f14 = local10[1];
            rec.f18 = local10[2];
            rec.f1C = local10[3];
            rec.p20 = arg0_;
            rec.f24 = seg.f24;
            rec.i28 = -1;
            ((SlotCFn*)(*(char**)arg1_))[3](
                arg1_, &rec, seg.f24, local10[3], local10[2],
                local10[1], local10[0], seg.f8);
            rec.vt = lbl_1_data_33E14;
            seg.vt = lbl_1_data_33E14;
            *(void**)local100 = lbl_1_data_33DF8;
            rec.vt = lbl_1_data_3CF0;
            seg.vt = lbl_1_data_3CF0;
            *(void**)local100 = lbl_1_data_3CF0;
            return 1;
        }
        seg.vt = lbl_1_data_33E14;
        *(void**)local100 = lbl_1_data_33DF8;
        seg.vt = lbl_1_data_3CF0;
        *(void**)local100 = lbl_1_data_3CF0;
        return 0;
    }
}

extern "C" void fn_1_28DA10(void* arg0_, void* arg1_, f32 unused_f1, f32 farg0) {
    (void)unused_f1;
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* mesh = *(char**)(arg1 + 0x1E0);
    f32 x = *(f32*)(arg1 + 0x84);
    f32 y = *(f32*)(arg1 + 0x88);
    f32 z = *(f32*)(arg1 + 0x8C);
    *(f32*)arg0 = x;
    *(f32*)(arg0 + 4) = y;
    *(f32*)(arg0 + 8) = z;
    *(f32*)(arg0 + 0xC) = farg0;
    *(f32*)(arg0 + 0x10) = x + *(f32*)(mesh + 0x20);
    *(f32*)(arg0 + 0x14) = y + *(f32*)(mesh + 0x24);
    *(f32*)(arg0 + 0x18) = z + *(f32*)(mesh + 0x28);
    *(f32*)(arg0 + 0x1C) = farg0;
}

extern "C" void fn_1_28DA5C(void* arg0_, f32 farg0) {
    char* arg0 = (char*)arg0_;
    char* mesh = *(char**)(arg0 + 0x1E0);
    f32 local70[8];
    f32 local60[4];
    f32 local50[3];
    f32 local30[3];
    f32 local20[3];
    f32 center[3];
    f32 local90[12];
    f32 uninit;
    f32 scale;
    f32 half;
    f32 lo0, lo1, lo2, hi0, hi1, hi2;
    f32 sum0, sum1, sum2;
    local70[0] = lbl_1_bss_68C50[0];
    local70[1] = lbl_1_bss_68C50[1];
    local70[2] = lbl_1_bss_68C50[2];
    local70[3] = lbl_1_bss_68C50[3];
    local70[4] = *(f32*)(mesh + 0x20);
    local70[5] = *(f32*)(mesh + 0x24);
    local70[6] = *(f32*)(mesh + 0x28);
    local70[7] = *(f32*)(mesh + 0x2C);
    fn_1_28EE64(arg0_);
    fn_1_262018(local70, arg0 + 0x150, lbl_1_bss_68C50[2]);
    scale = farg0 * lbl_1_rodata_1AEF0;
    half = lbl_1_rodata_1AEF4 * scale;
    hi0 = local70[4] + half;
    lo0 = local70[0] - half;
    hi1 = local70[5] + half;
    lo1 = local70[1] - half;
    hi2 = local70[6] + half;
    lo2 = local70[2] - half;
    sum0 = hi0 + lo0;
    sum1 = hi1 + lo1;
    sum2 = hi2 + lo2;
    local60[0] = lbl_1_rodata_1AEF0;
    local60[1] = lbl_1_rodata_1AEF0;
    local60[2] = lbl_1_rodata_1AEF0;
    local60[3] = uninit;
    local50[0] = scale;
    local50[1] = scale;
    local50[2] = scale;
    local20[0] = lbl_1_rodata_1AEF0;
    local20[1] = lbl_1_rodata_1AEF0;
    local20[2] = lbl_1_rodata_1AEF0;
    local30[0] = scale;
    local30[1] = scale;
    local30[2] = scale;
    center[0] = lbl_1_rodata_1AEF4 * sum0;
    center[1] = lbl_1_rodata_1AEF4 * sum1;
    center[2] = lbl_1_rodata_1AEF4 * sum2;
    fn_1_2F1884(local90, *(void**)(arg0 + 0xE0));
    fn_1_2F1E90(local90, local60);
    *(f32*)(arg0 + 0x20) = lo0;
    *(f32*)(arg0 + 0x24) = lo1;
    *(f32*)(arg0 + 0x28) = lo2;
    *(f32*)(arg0 + 0x2C) = uninit;
    *(f32*)(arg0 + 0x30) = hi0;
    *(f32*)(arg0 + 0x34) = hi1;
    *(f32*)(arg0 + 0x38) = hi2;
    *(f32*)(arg0 + 0x3C) = uninit;
    *(f32*)(arg0 + 0x40) = center[0];
    *(f32*)(arg0 + 0x44) = center[1];
    *(f32*)(arg0 + 0x48) = center[2];
    *(f32*)(arg0 + 0x4C) = local60[3];
}
