// REL unit .text 0x1D2BE4..0x1D3238 + .ctors 0x5FC..0x600 (from tu_1d2be4).
//
// fn_1_1D2BE4(arg0): r31 = &lbl_1_data_271A8, r30 = &lbl_1_bss_511B8
//   kept across calls. entry = r30+0x5FC + *(271A8+0xBC)*0x70.
//   dt(f31) = *17250 (0.001f) * (f32)(u32)(*(*(lbl_1_bss_84C0+8))+8)
//   via the 2^52 double magic in retail (stw 0x43300000/v to a stack
//   double, lfd, subtract *17258, fmuls). If *(271A8+0x1B4) !=
//   *17218 (-1.0f, fcmpu): += dt. obj50 = *(*lbl_1_bss_4C070+0x50)
//   (r29). If *(271A8+0x1B4) >= *17254 (1.5f; fcmpo + cror eq,gt):
//   *(1B4) = *17218; obj50b = *(4C070+0x50) (reloaded); if
//   fn_1_23E2B8(*(511B8+0x67C array)[*(271A8+0x1B0)], &17218) != 0:
//   buf = fn_1_1B8E40(0xA0); fn_1_13A2DC(buf, 0xA0, 271A8+0x5B8,
//   arr67C[idx]) (variadic, buf pass-through in r3); slot8(obj50b,
//   buf) and slot10(obj50b) via *(obj50b+4) vtable; fn_1_1B8EB8(buf).
//   If (*(u8*)(511B8+0x828)) { =0; *(271A8+0x1A4) = *(271A8+0x1A8); }
//   flag27 = 0. Branch on *(1A8) vs *(1A4) (cmpw):
//   <: *(1AC) += dt**(entry+0x24) (fmadds); loop while *(1AC) >
//     *(entry+8): *(1A4)--; *(1AC) -= step; *(1B4) = *17218; goto tail.
//   >: *(1AC) = -(dt**(entry+0x24)) + *(1AC) (fnmsubs); loop while
//     *(1AC) < -*step: *(1A4)++; *(1AC) += step; *(1B4) = *17218.
//   ==: if *(1AC) > *1721C (0.0): *(1AC) = -(dt*e24) + *(1AC)
//     (fnmsubs); if < 0: *(1AC) = 0.0; *(1B4) = *17218.
//     elif *(1AC) < 0.0: *(1AC) = dt*e24 + *(1AC) (fmadds); if > 0:
//     *(1AC) = 0.0; *(1B4) = *17218.
//     else (==0): newidx = *(1A4) + ceil(*(entry+4)/2) (srawi+addze);
//     while newidx < 0: += *(1A0); newidx %= *(1A0) (divw/mullw/subf);
//     if newidx != *(1B0): *(1B0) = newidx; *(1B4) = *1721C;
//     obj50 = *(4C070+0x50); if obj50 && slot1C(obj50) (byte):
//     slot14(obj50); slotC(obj50); base = 511B8+0x74C (or +0x798 if
//     *(271A8+0xC0)==3); obj7E4 = *(511B8+0x7E4); fn_800C93D8(obj7E4,
//     7, *(base+newidx*4)); tmp = fn_1_1B18D4(271A8+0x5AC); sub =
//     *(tmp+0xC); res = fn_8009768C(sub, 0); if obj7E4 &&
//     *(obj7E4+0x34) && *(res+0x34): memcpy(*(res+0x34),
//     *(obj7E4+0x34), *(res+0x30)); slot64(sub);
//     fn_1_23D804(obj50, tmp); flag27 = 1 (also when newidx ==
//     old *(1B0), via beq to the flag store).
//   Tail: for i < *(entry+4): fn_1_1D1950(i, entry, *(1A4),
//   *(1AC) as f1); half = ceil(*(entry+4)/2) (srawi+addze);
//   first678 = *(*( *(511B8+0x678)+0x1C)+0x10); if flag27 byte:
//   if obj50(r29) && slot20(obj50) byte: fn_8012DC94(first678,
//   half); if fn_1_4B37C(271A8+0x67C,0)!=2: fn_1_4B8D4(...,2);
//   fn_1_1A2D64(); else: fn_8012DC28(first678, half); if
//   fn_1_4B37C()!=1: fn_1_4B8D4(...,1); fn_1_1A2D64(); else (flag
//   0): fn_8012DC28(first678, half); if fn_1_4B37C()!=0:
//   fn_1_4B8D4(...,0); fn_1_1A2D64();
//   fn_80112E94(arg0, *(511B8+0x678)).
// fn_1_1D30E0(void): obj = lbl_1_bss_65944; if !obj return 0;
//   return slot20(obj) == 2 (subfic/cntlzw/srwi bool idiom).
// fn_1_1D3134 (static initializer, .ctors): obj = &lbl_1_bss_511B8;
//   floats eps/max/min at +0x3C8/+0x3CC/+0x3D0; *(obj+0x678) = 0;
//   __register_global_object(obj+0x678, &fn_1_120C8, obj+0x66C)
//   (three arguments); fn_80007024(obj+0x74C, &fn_1_1D32A8,
//   &fn_1_1296C, 4, 0x10); __register_global_object(0, &fn_1_1D3270,
//   obj+0x740); fn_80007024(obj+0x798, &fn_1_1D32A8, &fn_1_1296C, 4,
//   0x10); __register_global_object(0, &fn_1_1D3238, obj+0x78C);
//   *(obj+0x7E4) = 0; __register_global_object(obj+0x7E4,
//   &fn_1_1296C, obj+0x7D8).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
extern char lbl_1_data_271A8[];
extern char lbl_1_bss_511B8[];
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_4C070;
extern void* lbl_1_bss_65944;
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern f32 lbl_1_rodata_17218;
extern f32 lbl_1_rodata_1721C;
extern f32 lbl_1_rodata_17250;
extern f32 lbl_1_rodata_17254;
void fn_1_120C8(void);
void fn_1_1296C(void);
void fn_1_1D3238(void);
void fn_1_1D3270(void);
void fn_1_1D32A8(void);
void* __register_global_object(void* object, void* destructor, void* regmem);
void fn_80007024(void* a, void* b, void* c, s32 d, s32 e);
s32 fn_1_23E2B8(void* a, void* b);
void* fn_1_1B8E40(s32 size);
void fn_1_1B8EB8(void* a);
void fn_1_13A2DC(void* a, s32 b, void* c, ...);
void fn_1_1D1950(s32 a, void* b, s32 c, f32 d);
void fn_8012DC28(void* a, s32 b);
void fn_8012DC94(void* a, s32 b);
s32 fn_1_4B37C(void* a, s32 b);
void fn_1_4B8D4(void* a, s32 b);
void fn_1_1A2D64(void);
void* fn_1_1B18D4(void* a);
void* fn_8009768C(void* a, s32 b);
u8 fn_800C93D8(void* a, s32 b, void* c);
void fn_1_23D804(void* a, void* b);
void* memcpy(void* dst, const void* src, u32 n);
void fn_80112E94(void* a, void* b);
void fn_1_1D3134(void);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1D3134;
#pragma force_active off

