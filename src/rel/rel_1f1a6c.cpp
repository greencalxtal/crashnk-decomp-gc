// REL unit .text 0x1F1A6C..0x1F26C4: the grid builder
// fn_1_1F1A6C (two random rotation angles per point, falloff
// shaping over the f30x{f34} grid through slots
// 0x68/0x98/0xBC), the registration fn_1_1F20A4, the phase
// advance fn_1_1F2308, the rotation push fn_1_1F23D8 and the
// matrix transfer fn_1_1F2458. Verified against the retail
// disassembly. Type and member names are placeholders.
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
typedef signed short s16;
typedef float f32;
typedef double f64;

struct Rt {
    void** vt;
    u32 rc;
};

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
};

struct MidObj {
    u8 pad000[8];
    s16 f8;           // +0x08
    s16 fA;           // +0x0A
};

struct ListHolder {
    u8 pad000[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
    s32 f18;          // +0x18 (head index)
    void* (*cb1C)(void* a); // +0x1C (function pointer field)
    u8 pad20[0x30 - 0x20];
    void* f30;        // +0x30
};

struct ItemsHolder {
    u8 pad000[0x10];
    void** items;     // +0x10
};

struct Holder34 {
    u8 pad000[0x10];
    ItemsHolder* f10; // +0x10
    u8 pad14[0x30 - 0x14];
    void* f30;        // +0x30
    u8 pad34[0x44 - 0x34];
    s32* f44;         // +0x44
};

struct Arg1A6C {
    f32 f0;           // +0x00
    f32 f4;           // +0x04
    f32 f8;           // +0x08
    f32 fC;           // +0x0C
    f32 f10;          // +0x10
    f32 f14;          // +0x14
    f32 f18;          // +0x18
    u32 f1C;          // +0x1C
    f32 f20;          // +0x20
    f32 f24;          // +0x24
    u8 pad28[0x30 - 0x28];
    s32 f30;          // +0x30
    s32 f34;          // +0x34
    f32 f38;          // +0x38
    f32 f3C;          // +0x3C
    f32 f40;          // +0x40
    u8 pad44[0x60 - 0x44];
    f32 f60;          // +0x60 (arg1-side storage, unused here)
    f32 f64;          // +0x64
    f32 f68;          // +0x68
    f32 f6C;          // +0x6C
    f32 f70;          // +0x70
    f32 f74;          // +0x74
    f32 f78;          // +0x78
    f32 f7C;          // +0x7C
};

struct Self1A6C {
    u8 pad000[0x20];
    void* f20;        // +0x20
    u8 pad24[0x2C - 0x24];
    u8 byte2C;        // +0x2C
    u8 pad2D[3];
    s32 f30;          // +0x30
    s32 f34;          // +0x34
    f32 f38;          // +0x38
    f32 f3C;          // +0x3C
    f32 f40;          // +0x40
    Rt* f44;          // +0x44
    void* f48;        // +0x48
    f32 mat4C[16];    // +0x4C
};

struct PhaseObj {
    f32 f0;           // +0x00
    f32 f4;           // +0x04
    f32 f8;           // +0x08
};

struct Vt68 {
    u8 pad000[0x68];
    void (*slot68)(void* self, s32 a, f32* b, f32 c, f32 d); // +0x68
    u8 pad6C[0x98 - 0x6C];
    void (*slot98)(void* self, s32 a, u32 b);               // +0x98
    u8 pad9C[0xBC - 0x9C];
    void (*slotBC)(void* self, s32 a, s32 b, f32* c);       // +0xBC
};

struct Vt54 {
    u8 pad000[0x54];
    void (*slot54)(void* self, u32* a, s32 b, s32 c, s32 d); // +0x54
};

struct Vt90 {
    u8 pad000[0x90];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);       // +0x90
    void (*slot94)(void* self, s32 a, s32 b);              // +0x94
};

struct VtRand2C {
    u8 pad000[0x2C];
    s32 (*slot2C)(void* self);                // +0x2C
};

struct RandGlob {
    void** vt;
};

