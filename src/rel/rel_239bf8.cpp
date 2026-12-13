// REL unit .text 0x239BF8..0x23A1C0: fn_1_239BF8 teardown chain
// (34214 level with fn_1_23A420 on the +0x1C sub-object, then
// the 341F0/33EE0/33EC4/33E84 levels); fn_1_239D04 copies a
// pair and calls fn_1_239D38; fn_1_239D38 sweeps the 0x2C-stride
// entries computing a per-kind vector length, range-checking it
// against entry+0x14/0x18, wrapping the fractional pair against
// entry+0x24/0x28, and storing through slot 0xC when the pair
// exceeds the input pair; fn_1_23A184/fn_1_23A198 copy pairs;
// fn_1_23A1AC returns the entry-list end pointer.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern float lbl_1_rodata_17AF8;
extern float lbl_1_rodata_17B14;
extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33EE0[];
extern char lbl_1_data_341F0[];
extern char lbl_1_data_34214[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_239BF8(void* arg0, s16 arg1);
void fn_1_239D04(void* arg0, void* unused, void* pair);
void fn_1_239D38(void* arg0, void* pair);
void fn_1_23A184(void* dst, void* src);
void fn_1_23A198(void* dst, void* src);
u32 fn_1_23A1AC(void* arg0);
void* fn_1_23A1C0(void* arg0);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_2A6B1C(void* self, int one);
void fn_1_23A420(void* obj, int zero);
f64 ceil(f64 x);
f64 floor(f64 x);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

static inline f32 vecLen(f32 x, f32 y, f32 z) {
    f32 lenSq = z * z + (x * x + y * y);
    f32 len = lenSq;
    if (lenSq > lbl_1_rodata_17AF8) {
        len = sqrtApprox(lenSq);
    }
    return len;
}

static inline f32 fabsBits(f32 x) {
    u32 u = *(u32*)&x;
    u &= 0x7FFFFFFF;
    return *(f32*)&u;
}

extern "C" void* fn_1_239BF8(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_34214;
        if (arg0 + 0x1C != 0) {
            fn_1_23A420(arg0 + 0x1C, 0);
        }
        *(void**)(arg0 + 0) = lbl_1_data_341F0;
        *(void**)(arg0 + 0) = lbl_1_data_33EE0;
        *(void**)(arg0 + 0) = lbl_1_data_33EC4;
        *(void**)(arg0 + 0) = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0_, 1);
        if (arg0 + 8 != 0) {
            fn_1_2321F8(arg0 + 8, 0);
        }
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0x10);
        }
    }
    return arg0_;
}

extern "C" void fn_1_239D04(void* arg0, void* unused, void* pair_) {
    (void)unused;
    char* pair = (char*)pair_;
    s32 local[2];
    local[0] = *(s32*)(pair + 0);
    local[1] = *(s32*)(pair + 4);
    fn_1_239D38(arg0, local);
}

extern "C" void fn_1_239D38(void* arg0_, void* pair_) {
    char* arg0 = (char*)arg0_;
    s32* pair = (s32*)pair_;
    char* entry = (char*)fn_1_23A1C0(arg0 + 0x1C);
    u32 end = fn_1_23A1AC(arg0 + 0x1C);
    if (*(void**)(arg0 + 0x28) == 0) {
        return;
    }
    while ((u32)entry != end) {
        char* objC = *(char**)(entry + 0xC);
        s32 kind = *(s32*)(entry + 0x10);
        f32 len;
        f32 local44[4];
        switch (kind) {
        case 0:
            len = vecLen(*(f32*)(objC + 0x60), *(f32*)(objC + 0x64),
                         *(f32*)(objC + 0x68));
            break;
        case 1:
            len = vecLen(*(f32*)(objC + 0x70), *(f32*)(objC + 0x74),
                         *(f32*)(objC + 0x78));
            break;
        case 3:
            local44[0] = *(f32*)(objC + 0x80);
            local44[1] = *(f32*)(objC + 0x84);
            local44[2] = *(f32*)(objC + 0x88);
            local44[3] = *(f32*)(objC + 0x8C);
            len = vecLen(local44[0], local44[1], local44[2]);
            break;
        case 2:
            local44[0] = *(f32*)(objC + 0x90);
            local44[1] = *(f32*)(objC + 0x94);
            local44[2] = *(f32*)(objC + 0x98);
            local44[3] = *(f32*)(objC + 0x9C);
            len = vecLen(local44[0], local44[1], local44[2]);
            break;
        default:
            len = -1.0f;
            break;
        }
        if (len >= *(f32*)(entry + 0x14) && len <= *(f32*)(entry + 0x18)) {
            f32 step = *(f32*)(entry + 0x20);
            s32 localPair[2];
            fn_1_23A198(localPair, (s32*)(entry + 0x24));
            f32 frac = *(f32*)(localPair + 1) + step;
            f32 afrac = fabsBits(frac);
            *(f32*)(localPair + 1) = frac;
            if (afrac >= lbl_1_rodata_17B14) {
                f32 adj;
                if (frac > 0.0f) {
                    adj = (f32)floor((f64)frac);
                } else {
                    adj = (f32)ceil((f64)frac);
                }
                *(f32*)(localPair + 1) = frac - adj;
                localPair[0] += (s32)adj;
            }
            s32 wrapped[2];
            fn_1_23A198(wrapped, localPair);
            int gt;
            if (pair[0] > wrapped[0]) {
                gt = 1;
            } else if (pair[0] == wrapped[0]) {
                gt = *(f32*)(pair + 1) > *(f32*)(wrapped + 1) ? 1 : 0;
            } else {
                gt = 0;
            }
            if (gt) {
                fn_1_23A184((s32*)(entry + 0x24), pair);
                *(f32*)(entry + 0x1C) = len;
                void* mgr = *(void**)(arg0 + 0x28);
                ((void (**)(void*, void*))*(void**)mgr)[0xC / 4](mgr, entry);
            }
        }
        entry += 0x2C;
    }
}

extern "C" void fn_1_23A184(void* dst_, void* src_) {
    char* dst = (char*)dst_;
    char* src = (char*)src_;
    *(s32*)(dst + 0) = *(s32*)(src + 0);
    *(f32*)(dst + 4) = *(f32*)(src + 4);
}

extern "C" void fn_1_23A198(void* dst_, void* src_) {
    char* dst = (char*)dst_;
    char* src = (char*)src_;
    *(s32*)(dst + 0) = *(s32*)(src + 0);
    *(f32*)(dst + 4) = *(f32*)(src + 4);
}

extern "C" u32 fn_1_23A1AC(void* arg0_) {
    char* arg0 = (char*)arg0_;
    return (u32)(*(char**)(arg0 + 8) + *(s32*)(arg0 + 4) * 0x2C);
}