#define G271(off) (*(s32*)(lbl_1_data_271A8 + (off)))
#define GF271(off) (*(f32*)(lbl_1_data_271A8 + (off)))
#define G511(off) ((char*)lbl_1_bss_511B8 + (off))

static inline u8 callSlotByte(void* viaObj, s32 slot, void* obj) {
    void** vt = *(void***)viaObj;
    return ((u8 (*)(void*))vt[slot / 4])(obj);
}

static inline void callSlotVoid(void* viaObj, s32 slot, void* obj) {
    void** vt = *(void***)viaObj;
    ((void (*)(void*))vt[slot / 4])(obj);
}

/* Function pointer stored directly in the table at *(obj+4)+slot
   (lwz r12,4(obj); lwz r12,slot(r12) in retail). */
static inline void callViaVoid(void* via, s32 slot, void* obj) {
    ((void (*)(void*))*(void**)((char*)via + slot))(obj);
}

static inline u8 callViaByte(void* via, s32 slot, void* obj) {
    return ((u8 (*)(void*))*(void**)((char*)via + slot))(obj);
}

extern "C" void fn_1_1D2BE4(void* arg0) {
    char* g271 = lbl_1_data_271A8;
    char* g511 = lbl_1_bss_511B8;
    char* entry = g511 + 0x5FC + G271(0xBC) * 0x70;
    f32 dt = lbl_1_rodata_17250 *
             (f32)(u32)(*(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 8) + 8));
    void* obj50;
    void* obj50b;
    u8 flag27 = 0;

    if (GF271(0x1B4) != lbl_1_rodata_17218) {
        GF271(0x1B4) = GF271(0x1B4) + dt;
    }
    obj50 = *(void**)((char*)lbl_1_bss_4C070 + 0x50);
    if (GF271(0x1B4) >= lbl_1_rodata_17254) {
        GF271(0x1B4) = lbl_1_rodata_17218;
        obj50b = *(void**)((char*)lbl_1_bss_4C070 + 0x50);
        if (fn_1_23E2B8(*(void**)((char*)*(void**)(g511 + 0x67C) +
                                  G271(0x1B0) * 4),
                       &lbl_1_rodata_17218) != 0) {
            void* buf = fn_1_1B8E40(0xA0);
            void* via = *(void**)((char*)obj50b + 4);

            fn_1_13A2DC(buf, 0xA0, g271 + 0x5B8,
                        *(void**)((char*)*(void**)(g511 + 0x67C) +
                                  G271(0x1B0) * 4));
            callViaVoid(via, 8, obj50b);
            callViaVoid(via, 0x10, obj50b);
            fn_1_1B8EB8(buf);
        }
    }
    if (*(u8*)(g511 + 0x828) != 0) {
        *(u8*)(g511 + 0x828) = 0;
        G271(0x1A4) = G271(0x1A8);
    }
    if (G271(0x1A8) < G271(0x1A4)) {
        GF271(0x1AC) = dt * *(f32*)(entry + 0x24) + GF271(0x1AC);
        for (;;) {
            f32 step = *(f32*)(entry + 8);
            if (GF271(0x1AC) > step) {
                G271(0x1A4) = G271(0x1A4) - 1;
                GF271(0x1AC) = GF271(0x1AC) - step;
                continue;
            }
            break;
        }
        GF271(0x1B4) = lbl_1_rodata_17218;
    } else if (G271(0x1A8) > G271(0x1A4)) {
        GF271(0x1AC) = -(dt * *(f32*)(entry + 0x24)) + GF271(0x1AC);
        for (;;) {
            f32 step = *(f32*)(entry + 8);
            if (GF271(0x1AC) < -step) {
                G271(0x1A4) = G271(0x1A4) + 1;
                GF271(0x1AC) = GF271(0x1AC) + step;
                continue;
            }
            break;
        }
        GF271(0x1B4) = lbl_1_rodata_17218;
    } else if (GF271(0x1AC) > lbl_1_rodata_1721C) {
        f32 v = -(dt * *(f32*)(entry + 0x24)) + GF271(0x1AC);

        GF271(0x1AC) = v;
        if (v < lbl_1_rodata_1721C) {
            GF271(0x1AC) = lbl_1_rodata_1721C;
        }
        GF271(0x1B4) = lbl_1_rodata_17218;
    } else if (GF271(0x1AC) < lbl_1_rodata_1721C) {
        f32 v = dt * *(f32*)(entry + 0x24) + GF271(0x1AC);

        GF271(0x1AC) = v;
        if (v > lbl_1_rodata_1721C) {
            GF271(0x1AC) = lbl_1_rodata_1721C;
        }
        GF271(0x1B4) = lbl_1_rodata_17218;
    } else {
        s32 newidx = G271(0x1A4) + (*(s32*)(entry + 4) / 2 +
                                   (*(s32*)(entry + 4) & 1));

        while (newidx < 0) {
            newidx += G271(0x1A0);
        }
        newidx = newidx % G271(0x1A0);
        if (newidx != G271(0x1B0)) {
            char* base;
            void* obj7E4;
            void* tmp;
            void* sub;
            void* res;

            G271(0x1B0) = newidx;
            GF271(0x1B4) = lbl_1_rodata_1721C;
            obj50b = *(void**)((char*)lbl_1_bss_4C070 + 0x50);
            if (obj50b != 0) {
                void* via = *(void**)((char*)obj50b + 4);
                if (callViaByte(via, 0x1C, obj50b) != 0) {
                    callViaVoid(via, 0x14, obj50b);
                    callViaVoid(via, 0xC, obj50b);
                }
            }
            base = (G271(0xC0) == 3) ? g511 + 0x798 : g511 + 0x74C;
            obj7E4 = *(void**)(g511 + 0x7E4);
            fn_800C93D8(obj7E4, 7, *(void**)(base + newidx * 4));
            tmp = fn_1_1B18D4(g271 + 0x5AC);
            sub = *(void**)((char*)tmp + 0xC);
            res = fn_8009768C(sub, 0);
            if (obj7E4 != 0 &&
                *(void**)((char*)obj7E4 + 0x34) != 0 &&
                *(void**)((char*)res + 0x34) != 0) {
                memcpy(*(void**)((char*)res + 0x34),
                       *(void**)((char*)obj7E4 + 0x34),
                       *(u32*)((char*)res + 0x30));
                callSlotVoid(sub, 0x64, sub);
            }
            fn_1_23D804(obj50b, tmp);
        }
        flag27 = 1;
    }
    {
        s32 i;
        s32 count;
        s32 half;
        void* first678;

        for (i = 0; i < *(s32*)(entry + 4); i++) {
            fn_1_1D1950(i, entry, G271(0x1A4), GF271(0x1AC));
        }
        count = *(s32*)(entry + 4);
        half = (count >> 1) + (count & 1);
#ifdef PORT
        /* retail: lwz r3,0x10(r3); lwz r23,0(r3) -- one more load than below */
        first678 = *(void**)*(void**)((char*)*(void**)((char*)*(void**)(g511 + 0x678) + 0x1C) + 0x10);
#else
        first678 = *(void**)((char*)*(void**)((char*)*(void**)(g511 + 0x678) + 0x1C) + 0x10);
#endif
        if (flag27 != 0) {
            if (obj50 != 0 && callViaByte(*(void**)((char*)obj50 + 4), 0x20, obj50) != 0) {
                fn_8012DC94(first678, half);
                if (fn_1_4B37C(g271 + 0x67C, 0) != 2) {
                    fn_1_4B8D4(g271 + 0x67C, 2);
                    fn_1_1A2D64();
                }
            } else {
                fn_8012DC28(first678, half);
                if (fn_1_4B37C(g271 + 0x67C, 0) != 1) {
                    fn_1_4B8D4(g271 + 0x67C, 1);
                    fn_1_1A2D64();
                }
            }
        } else {
            fn_8012DC28(first678, half);
            if (fn_1_4B37C(g271 + 0x67C, 0) != 0) {
                fn_1_4B8D4(g271 + 0x67C, 0);
                fn_1_1A2D64();
            }
        }
    }
    fn_80112E94(arg0, *(void**)(g511 + 0x678));
}

