// REL unit .text 0x280368..0x280EF8 region:
// fn_1_280368 vec3 add. fn_1_28039C contact sweep
// over arg2's 0x60 records (reverse): transform
// record points +0x20/+0x30 by *arg0/*arg1, append
// a record to arg3 via fn_1_274AA0 when points are
// within tol (and not a near-duplicate of the last
// arg3 record center), else swap-remove the record;
// finally append the arg3 last-record template via
// fn_1_273BD4 when the type flag says so.
// fn_1_280A84 best vertex by dot over mesh verts.
// fn_1_280B90 best of the object's three vec3s.
// fn_1_280C20 store slot-0x38 result into the
// arg2-indexed vec4 slot.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern float __float_nan;
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_3D14[];
extern float lbl_1_rodata_1ABC4;

typedef void (*Slot38Fn)(void* out, void* self, void* in);

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" {
void fn_1_280368(void* arg0, void* arg1, void* arg2);
void fn_1_28039C(void** arg0, void** arg1, void* arg2,
                 void* arg3, f32 tol);
void* fn_1_280A84(void** arg0, void* arg1, void* arg2);
void* fn_1_280B90(void** arg0, void* arg1);
void* fn_1_280C20(void* arg0, void* arg1, s32 arg2);

void fn_1_28EE64(void* obj);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_2F1E2C(void* transform, f32* point);
void fn_1_274AA0(void* list, void* end, s32 one, void* rec);
void fn_1_273BD4(void* list, void* pos, u32 n, void* value);
}

extern "C" void fn_1_280368(void* arg0_, void* arg1_, void* arg2_) {
    f32* arg0 = (f32*)arg0_;
    f32* arg1 = (f32*)arg1_;
    f32* arg2 = (f32*)arg2_;
    arg0[0] = arg1[0] + arg2[0];
    arg0[1] = arg1[1] + arg2[1];
    arg0[2] = arg1[2] + arg2[2];
}

struct Rec80 {
    void* vt;     // 0x00
    s32 w4;       // 0x04
    s32 w8;       // 0x08
    s32 wC;       // 0x0C
    f32 f10;      // 0x10
    f32 f14;      // 0x14
    f32 f18;      // 0x18
    f32 f1C;      // 0x1C
    f32 f20;      // 0x20
    f32 f24;      // 0x24
    f32 f28;      // 0x28
    f32 f2C;      // 0x2C
    f32 f30;      // 0x30
    f32 f34;      // 0x34
    f32 f38;      // 0x38
    f32 f3C;      // 0x3C
    f32 f40;      // 0x40
    f32 f44;      // 0x44
    f32 f48;      // 0x48
    f32 f4C;      // 0x4C
    u8 b50;       // 0x50
    u8 pad51[3];
    f32 f54;      // 0x54
    f32 f58;      // 0x58
    f32 f5C;      // 0x5C
    f32 f60;      // 0x60
    f32 f64;      // 0x64
    s32 w68;      // 0x68
    s32 w6C;      // 0x6C
    s32 w70;      // 0x70
    s32 pad74[3];
};

static inline void copyRec80From(Rec80* dst, char* src) {
    s32 i;
    dst->w4 = *(s32*)(src + 4);
    dst->w8 = *(s32*)(src + 8);
    dst->wC = *(s32*)(src + 0xC);
    for (i = 0; i < 16; i++) {
        *(f32*)((char*)dst + 0x10 + i * 4) =
            *(f32*)(src + 0x10 + i * 4);
    }
    dst->b50 = *(u8*)(src + 0x50);
    dst->f54 = *(f32*)(src + 0x54);
    dst->f58 = *(f32*)(src + 0x58);
    dst->f5C = *(f32*)(src + 0x5C);
    dst->f60 = *(f32*)(src + 0x60);
    dst->f64 = *(f32*)(src + 0x64);
    dst->w68 = *(s32*)(src + 0x68);
    dst->w6C = *(s32*)(src + 0x6C);
    dst->w70 = *(s32*)(src + 0x70);
}

