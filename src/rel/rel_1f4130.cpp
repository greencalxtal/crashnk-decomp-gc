// REL unit .text 0x1F4130..0x1F4BA4: pooled allocation setup
// (fn_1_1F4130/fn_1_1F41CC through fn_8005A648/fn_800CE068), the
// queue rebuild/pop helpers (fn_1_1F42D0/fn_1_1F4330/fn_1_1F439C/
// fn_1_1F444C), the matrix update fn_1_1F455C, the timer tick
// fn_1_1F4828 and the reflection pass fn_1_1F49C4. Verified against
// the retail disassembly. Type and member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Arg41CC {
    s32 f0;           // +0x00
    s32 f4;           // +0x04
    s32 f8;           // +0x08
    s32 fC;           // +0x0C (stored as float)
    s32 f10;          // +0x10 (stored as float)
    s32 f14;          // +0x14 (stored as float)
    u8 byte18;        // +0x18
};

struct Self4130 {
    void* f0;         // +0x00 (vtable holder object for slots 0x5C/0x60)
    u8 pad04[0xC - 0x04];
    u32 fC;           // +0x0C
    u32 f10;          // +0x10
    u8 pad14[0x20 - 0x14];
    s32 f20;          // +0x20
    u32 f24;          // +0x24
    u8 pad28[0x50 - 0x28];
    s32 f50;          // +0x50 (queue count)
    u32* f54;         // +0x54 (queue array)
    f32* f58;         // +0x58 (times array)
    f32 f5C;          // +0x5C
    f32 f60;          // +0x60
    f32 f64;          // +0x64
    f32 f68;          // +0x68
    f32 f6C;          // +0x6C
    u8 pad70[0xF0 - 0x70];
    u8 byteF0;        // +0xF0
};

struct Vt5C {
    u8 pad000[0x5C];
    void* (*slot5C)(void* self, s32 a);       // +0x5C
    void (*slot60)(void* self, void* a);      // +0x60
};

extern "C" {
u32 fn_8005A648(void* self, s32 n);
void fn_8005A814(void* self);
u32 fn_800CE068(void* self, s32 a, s32 b, s32 c, f32 d, f32 e);
void fn_800CE580(void* self, s32 a, s32 b, void* c, f32 d);
void fn_800CF36C(void* a);
extern float lbl_1_rodata_17488;
extern float lbl_1_rodata_1748C;
}

extern "C" void fn_1_1F439C(Self4130* arg0, u32 arg1);
extern "C" void fn_1_1F455C(Self4130* arg0, f32* arg1, f32* arg2);
extern "C" void fn_1_1F49C4(Self4130* arg0);

extern "C" void fn_1_1F4130(Self4130* arg0, s32 arg1, s32 arg2, s32 arg3, f32 farg0, f32 farg1) {
    arg0->f20 = 0x7C;
    if (arg0->f24 != 0)
        fn_8005A814(arg0);
    arg0->f24 = fn_8005A648(arg0, arg0->f20 * arg2);
    fn_800CE068(arg0, arg1, arg2, arg3, farg0, farg1);
}

extern "C" s32 fn_1_1F42D0(Self4130* arg0);

extern "C" s32 fn_1_1F41CC(Self4130* arg0, Arg41CC* arg1) {
    if (arg0->fC == 0) {
        arg0->f20 = 0x7C;
        if (arg0->f24 != 0)
            fn_8005A814(arg0);
        arg0->f24 = fn_8005A648(arg0, arg0->f20 * arg1->f4);
        u32 result = fn_800CE068(arg0, arg1->f0, arg1->f4, arg1->f8, lbl_1_rodata_17488, lbl_1_rodata_1748C);
        arg0->f10 = arg0->fC;
        arg0->f54 = (u32*)fn_8005A648(arg0, (s32)arg0->fC * 4);
        arg0->f58 = (f32*)fn_8005A648(arg0, (s32)arg0->fC * 4);
        arg0->f5C = (f32)arg1->fC;
        arg0->f64 = (f32)arg1->f10;
        arg0->f68 = (f32)arg1->f14;
        arg0->byteF0 = arg1->byte18;
        fn_1_1F42D0(arg0);
        return (s32)result;
    }
    return 0;
}