extern "C" {
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
void* fn_8005A8B4(void* self, void* a, f32 b);
void fn_8005B9F8(void* list, void* item);
void fn_800282F4(void* self, s32 n, s32 sz);
void fn_1_13A57C(f32* outSin, f32* outCos, f32 angle);
void fn_800A66FC(void* m);
void fn_800A67F4(void* dst, void* a, void* b);
void fn_800A7234(void* a, void* b, void* c, f32 d);
Rt* fn_800DE390(void* a);
Rt* fn_8009001C(void* a);
void fn_800F7BCC(void* holder, void* list, s32 idx, s32 d, void* e);
void fn_8012AF7C(void* a, void* b, void* c);
void fn_8012E2EC(void* a, void* b);
void* fn_80093924();
extern RandGlob lbl_1_bss_59A68;
extern float lbl_1_rodata_17468[];
extern float lbl_1_rodata_17458;
extern float lbl_1_rodata_17488;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline void releaseStr(void* p) {
    if (p) {
        Rt* h = (Rt*)((char*)p - 8);
        u32 n = h->rc - 1;
        h->rc = n;
        if (n == 0)
            fn_8006BD54(h->vt, h);
    }
}

static inline f32 rand01() {
    s32 v = ((VtRand2C*)lbl_1_bss_59A68.vt)->slot2C(&lbl_1_bss_59A68);
    return (f32)v / 2147483648.0f;
}

extern "C" s32 fn_1_1F1A6C(Self1A6C* arg0, Arg1A6C* arg1) {
    s32 temp_r8 = arg0->f34;
    u32 var_r30 = (u32)arg0->f30 >> 1;
    f32 temp_f18 = 1.0f / (f32)temp_r8;
    f32 temp_f27 = arg1->f8;
    f32 temp_f26 = 0.5f * arg1->fC;
    f32 temp_f25 = 0.5f * arg1->f10;
    f32 temp_f17 = 1.0f / (f32)var_r30;
    f32 temp_f1 = temp_f26 - temp_f25;
    f32 temp_f24 = 0.5f * arg1->f14;
    f32 var_f16;
    if (temp_f1 < 0.0001f) {
        var_f16 = 1.0f;
    } else {
        var_f16 = 1.0f / temp_f1;
    }
    f32 temp_f1_2 = (0.5f * arg1->f18) - temp_f24;
    f32 var_f15;
    if (temp_f1_2 < 0.0001f) {
        var_f15 = 1.0f;
    } else {
        var_f15 = 1.0f / temp_f1_2;
    }
    f64 sp60 = 5.263544247e-315;
    f64 sp68 = 5.263544247e-315;
    f64 sp70 = 5.263544247e-315;
    f64 sp78 = 5.263544247e-315;
    f64 sp80 = 5.263544247e-315;
    f64 sp88 = 5.263544247e-315;
    f64 sp90 = 5.263544247e-315;
    f64 sp98 = 5.263544247e-315;
    f32 sp4C = arg1->f20 / (f32)temp_r8;
    f32 sp48 = (0.5f * arg1->f24) / (f32)var_r30;
    f32 sp50 = 6.2831855f * (temp_f18 * 0.0f);
    f32 var_f14 = 1.0f;
    for (u32 row = 0; row < 2; row++) {
        f32 var_f29 = 0.5f * arg1->f24;
        f32 temp_f19 = sp48 * var_f14;
        f32 var_f28 = var_f29 + temp_f19;
        for (u32 col = 0; col < var_r30; col++) {
            f32 temp_f0 = temp_f26 * (temp_f17 * (f32)col);
            f32 var_f3 = -((var_f16 * (temp_f0 - temp_f25)) - (f32)sp60);
            if (var_f3 < (f32)sp68) {
            } else {
                var_f3 = 1.0f;
            }
            if (var_f3 > 0.0f) {
            } else {
                var_f3 = 0.0f;
            }
            f32 temp_f31 = temp_f27 * var_f3;
            f32 var_f2 = -((var_f15 * (temp_f0 - temp_f24)) - (f32)sp70);
            if (var_f2 < (f32)sp78) {
            } else {
                var_f2 = 1.0f;
            }
            if (var_f2 > 0.0f) {
            } else {
                var_f2 = 0.0f;
            }
            s32 var_r4 = 0xFF;
            s32 temp_r0 = (s32)(255.0f * var_f2);
            if (temp_r0 < 0xFF)
                var_r4 = temp_r0;
            f32 temp_f4 = temp_f26 * (temp_f17 * (f32)(col + 1));
            f32 var_f3_2 = -((var_f16 * (temp_f4 - temp_f25)) - (f32)sp80);
            if (var_f3_2 < (f32)sp88) {
            } else {
                var_f3_2 = 1.0f;
            }
            if (var_f3_2 > 0.0f) {
            } else {
                var_f3_2 = 0.0f;
            }
            f32 temp_f30 = temp_f27 * var_f3_2;
            f32 var_f2_2 = -((var_f15 * (temp_f4 - temp_f24)) - (f32)sp90);
            if (var_f2_2 < (f32)sp98) {
            } else {
                var_f2_2 = 1.0f;
            }
            if (var_f2_2 > 0.0f) {
            } else {
                var_f2_2 = 0.0f;
            }
            s32 var_r3 = 0xFF;
            s32 temp_r0_2 = (s32)(255.0f * var_f2_2);
            if (temp_r0_2 < 0xFF)
                var_r3 = temp_r0_2;
            f32 sp10 = 0.0f;
            f32 sp58 = temp_f0 * var_f14;
            f32 sp54 = temp_f4 * var_f14;
            s32 vindex = (s32)(col * 2);
            for (u32 k = 0; k <= (u32)temp_r8; k++) {
                f32 var_f1;
                if (k == (u32)temp_r8) {
                    var_f1 = sp50;
                } else {
                    var_f1 = 6.2831855f * (temp_f18 * (f32)k);
                }
                f32 sinv, cosv;
                fn_1_13A57C(&sinv, &cosv, var_f1);
                f32 temp_f2 = cosv * temp_f31;
                f32 vec2[3];
                vec2[0] = temp_f2;
                vec2[1] = sinv * temp_f31;
                vec2[2] = sp58;
                Rt* obj44 = arg0->f44;
                ((Vt68*)*(void***)obj44)->slot68(obj44, vindex, vec2, sinv, temp_f2);
                u32 color1 = (u32)(((var_r4 & ((s32)(-var_r4 & ~var_r4) >> 31)) << 24) | (s32)arg1->f1C);
                ((Vt68*)*(void***)obj44)->slot98(obj44, vindex, color1);
                ((Vt68*)*(void***)obj44)->slotBC(obj44, 0, vindex, &sp10);
                f32 temp_f2_2 = cosv * temp_f30;
                vec2[0] = temp_f2_2;
                vec2[1] = sinv * temp_f30;
                vec2[2] = sp54;
                ((Vt68*)*(void***)obj44)->slot68(obj44, vindex + 1, vec2, sinv, temp_f2_2);
                u32 color2 = (u32)(((var_r3 & ((s32)(-var_r3 & ~var_r3) >> 31)) << 24) | (s32)arg1->f1C);
                ((Vt68*)*(void***)obj44)->slot98(obj44, vindex + 1, color2);
                ((Vt68*)*(void***)obj44)->slotBC(obj44, 0, vindex + 1, &sp10);
                vindex += 2;
                sp10 += sp4C;
            }
            var_f29 = var_f28;
            var_f28 += temp_f19;
        }
        var_f14 = -var_f14;
        var_r30 = (u32)arg0->f30 - var_r30;
    }
    return 1;
}

extern "C" s32 fn_1_1F20A4(Self1A6C* arg0, Arg1A6C* arg1, s32 arg2) {
    if (arg0->byte2C != 0)
        return 0;
    s32 v30 = 2;
    if (arg1->f0 > 2)
        v30 = arg1->f0;
    arg0->f30 = v30;
    s32 v34 = 3;
    arg0->f30 = arg0->f30 + (arg0->f30 & 1);
    if (arg1->f4 > 3)
        v34 = arg1->f4;
    arg0->f34 = v34;
    arg0->f38 = (f32)arg1->f30;
    Rt* sp8 = 0;
    arg0->f3C = (f32)arg1->f34;
    f32 temp_f1 = arg1->f38;
    arg0->f40 = temp_f1;
    arg0->f40 = 0.0f;
    arg0->f48 = (void*)arg2;
    s32 spC = 0;
    void* created = fn_8005A8B4(arg0, &lbl_1_rodata_17458, temp_f1);
    releaseRef(sp8);
    sp8 = fn_8009001C(created);
    fn_8005A8B4(arg0, 0, 0.0f);
    arg0->f44 = fn_800DE390(fn_8005A8B4(arg0, 0, 0.0f));
    spC = spC | 1;
    u32 t2 = (u32)spC & 0xFFFFFFFD;
    u32 t5 = t2 | 4;
    spC = (s32)t2;
    u32 t3 = t5 & 0xFFF0FFFF;
    spC = (s32)t5;
    spC = (s32)(t3 | 0x10000);
    ((Vt54*)*(void***)arg0->f44)->slot54(arg0->f44, (u32*)&spC, (arg0->f34 + 1) * (arg0->f30 * 2), 1, 0);
    keepRef(arg0->f44);
    Rt* oldC = *(Rt**)((char*)sp8 + 0xC);
    releaseRef(oldC);
    *(Rt**)((char*)sp8 + 0xC) = arg0->f44;
    ((Vt90*)*(void***)sp8)->slot90(sp8, 4, arg0->f30, 0);
    for (u32 i = 0; i < (u32)arg0->f30; i++)
        ((Vt90*)*(void***)sp8)->slot94(sp8, (s32)i, arg0->f34 * 2 + 2);
    fn_8005B9F8(arg0->f20, sp8);
    releaseRef(sp8);
    fn_1_1F1A6C(arg0, arg1);
    arg0->byte2C = 1;
    return 1;
}

extern "C" s32 fn_1_1F2308(Self1A6C* arg0, f32 farg0) {
    if (arg0->byte2C == 0)
        return 0;
    PhaseObj* phase = (PhaseObj*)arg0->f48;
    phase->f0 = phase->f0 + arg0->f38 * farg0;
    phase->f4 = phase->f4 + arg0->f3C * farg0;
    phase->f8 = phase->f8 + arg0->f40 * farg0;
    f32 t = phase->f0;
    phase->f0 = t - (f32)(s32)t;
    t = phase->f4;
    phase->f4 = t - (f32)(s32)t;
    return 1;
}

extern "C" s32 fn_1_1F23D8(void* arg0, f32* arg1, f32 farg0) {
    fn_800A66FC((char*)arg0 + 0x4C);
    if (farg0 != 0.0f)
        fn_800A7234((char*)arg0 + 0x4C, arg1, lbl_1_rodata_17468, 0.017453292f * farg0);
    return 1;
}

struct Holder48 {
    u8 pad000[8];
    s32 f8;           // +0x08 (capacity)
    s32 fC;           // +0x0C
    void** f10;       // +0x10 (items)
    s32 f14;          // +0x14 (count)
};

struct Arg2458 {
    u8 pad000[0x34];
    Holder34* f34;    // +0x34
    u8 pad38[0x44 - 0x38];
    void* f44;        // +0x44
    Holder48* f48;    // +0x48
};

struct Vt74Mat {
    u8 pad000[0x74];
    void (*slot74)(void* self, f32* a);       // +0x74
};

extern "C" s32 fn_1_1F2458(Self1A6C* arg0, Arg2458* arg1) {
    Rt* spC = 0;
    f32 mat[16];
    fn_800A66FC(mat);
    if (arg0->byte2C == 0) {
        releaseRef(spC);
        return 0;
    }
    fn_800A67F4(mat, (char*)arg0 + 0x4C, (char*)arg1 + 0x64);
    Holder48* holder = arg1->f48;
    if (holder->f14 >= holder->f8)
        fn_8012E2EC(holder, (void*)fn_80093924);
    s32 idx = holder->f14;
    holder->f14 = idx + 1;
    Rt* item = (Rt*)holder->f10[idx];
    keepRef(item);
    releaseRef(spC);
    spC = item;
    ((Vt74Mat*)*(void***)item)->slot74(item, mat);
    Holder34* holder34 = arg1->f34;
    s32 listIdx = ((MidObj*)item)->fA + holder34->f44[((MidObj*)item)->f8];
    ListHolder* list = (ListHolder*)holder34->f10->items[listIdx];
    s32 cnt = list->count;
    if (cnt < list->cap) {
        list->count = cnt + 1;
    } else {
        fn_800282F4(list, cnt + 1, 4);
    }
    list->items[cnt] = item;
    fn_800F7BCC(holder34, list, listIdx, (s32)(unsigned long)list->items, item);
    fn_8012AF7C(arg1->f44, arg0, holder34);
    s32 listIdx2 = ((MidObj*)spC)->fA + holder34->f44[((MidObj*)spC)->f8];
    ListHolder* list2 = (ListHolder*)holder34->f10->items[listIdx2];
    void* (*cb)(void*) = list2->cb1C;
    if (cb != 0 && ((List*)list2)->items[((List*)list2)->count - 1] == spC)
        cb(holder34->f30);
    s32 cnt2 = ((List*)list2)->count;
    ((List*)list2)->count = cnt2 - 1;
    fn_800F7BCC(holder34, list2, listIdx2, cnt2, 0);
    releaseRef(spC);
    return 1;
}