extern "C" void fn_1_28039C(void** arg0, void** arg1_,
                            void* arg2_, void* arg3_,
                            f32 tol) {
    char* arg2 = (char*)arg2_;
    char* arg3 = (char*)arg3_;
    Rec80 rec;
    char tmpl[0x60];
    char* last = *(char**)(arg3 + 8) +
                 (*(s32*)(arg3 + 4) * 0x80 - 0x80);
    f32 lastC0 = *(f32*)(last + 0x20);
    f32 lastC1 = *(f32*)(last + 0x24);
    f32 lastC2 = *(f32*)(last + 0x28);
    s32 type;
    u8 flag;
    f32 tol2 = tol * tol;
    f32 thresh = lbl_1_rodata_1ABC4 * tol2;
    s32 count = *(s32*)(arg2 + 0x28);
    s32 byteOff = count * 0x60;
    rec.vt = lbl_1_data_3CF0;
    copyRec80From(&rec, last);
    rec.vt = lbl_1_data_3D14;
    *(f32*)(tmpl + 0x00) = *(f32*)(last + 0x10);
    *(f32*)(tmpl + 0x04) = *(f32*)(last + 0x14);
    *(f32*)(tmpl + 0x08) = *(f32*)(last + 0x18);
    *(f32*)(tmpl + 0x0C) = *(f32*)(last + 0x1C);
    *(f32*)(tmpl + 0x10) = lastC0;
    *(f32*)(tmpl + 0x14) = lastC1;
    *(f32*)(tmpl + 0x18) = lastC2;
    *(f32*)(tmpl + 0x1C) = *(f32*)(last + 0x2C);
    *(f32*)(tmpl + 0x20) = *(f32*)(last + 0x30);
    *(f32*)(tmpl + 0x24) = *(f32*)(last + 0x34);
    *(f32*)(tmpl + 0x28) = *(f32*)(last + 0x38);
    *(f32*)(tmpl + 0x2C) = *(f32*)(last + 0x3C);
    *(f32*)(tmpl + 0x30) = *(f32*)(last + 0x40);
    *(f32*)(tmpl + 0x34) = *(f32*)(last + 0x44);
    *(f32*)(tmpl + 0x38) = *(f32*)(last + 0x48);
    *(f32*)(tmpl + 0x3C) = *(f32*)(last + 0x4C);
    *(u8*)(tmpl + 0x40) = *(u8*)(last + 0x50);
    *(f32*)(tmpl + 0x44) = *(f32*)(last + 0x54);
    *(f32*)(tmpl + 0x48) = *(f32*)(last + 0x58);
    *(f32*)(tmpl + 0x4C) = *(f32*)(last + 0x5C);
    *(f32*)(tmpl + 0x50) = *(f32*)(last + 0x60);
    *(f32*)(tmpl + 0x54) = *(f32*)(last + 0x64);
    *(s32*)(tmpl + 0x58) = *(s32*)(last + 0x68);
    *(s32*)(tmpl + 0x5C) = *(s32*)(last + 0x6C);
    type = *(s32*)(arg2 + 0x20);
    if (type == 2) {
        flag = (*(s32*)(arg2 + 0) != *(s32*)(arg2 + 4) ||
                *(s32*)(arg2 + 0x10) != *(s32*)(arg2 + 0x14));
    } else if (type == 3) {
        s32 a0 = *(s32*)(arg2 + 0);
        s32 a1 = *(s32*)(arg2 + 4);
        s32 a2 = *(s32*)(arg2 + 8);
        s32 b0 = *(s32*)(arg2 + 0x10);
        s32 b1 = *(s32*)(arg2 + 0x14);
        s32 b2 = *(s32*)(arg2 + 0x18);
        flag = (a0 == a1 && a0 == a2) ||
               (b0 == b1 && b0 == b2) ||
               ((a0 == a1 || a0 == a2 || a1 == a2) &&
                (b0 == b1 || b0 == b2 || b1 == b2));
    } else {
        flag = 0;
    }
    while (count != 0) {
        char* cur;
        void* objA;
        void* objB;
        f32 pa[3];
        f32 pb[3];
        f32 diff[3];
        f32 dist2;
        count -= 1;
        byteOff -= 0x60;
        cur = *(char**)(arg2 + 0x2C) + byteOff;
        objA = *arg0;
        fn_1_28EE64(objA);
        fn_1_2F1DAC(pa, (char*)objA + 0x150, cur + 0x20);
        objB = *arg1_;
        fn_1_28EE64(objB);
        fn_1_2F1DAC(pb, (char*)objB + 0x150, cur + 0x30);
        diff[0] = pa[0] - pb[0];
        diff[1] = pa[1] - pb[1];
        diff[2] = pa[2] - pb[2];
        dist2 = (diff[2] * diff[2]) +
                ((diff[0] * diff[0]) + (diff[1] * diff[1]));
        if (dist2 < tol2) {
            f32 sum0 = pa[0] + pb[0];
            f32 sum1 = pa[1] + pb[1];
            f32 sum2 = pa[2] + pb[2];
            f32 len;
            f32 d0, d1, d2;
            rec.f20 = 0.5f * sum0;
            rec.f24 = 0.5f * sum1;
            rec.f28 = 0.5f * sum2;
            if (dist2 > 0.0f) {
                len = sqrtApprox(dist2);
            } else if (dist2 < 0.0f || dist2 != dist2) {
                len = __float_nan;
            } else {
                len = dist2;
            }
            rec.f54 = len;
            d0 = rec.f20 - lastC0;
            d1 = rec.f24 - lastC1;
            d2 = rec.f28 - lastC2;
            rec.f30 = *(f32*)(cur + 0x20);
            rec.f34 = *(f32*)(cur + 0x24);
            rec.f38 = *(f32*)(cur + 0x28);
            rec.f3C = *(f32*)(cur + 0x2C);
            rec.f40 = *(f32*)(cur + 0x30);
            rec.f44 = *(f32*)(cur + 0x34);
            rec.f48 = *(f32*)(cur + 0x38);
            rec.f4C = *(f32*)(cur + 0x3C);
            if ((d2 * d2) + ((d0 * d0) + (d1 * d1)) < thresh) {
                flag = 0;
            } else {
                fn_1_274AA0(arg3_,
                            *(char**)(arg3 + 8) +
                                *(s32*)(arg3 + 4) * 0x80,
                            1, &rec);
            }
        } else {
            char* lastRec = *(char**)(arg2 + 0x2C) +
                            (*(s32*)(arg2 + 0x28) * 0x60 - 0x60);
            s32 i;
            for (i = 0; i < 16; i++) {
                *(f32*)(cur + i * 4) = *(f32*)(lastRec + i * 4);
            }
            *(u8*)(cur + 0x40) = *(u8*)(lastRec + 0x40);
            for (i = 0; i < 5; i++) {
                *(f32*)(cur + 0x44 + i * 4) =
                    *(f32*)(lastRec + 0x44 + i * 4);
            }
            *(s32*)(cur + 0x58) = *(s32*)(lastRec + 0x58);
            *(s32*)(cur + 0x5C) = *(s32*)(lastRec + 0x5C);
            *(s32*)(arg2 + 0x28) = *(s32*)(arg2 + 0x28) - 1;
        }
    }
    if (flag != 0) {
        fn_1_273BD4(arg2 + 0x24,
                    *(char**)(arg2 + 0x2C) +
                        *(s32*)(arg2 + 0x28) * 0x60,
                    1, tmpl);
    }
    rec.vt = lbl_1_data_3D14;
    rec.vt = lbl_1_data_3CF0;
}