extern "C" s32 fn_1_1F42D0(Self4130* arg0) {
    u32 i = 0;
    arg0->f50 = 0;
    while (i < arg0->fC) {
        fn_1_1F439C(arg0, i);
        i++;
    }
    return 1;
}

extern "C" void fn_1_1F4330(Self4130* arg0) {
    arg0->f6C = lbl_1_rodata_17488;
    arg0->f60 = lbl_1_rodata_17488;
    fn_800CF36C(arg0);
    u32 i = 0;
    arg0->f50 = 0;
    while (i < arg0->fC) {
        fn_1_1F439C(arg0, i);
        i++;
    }
}

extern "C" void fn_1_1F439C(Self4130* arg0, u32 arg1) {
    f32* obj = (f32*)((Vt5C*)*(void***)arg0)->slot5C(arg0, (s32)arg1);
    f32 zero = lbl_1_rodata_17488;
    obj[0x54 / 4] = zero;
    obj[0x58 / 4] = zero;
    obj[0x5C / 4] = zero;
    obj[0x60 / 4] = zero;
    obj[0x64 / 4] = zero;
    obj[0x68 / 4] = zero;
    ((Vt5C*)*(void***)arg0)->slot60(arg0, obj);
    arg0->f58[arg1] = lbl_1_rodata_1748C;
    arg0->f54[arg0->f50] = arg1;
    arg0->f50 = arg0->f50 + 1;
}

extern "C" void fn_1_1F444C(Self4130* arg0, f32* arg1, f32 arg2) {
    (void)arg2;
    if (arg0->f50 == 0) {
        if (arg0->byteF0 != 0)
            return;
        arg0->f50 = 0;
        for (u32 i = 0; i < arg0->fC; i++) {
            arg0->f58[i] = lbl_1_rodata_1748C;
            arg0->f54[arg0->f50] = i;
            arg0->f50 = arg0->f50 + 1;
        }
    }
    u32 idx = arg0->f54[arg0->f50 - 1];
    f32* obj = (f32*)((Vt5C*)*(void***)arg0)->slot5C(arg0, (s32)idx);
    arg0->f58[idx] = arg0->f6C;
    fn_1_1F455C(arg0, obj, arg1);
    ((Vt5C*)*(void***)arg0)->slot60(arg0, obj);
    arg0->f50 = arg0->f50 - 1;
}

extern "C" void fn_1_1F455C(Self4130* arg0, f32* arg1, f32* arg2) {
    f32* o = arg1;
    f32* m = arg2;
    f32 t3 = arg0->f6C + m[0];
    o[0x18 / 4] = m[7];
    f32 t4 = 2.0f * t3;
    f32 t5 = t3 * t3;
    o[0x1C / 4] = m[8];
    o[0x20 / 4] = m[9];
    o[0xC / 4] = m[4] - (m[7] * t4);
    o[0x10 / 4] = m[5] - (m[8] * t4);
    o[0x14 / 4] = m[6] - (m[9] * t4);
    f32 t6 = m[4] * t3;
    f32 t10 = m[5] * t3;
    f32 t1 = m[1] - t6;
    f32 t11 = m[6] * t3;
    f32 t12 = m[2] - t10;
    f32 t9 = m[3] - t11;
    o[0] = t1 + (m[7] * t5);
    o[1] = t12 + (m[8] * t5);
    o[2] = t9 + (m[9] * t5);
    o[0x44 / 4] = m[18];
    o[0x48 / 4] = m[19];
    o[0x4C / 4] = m[20];
    o[0x50 / 4] = m[21];
    o[0x34 / 4] = m[14] - (m[18] * t4);
    o[0x38 / 4] = m[15] - (m[19] * t4);
    o[0x3C / 4] = m[16] - (m[20] * t4);
    o[0x40 / 4] = m[17] - (m[21] * t4);
    f32 t7 = m[14] * t3;
    f32 t13 = m[15] * t3;
    f32 t10_2 = m[10] - t7;
    f32 t31 = m[16] * t3;
    f32 t0 = m[11] - t13;
    f32 t30 = m[17] * t3;
    f32 t1_2 = m[12] - t31;
    f32 t2 = m[13] - t30;
    o[0x24 / 4] = t10_2 + (m[18] * t5);
    o[0x28 / 4] = t0 + (m[19] * t5);
    o[0x2C / 4] = t1_2 + (m[20] * t5);
    o[0x30 / 4] = t2 + (m[21] * t5);
    o[0x64 / 4] = m[26];
    o[0x68 / 4] = m[27];
    o[0x54 / 4] = m[24] - (m[26] * t4);
    o[0x58 / 4] = m[25] - (m[27] * t4);
    f32 t4_2 = m[24] * t3;
    f32 t8 = m[25] * t3;
    f32 t3_2 = m[22] - t4_2;
    f32 t6_2 = m[23] - t8;
    o[0x54 / 4] = t3_2 + (m[26] * t5);
    o[0x58 / 4] = t6_2 + (m[27] * t5);
    o[0x6C / 4] = m[28];
    o[0x70 / 4] = m[29];
    o[0x74 / 4] = m[30];
    o[0x78 / 4] = m[31];
}

