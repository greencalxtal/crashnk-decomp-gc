// REL unit .text 0x1E8648..0x1E8B58: build the 211-entry unit grid
// at lbl_1_bss_56BA8+0x6AC (serpentine 0.1 accumulation), derive the
// normalized table at +0x1090 with lengths at +0x360 and the max at
// +0x1A74, the fn_8015039C list registration through slots
// 0x54/0x90/0x94/0x98, and the static initializer array-constructing
// both tables. Verified against the retail disassembly. Type and
// member names are placeholders.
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
typedef double f64;

struct Rt {
    void** vt;
    u32 rc;
};

struct Vec3Holder {
    u8 pad000[0xC];
    Rt* fC;           // +0x0C
};

struct Self8648 {
    u8 pad000[0x20];
    void* f20;        // +0x20
    u8 pad24[0x54 - 0x24];
    Rt* f54;          // +0x54
};

struct Vt54 {
    u8 pad000[0x54];
    void (*slot54)(void* self, u32* a, s32 b, s32 c, void* d, u32 e); // +0x54
};

struct Vt90 {
    u8 pad000[0x90];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);       // +0x90
    void (*slot94)(void* self, s32 a, s32 b);              // +0x94
    void (*slot98)(void* self, s32 a, s32 b);              // +0x98
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* item);
Vec3Holder* fn_8009001C(void* a);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_1_FCEFC();
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern u8 lbl_1_bss_56BA8[];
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

static inline f32 vecLen(f32 x, f32 y, f32 z) {
    f32 len2 = z * z + (x * x + y * y);
    f32 len = len2;
    if (len2 > 0.0f) {
        f64 t = __frsqrte(len2);
        t = 0.5 * t * -(((f64)len2 * (t * t)) - 3.0);
        t = 0.5 * t * -(((f64)len2 * (t * t)) - 3.0);
        f32 sp8 = (f32)((f64)len2 * (0.5 * t * -(((f64)len2 * (t * t)) - 3.0)));
        len = sp8;
    }
    return len;
}

extern "C" void fn_1_1E8648() {
    f32* table = (f32*)(lbl_1_bss_56BA8 + 0x6AC);
    f32 rowX = 0.0f;
    f32 stepY = 0.1f;
    f32 y = 0.0f;
    table[0] = rowX;
    table[1] = y;
    table[2] = 0.0f;
    int idx = 1;
    for (int row = 0; row < 10; row++) {
        table[idx * 3 + 0] = rowX + 0.1f;
        table[idx * 3 + 1] = y;
        table[idx * 3 + 2] = 0.0f;
        idx++;
        for (int k = 0; k < 10; k++) {
            y = y + stepY;
            table[idx * 3 + 0] = rowX;
            table[idx * 3 + 1] = y;
            table[idx * 3 + 2] = 0.0f;
            idx++;
            table[idx * 3 + 0] = rowX + 0.1f;
            table[idx * 3 + 1] = y;
            table[idx * 3 + 2] = 0.0f;
            idx++;
        }
        rowX = rowX + 0.1f;
        stepY = stepY * -1.0f;
    }
    f32* lengths = (f32*)(lbl_1_bss_56BA8 + 0x360);
    f32* maxLen = (f32*)(lbl_1_bss_56BA8 + 0x1A74);
    *maxLen = 0.0f;
    f32* table2 = (f32*)(lbl_1_bss_56BA8 + 0x1090);
    for (int i = 0; i < 0xD3; i++) {
        f32 x = table[i * 3 + 0] - 0.5f;
        f32 yy = table[i * 3 + 1] - 0.5f;
        f32 z = table[i * 3 + 2] - 0.0f;
        table2[i * 3 + 0] = x;
        table2[i * 3 + 1] = yy;
        table2[i * 3 + 2] = z;
        if (x != 0.0f || yy != 0.0f || z != 0.0f) {
            f32 len = vecLen(x, yy, z);
            f32 inv = 1.0f / len;
            table2[i * 3 + 0] = x * inv;
            table2[i * 3 + 1] = yy * inv;
            table2[i * 3 + 2] = z * inv;
        }
        f32 len = vecLen(x, yy, z);
        lengths[i] = len;
        if (len > *maxLen) {
        } else {
            len = *maxLen;
        }
        *maxLen = len;
    }
}

extern "C" void fn_1_1E8954(Self8648* arg0, void* arg1) {
    void* created = fn_8005A8B4(arg0);
    Vec3Holder* spC = fn_8009001C(created);
    u32 sp8 = 0;
    u32 t = 1 | 4;
    sp8 = 1;
    sp8 = t;
    t = t & 0xFFF0FFFF;
    sp8 = t;
    sp8 = sp8 | 0x10000;
    ((Vt54*)*(void***)arg0->f54)->slot54(arg0->f54, &sp8, 211, 0, arg1, t);
    keepRef(arg0->f54);
    releaseRef(spC->fC);
    spC->fC = arg0->f54;
    ((Vt90*)*(void***)spC)->slot90(spC, 4, 1, 0);
    ((Vt90*)*(void***)spC)->slot94(spC, 0, 211);
    for (int i = 0; i < 0xD3; i++)
        ((Vt90*)*(void***)spC->fC)->slot98(spC->fC, i, -1);
    fn_8005B9F8(arg0->f20, spC);
    releaseRef((Rt*)spC);
}

extern "C" void fn_1_1E8AC8() {
    *(f32*)(lbl_1_bss_56BA8 + 0x354) = *(f32*)__float_epsilon;
    *(f32*)(lbl_1_bss_56BA8 + 0x358) = *(f32*)__float_max;
    *(f32*)(lbl_1_bss_56BA8 + 0x35C) = *(f32*)__float_min;
    fn_80007024(lbl_1_bss_56BA8 + 0x6AC, (void*)fn_1_FCEFC, 0, 0xC, 0xD3);
    fn_80007024(lbl_1_bss_56BA8 + 0x1090, (void*)fn_1_FCEFC, 0, 0xC, 0xD3);
}
