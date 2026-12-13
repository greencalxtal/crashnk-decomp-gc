// REL unit .text 0x22D8E0..0x22DCE0: fn_1_22D8E0 resolves the current
// node through the arg0+0x34 chain (index from lbl_80239590), reads
// three float triples, normalizes each length with an frsqrte Newton
// approximation, and rescales every item of arg1's +0x1C list by the
// average ratio (slot +0x90, and slot +0x74 when arg1+0x24 is set);
// fn_1_22DC78 registers it for lbl_1_bss_6092C via fn_801361E0.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern void* lbl_80239590;
extern void* lbl_80239508;
extern void* lbl_802394F4;
extern void* lbl_1_bss_6092C;
extern s32 lbl_8023F720;
extern float lbl_1_rodata_179F8;
extern float lbl_1_rodata_17A10;
extern float lbl_1_rodata_17A14;
extern float lbl_1_rodata_17A18;

extern "C" {
void fn_1_22B270(void* arg);
void fn_800FF880(void* a, void* b);
void fn_801361E0(int a, void* b, void* c, void** d);
void fn_1_22D8E0(void* arg0, void* arg1);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" void fn_1_22D8E0(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* obj34 = *(char**)(arg0 + 0x34);
    s32 idx1 = *(s32*)((char*)lbl_80239590 + 8);
    char* innerList = *(char**)(obj34 + 0x44);
    void** itemsBase = *(void***)(*(char**)(obj34 + 0x10) + 0x10);
    s32 idx2 = *(s32*)(innerList + idx1 * 4);
    char* node = (char*)itemsBase[idx2];
    s32 sel = *(s32*)(node + 0x18);
    char* var;
    if (sel >= 0) {
        var = *(char**)(*(char**)(node + 0x10) + sel * 4);
    } else if (*(s32*)(node + 8) != 0) {
        var = *(char**)(*(char**)(node + 0x10) + (*(s32*)(node + 8) - 1) * 4);
    } else {
        var = *(char**)(node + 0x14);
    }
    f32 len1sq = *(f32*)(var + 0x30) * *(f32*)(var + 0x30) + *(f32*)(var + 0x2C) * *(f32*)(var + 0x2C) + *(f32*)(var + 0x34) * *(f32*)(var + 0x34);
    f32 len1 = len1sq;
    if (len1sq > lbl_1_rodata_179F8) {
        len1 = sqrtApprox(len1sq);
    }
    f32 len2sq = *(f32*)(var + 0x14) * *(f32*)(var + 0x14) + *(f32*)(var + 0xC) * *(f32*)(var + 0xC) + *(f32*)(var + 0x10) * *(f32*)(var + 0x10);
    f32 len2 = len2sq;
    if (len2sq > lbl_1_rodata_179F8) {
        len2 = sqrtApprox(len2sq);
    }
    f32 len3sq = *(f32*)(var + 0x24) * *(f32*)(var + 0x24) + *(f32*)(var + 0x1C) * *(f32*)(var + 0x1C) + *(f32*)(var + 0x20) * *(f32*)(var + 0x20);
    f32 len3 = len3sq;
    if (len3sq > lbl_1_rodata_179F8) {
        len3 = sqrtApprox(len3sq);
    }
    f32 avg = (len1 + len2 + len3) / lbl_1_rodata_17A10;
    f32 ratio = avg / *(f32*)(arg1 + 0x20);
    u8 nearOne = ratio >= lbl_1_rodata_17A14 && ratio <= lbl_1_rodata_17A18;
    if (!nearOne) {
        s32 i = 0;
        s32 off = 0;
        for (;;) {
            char* list = *(char**)(arg1 + 0x1C);
            if (i >= *(s32*)(list + 8)) {
                break;
            }
            void* item = *(void**)(*(char**)(list + 0x10) + off);
            s32 offset1 = *(s32*)((char*)lbl_80239508 + 8);
            char* base1 = (char*)item + offset1;
            f32 vec[3];
            vec[0] = *(f32*)(base1 + 0) / ratio;
            vec[1] = *(f32*)(base1 + 4) / ratio;
            vec[2] = *(f32*)(base1 + 8) / ratio;
            ((void (**)(void*, f32*, void*))*(void**)item)[0x90 / 4](item, vec, base1);
            if (*(u8*)(arg1 + 0x24) != 0) {
                s32 offset2 = *(s32*)((char*)lbl_802394F4 + 8);
                char* base2 = (char*)item + offset2;
                f32 vec2[4];
                vec2[0] = *(f32*)(base2 + 0) * ratio;
                vec2[1] = *(f32*)(base2 + 4) * ratio;
                vec2[2] = *(f32*)(base2 + 8) * ratio;
                vec2[3] = *(f32*)(base2 + 0xC);
                ((void (**)(void*, f32*, void*))*(void**)item)[0x74 / 4](item, vec2, base2);
            }
            i++;
            off += 4;
        }
        *(f32*)(arg1 + 0x20) = avg;
    }
    fn_800FF880(arg0_, arg1_);
}

extern "C" void fn_1_22DC78() {
    s32 saved = lbl_8023F720;
    if (lbl_1_bss_6092C == 0 || (*(u32*)((char*)lbl_1_bss_6092C + 0x24) & 4) == 0) {
        fn_1_22B270(lbl_1_bss_6092C);
    }
    fn_801361E0(saved, lbl_1_bss_6092C, (void*)fn_1_22D8E0, &lbl_1_bss_6092C);
}