extern "C" void* fn_1_280A84(void** arg0, void* arg1_, void* arg2) {
    char* arg1 = (char*)arg1_;
    f32 local[4];
    void* obj;
    char* mesh;
    char* verts;
    s32 bestIdx;
    s32 i;
    f32 best;
    (void)arg2;
    local[0] = *(f32*)arg1;
    local[1] = *(f32*)(arg1 + 4);
    local[2] = *(f32*)(arg1 + 8);
    local[3] = *(f32*)(arg1 + 0xC);
    obj = *arg0;
    fn_1_28EE64(obj);
    fn_1_2F1E2C((char*)obj + 0x190, local);
    mesh = *(char**)((char*)obj + 0x1E0);
    verts = *(char**)(mesh + 0x18);
    bestIdx = *(s32*)(mesh + 0x14) - 1;
    best = (local[2] * *(f32*)(verts + bestIdx * 0x10 + 8)) +
           ((local[0] * *(f32*)(verts + bestIdx * 0x10)) +
            (local[1] * *(f32*)(verts + bestIdx * 0x10 + 4)));
    for (i = bestIdx - 1; i >= 0; i--) {
        char* rec = verts + i * 0x10;
        f32 val = (local[2] * *(f32*)(rec + 8)) +
                  ((local[0] * *(f32*)rec) +
                   (local[1] * *(f32*)(rec + 4)));
        if (val > best) {
            best = val;
            bestIdx = i;
        }
    }
    return verts + bestIdx * 0x10;
}

extern "C" void* fn_1_280B90(void** arg0, void* arg1_) {
    char* arg1 = (char*)arg1_;
    char* obj = (char*)*arg0;
    f32 x = *(f32*)arg1;
    f32 y = *(f32*)(arg1 + 4);
    f32 z = *(f32*)(arg1 + 8);
    s32 bestIdx = 2;
    f32 best = (z * *(f32*)(obj + 0x28)) +
               ((x * *(f32*)(obj + 0x20)) +
                (y * *(f32*)(obj + 0x24)));
    s32 i;
    for (i = 1; i >= 0; i--) {
        char* rec = obj + i * 0x10;
        f32 val = (z * *(f32*)(rec + 8)) +
                  ((x * *(f32*)rec) + (y * *(f32*)(rec + 4)));
        if (val > best) {
            best = val;
            bestIdx = i;
        }
    }
    return obj + bestIdx * 0x10;
}

extern "C" void* fn_1_280C20(void* arg0_, void* arg1, s32 arg2) {
    char* arg0 = (char*)arg0_;
    void* obj = *(void**)arg0;
    f32 local[4];
    char* rec;
    ((Slot38Fn*)(*(char**)obj))[14](local, obj, arg1);
    rec = arg0 + arg2 * 0x10;
    *(f32*)(rec + 0x10) = local[0];
    *(f32*)(rec + 0x14) = local[1];
    *(f32*)(rec + 0x18) = local[2];
    *(f32*)(rec + 0x1C) = local[3];
    return rec + 0x10;
}