extern "C" s32 fn_1_1F4828(Self4130* arg0, f32 farg0) {
    arg0->f60 = arg0->f60 + farg0;
    if (arg0->f60 > arg0->f64) {
        arg0->f60 = 0.0f;
        for (u32 i = 0; i < arg0->fC; i++) {
            if ((arg0->f6C - arg0->f58[i]) >= arg0->f5C) {
                f32* obj = (f32*)((Vt5C*)*(void***)arg0)->slot5C(arg0, (s32)i);
                f32 zero = lbl_1_rodata_17488;
                obj[0x54 / 4] = zero;
                obj[0x58 / 4] = zero;
                obj[0x5C / 4] = zero;
                obj[0x60 / 4] = zero;
                obj[0x64 / 4] = zero;
                obj[0x68 / 4] = zero;
                ((Vt5C*)*(void***)arg0)->slot60(arg0, obj);
                arg0->f58[i] = lbl_1_rodata_1748C;
                arg0->f54[arg0->f50] = i;
                arg0->f50 = arg0->f50 + 1;
            }
        }
    }
    if (arg0->f6C > arg0->f68)
        fn_1_1F49C4(arg0);
    arg0->f6C = arg0->f6C + farg0;
    if (arg0->f6C >= lbl_1_rodata_1748C)
        arg0->f6C = lbl_1_rodata_17488;
    if ((u32)arg0->f50 < arg0->fC) {
        void* sp8;
        fn_800CE580(arg0, (s32)arg0->fC, 0, &sp8, arg0->f6C);
    }
    return 1;
}

extern "C" void fn_1_1F49C4(Self4130* arg0) {
    for (u32 i = 0; i < arg0->fC; i++) {
        f32* obj = (f32*)((Vt5C*)*(void***)arg0)->slot5C(arg0, (s32)i);
        f32 buf[32];
        buf[1] = obj[0];
        buf[2] = obj[1];
        buf[3] = obj[2];
        buf[4] = obj[3];
        buf[5] = obj[4];
        buf[6] = obj[5];
        buf[7] = obj[6];
        buf[8] = obj[7];
        buf[9] = obj[8];
        buf[10] = obj[9];
        buf[11] = obj[10];
        buf[12] = obj[11];
        buf[13] = obj[12];
        buf[14] = obj[13];
        buf[15] = obj[14];
        buf[16] = obj[15];
        buf[17] = obj[16];
        buf[18] = obj[17];
        buf[19] = obj[18];
        buf[20] = obj[19];
        buf[21] = obj[20];
        buf[22] = obj[21];
        buf[23] = obj[22];
        buf[24] = obj[23];
        buf[25] = obj[24];
        buf[26] = obj[25];
        buf[27] = obj[26];
        buf[28] = obj[27];
        buf[29] = obj[28];
        buf[30] = obj[29];
        buf[31] = obj[30];
        buf[0] = -2.0f * arg0->f6C;
        fn_1_1F455C(arg0, obj, buf);
        ((Vt5C*)*(void***)arg0)->slot60(arg0, &buf[1]);
        arg0->f58[i] = arg0->f58[i] - arg0->f6C;
    }
    arg0->f6C = 0.0f;
}