extern "C" s32 fn_1_1D30E0(void) {
    void* obj = lbl_1_bss_65944;
    void** vt;
    s32 result;

    if (obj == 0) {
        return 0;
    }
    vt = *(void***)obj;
    result = ((s32 (*)(void*))vt[0x20 / 4])(obj);
    return result == 2;
}

extern "C" void fn_1_1D3134(void) {
    char* obj = lbl_1_bss_511B8;

    *(f32*)(obj + 0x3C8) = __float_epsilon;
    *(f32*)(obj + 0x3CC) = __float_max;
    *(f32*)(obj + 0x3D0) = __float_min;
    *(u32*)(obj + 0x678) = 0;
    __register_global_object(obj + 0x678, (void*)&fn_1_120C8, obj + 0x66C);
    fn_80007024(obj + 0x74C, (void*)&fn_1_1D32A8, (void*)&fn_1_1296C, 4, 0x10);
    __register_global_object(0, (void*)&fn_1_1D3270, obj + 0x740);
    fn_80007024(obj + 0x798, (void*)&fn_1_1D32A8, (void*)&fn_1_1296C, 4, 0x10);
    __register_global_object(0, (void*)&fn_1_1D3238, obj + 0x78C);
    *(u32*)(obj + 0x7E4) = 0;
    __register_global_object(obj + 0x7E4, (void*)&fn_1_1296C, obj + 0x7D8);
}
