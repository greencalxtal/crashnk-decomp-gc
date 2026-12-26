// REL unit .text 0x267AA0..0x268560: fn_1_267AA0
// recursive KD-tree builder (fn_1_236CD0 buffer,
// fn_800071D4 array init, fn_1_284C00 params,
// fn_1_267E1C node init, fn_1_267F08 median split,
// fn_1_23A1C8 balancing appends, recursion);
// fn_1_267E1C node init; fn_1_267E64 params copy;
// fn_1_2680D8/fn_1_26812C element assign/construct
// (garbage byte locals); fn_1_268188 centroid +
// variance; fn_1_26836C/fn_1_268478 vector
// construct/assign from range with length throws.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_data_3616C[];
extern char lbl_1_data_3CF0[];
extern f32 lbl_1_bss_68C50[];
extern f32 lbl_1_rodata_1A878;
extern f32 lbl_1_rodata_1A880;
extern f32 lbl_1_rodata_1A5C4;
extern char lbl_1_rodata_1A888[];
extern char lbl_1_rodata_1A89C[];
extern char lbl_1_rodata_1A824[];
extern "C" {
void fn_1_231E0C(void);
void fn_1_2493CC(void);
void fn_1_2493EC(void);
void fn_1_2588C4(void);
u32 strlen(const char* s);
void strcpy(char* dst, const char* src);
void* memcpy(void* dst, const void* src, u32 n);
void* fn_1_267AA0(void* arg0, void* arg1, void* arg2, void* arg3);
void* fn_1_267E1C(void* node, void* params);
void fn_1_267E64(void* dst, void* src);
void fn_1_267F08(void* arg0, void* points, void* list, void* outA,
                 void* outB);
void* fn_1_2680D8(void* dst, void* src);
void* fn_1_26812C(void* dst, void* src);
void fn_1_268188(void* x0, void* points, void* list, f32* outSum,
                 f32* outVar, f32 f1, f32 f2);
void fn_1_26836C(void* dst, u16* begin, u16* end, u8* byte);
void fn_1_268478(void* dst, u16* begin, u16* end, u8* byte);
void* fn_1_236CD0(s32 size, int align);
void* fn_1_236D64(u32 size, int align);
void fn_1_236D24(void* ptr);
void* fn_80006D70(u32 size);
void fn_80006EF0(void* base, void* ctor, void* dtor, s32 zero);
void* fn_800071D4(void* base, void* ctor, void* dtor, s32 size, s32 count);
void fn_800081C4(const char* str, void** exc, void* fn);
void fn_1_258AA8(void** out, void* buf);
void fn_1_284C00(void* params, void* arg1, void* buf, s32 ntri);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1F24(f32* out, void* a, void* b);
}

struct Vec3 {
    s32 f0;
    s32 count;
    u32 data;
};

extern "C" void fn_1_267E64(void* dst_, void* src_) {
    char* dst = (char*)dst_;
    char* src = (char*)src_;
    *(void**)(dst + 0) = lbl_1_data_3CF0;
    *(s32*)(dst + 4) = *(s32*)(src + 4);
    *(void**)(dst + 0) = lbl_1_data_3616C;
    for (s32 o = 0x10; o <= 0x4C; o += 4) {
        *(f32*)(dst + o) = *(f32*)(src + o);
    }
}

extern "C" void* fn_1_267E1C(void* node_, void* params) {
    char* node = (char*)node_;
    *(s32*)(node + 0) = 0;
    *(s32*)(node + 4) = 0;
    fn_1_267E64(node + 0x10, params);
    *(s32*)(node + 0x70) = 0;
    return node_;
}

extern "C" void fn_1_26836C(void* dst_, u16* begin, u16* end,
                            u8* byte) {
    (void)byte;
    char* dst = (char*)dst_;
    s32 count = (s32)(end - begin);
    *(s32*)(dst + 0) = count;
    *(s32*)(dst + 4) = count;
    if ((u32)count > 0x7FFFFFFF) {
        void* exc[2];
        exc[0] = lbl_1_data_35578;
        exc[0] = lbl_1_data_35568;
        fn_1_258AA8(&exc[1], fn_80006D70(strlen(lbl_1_rodata_1A888) + 1));
        strcpy((char*)exc[1], lbl_1_rodata_1A888);
        exc[0] = lbl_1_data_35558;
        fn_800081C4(lbl_1_rodata_1A824, exc, (void*)&fn_1_2588C4);
    }
    if (count != 0) {
        *(void**)(dst + 8) = fn_1_236CD0(count * 2, 0xE);
        memcpy(*(void**)(dst + 8), begin, count * 2);
    }
}

extern "C" void fn_1_268478(void* dst_, u16* begin, u16* end,
                            u8* byte) {
    (void)byte;
    char* dst = (char*)dst_;
    s32 count = (s32)(end - begin);
    if ((u32)count > *(u32*)(dst + 0)) {
        if ((u32)count > 0x7FFFFFFF) {
            void* exc[2];
            exc[0] = lbl_1_data_35578;
            exc[0] = lbl_1_data_35568;
            fn_1_258AA8(&exc[1],
                        fn_80006D70(strlen(lbl_1_rodata_1A89C) + 1));
            strcpy((char*)exc[1], lbl_1_rodata_1A89C);
            exc[0] = lbl_1_data_35558;
            fn_800081C4(lbl_1_rodata_1A824, exc, (void*)&fn_1_2588C4);
        }
        *(s32*)(dst + 4) = 0;
        if (*(void**)(dst + 8) != 0) {
            fn_1_236D24(*(void**)(dst + 8));
            *(void**)(dst + 8) = 0;
            *(u32*)(dst + 0) = 0;
        }
        *(void**)(dst + 8) = fn_1_236CD0(count * 2, 0xE);
        *(u32*)(dst + 0) = (u32)count;
    }
    memcpy(*(void**)(dst + 8), begin, count * 2);
    *(s32*)(dst + 4) = count;
}

extern "C" void* fn_1_2680D8(void* dst, void* src_) {
    if (dst != src_) {
        char* src = (char*)src_;
        u8 sp8;
        u8 spC = sp8;
        fn_1_268478(dst, *(u16**)(src + 8),
                    *(u16**)(src + 8) + *(s32*)(src + 4), &spC);
    }
    return dst;
}

extern "C" void* fn_1_26812C(void* dst_, void* src_) {
    char* dst = (char*)dst_;
    char* src = (char*)src_;
    *(s32*)(dst + 0) = 0;
    *(s32*)(dst + 4) = 0;
    *(s32*)(dst + 8) = 0;
    u8 sp8;
    u8 spC = sp8;
    fn_1_26836C(dst_, *(u16**)(src + 8),
               *(u16**)(src + 8) + *(s32*)(src + 4), &spC);
    return dst_;
}

extern "C" void fn_1_268188(void* x0, void* points_, void* list_,
                            f32* outSum, f32* outVar, f32 f1, f32 f2) {
    (void)x0;
    (void)f1;
    char* points = (char*)points_;
    char* list = (char*)list_;
    s32 count = *(s32*)(list + 4);
    u32* data = *(u32**)(list + 8);
    outSum[0] = lbl_1_bss_68C50[0];
    outSum[1] = lbl_1_bss_68C50[1];
    outSum[2] = lbl_1_bss_68C50[2];
    outSum[3] = lbl_1_bss_68C50[3];
    f32 var3 = lbl_1_bss_68C50[0];
    f32 var0 = lbl_1_bss_68C50[1];
    f32 var1 = lbl_1_bss_68C50[2];
    outVar[0] = lbl_1_bss_68C50[0];
    outVar[1] = lbl_1_bss_68C50[1];
    outVar[2] = lbl_1_bss_68C50[2];
    outVar[3] = lbl_1_bss_68C50[3];
    f32 third = lbl_1_rodata_1A878;
    if (count > 0) {
        u32* p = data;
        s32 ctr = count;
        do {
            u16* item = (u16*)*p;
            p++;
            char* p0 = points + item[0] * 16;
            char* p1 = points + item[1] * 16;
            char* p2 = points + item[2] * 16;
            f32 sx = *(f32*)(p0 + 0) + *(f32*)(p1 + 0);
            f32 sy = *(f32*)(p0 + 4) + *(f32*)(p1 + 4);
            f32 sz = *(f32*)(p0 + 8) + *(f32*)(p1 + 8);
            f32 cx = third * (sx + *(f32*)(p2 + 0));
            f32 cy = third * (sy + *(f32*)(p2 + 4));
            f32 cz = third * (sz + *(f32*)(p2 + 8));
            f32 loc10 = sx;
            f32 loc14 = sy;
            f32 loc18 = sz;
            (void)loc10;
            (void)loc14;
            (void)loc18;
            outSum[0] += cx;
            outSum[1] += cy;
            outSum[2] += cz;
            var3 += cx * cx;
            var0 += cy * cy;
            var1 += cz * cz;
            ctr -= 1;
        } while (ctr != 0);
    }
    f32 inv = 1.0f / (f32)(u32)count;
    outSum[0] *= inv;
    outSum[1] *= inv;
    outSum[2] *= inv;
    f32 inv2 = 1.0f / (f32)(u32)count;
    outVar[0] = (var3 * inv2) - (outSum[0] * outSum[0]);
    outVar[1] = (var0 * inv2) - (outSum[1] * outSum[1]);
    outVar[2] = (var1 * inv2) - (outSum[2] * outSum[2]);
    outVar[3] = f2;
}

extern "C" void fn_1_267F08(void* arg0, void* points_, void* list_,
                            void* outA_, void* outB_) {
    char* points = (char*)points_;
    char* list = (char*)list_;
    struct Vec3* outA = (struct Vec3*)outA_;
    struct Vec3* outB = (struct Vec3*)outB_;
    f32 sum[4];
    f32 varr[4];
    f32 padf1;
    f32 padf2;
    fn_1_268188(arg0, points_, list_, sum, varr, padf1, padf2);
    s32 axis;
    if (varr[0] > varr[1] && varr[0] > varr[2]) {
        axis = 0;
    } else if (varr[1] > varr[0] && varr[1] > varr[2]) {
        axis = 1;
    } else {
        axis = 2;
    }
    f32 ambient;
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(list + 4)) {
        u16* item = (u16*)(*(u32*)(list + 8) + off);
        void* itemLocal = item;
        char* p0 = points + item[0] * 16;
        char* p1 = points + item[1] * 16;
        char* p2 = points + item[2] * 16;
        f32 sx = *(f32*)(p0 + 0) + *(f32*)(p1 + 0);
        f32 sy = *(f32*)(p0 + 4) + *(f32*)(p1 + 4);
        f32 sz = *(f32*)(p0 + 8) + *(f32*)(p1 + 8);
        f32 cent[4];
        cent[0] = lbl_1_rodata_1A878 * (sx + *(f32*)(p2 + 0));
        cent[1] = lbl_1_rodata_1A878 * (sy + *(f32*)(p2 + 4));
        cent[2] = lbl_1_rodata_1A878 * (sz + *(f32*)(p2 + 8));
        cent[3] = ambient;
        f32 loc20 = sx;
        f32 loc24 = sy;
        f32 loc28 = sz;
        (void)loc20;
        (void)loc24;
        (void)loc28;
        if (cent[axis] < sum[axis]) {
            fn_1_23A1C8(outB,
                        (void*)(outB->data + outB->count * 4), 1,
                        &itemLocal);
        } else {
            fn_1_23A1C8(outA,
                        (void*)(outA->data + outA->count * 4), 1,
                        &itemLocal);
        }
        off += 4;
        i += 1;
    }
}

extern "C" void* fn_1_267AA0(void* arg0, void* arg1, void* arg2_,
                             void* arg3_) {
    char* arg2 = (char*)arg2_;
    char* arg3 = (char*)arg3_;
    s32 count = *(s32*)(arg2 + 4);
    if (count == 0) {
        return 0;
    }
    char params[0x50];
    *(void**)(params + 0) = lbl_1_data_3CF0;
    *(void**)(params + 0) = lbl_1_data_3616C;
    void* buf = fn_1_236CD0(count * 6 + 0x10, 0x12);
    if (buf != 0) {
        buf = fn_800071D4(buf, (void*)&fn_1_2493EC, (void*)&fn_1_231E0C,
                          6, count);
    }
    {
        u16* dst = (u16*)buf;
        s32 off = 0;
        s32 i = 0;
        while (i < *(s32*)(arg2 + 4)) {
            u16* item = (u16*)*(u32*)(*(u32*)(arg2 + 8) + off);
            dst[0] = item[0];
            dst[1] = item[1];
            dst[2] = item[2];
            dst += 3;
            off += 4;
            i += 1;
        }
    }
    fn_1_284C00(params, arg1, buf, *(s32*)(arg2 + 4));
    fn_80006EF0(buf, (void*)&fn_1_231E0C, (void*)&fn_1_2493CC, 0);
    void* node_ = fn_1_236D64(0xC0, 0x13);
    char* node = (char*)node_;
    if (node != 0) {
        fn_1_267E1C(node_, params);
    }
    *(void**)(params + 0) = lbl_1_data_3616C;
    *(void**)(params + 0) = lbl_1_data_3CF0;
    if (arg3 != 0) {
        f32 local30[16];
        fn_1_2F1884(local30, arg3 + 0x30);
        f32 local70[12];
        fn_1_2F1F24(local70, local30, node + 0x30);
        for (s32 i = 0; i < 12; i++) {
            *(f32*)(node + 0x80 + i * 4) = local70[i];
        }
    } else {
        for (s32 i = 0; i < 12; i++) {
            *(f32*)(node + 0x80 + i * 4) = *(f32*)(node + 0x30 + i * 4);
        }
    }
    if (*(s32*)(arg2 + 4) == 1) {
        *(s32*)(node + 0x70) = *(s32*)*(u32**)(arg2 + 8);
        return node_;
    }
    struct Vec3 list10;
    struct Vec3 list1C;
    list10.f0 = 0;
    list10.count = 0;
    list10.data = 0;
    list1C.f0 = 0;
    list1C.count = 0;
    list1C.data = 0;
    fn_1_267F08(arg0, arg1, arg2_, &list10, &list1C);
    if (list10.count == 0) {
        fn_1_23A1C8(&list10,
                    (void*)(list10.data + list10.count * 4), 1,
                    (void*)(list1C.data + (list1C.count - 1) * 4));
        list1C.count -= 1;
    }
    if (list1C.count == 0) {
        fn_1_23A1C8(&list1C,
                    (void*)(list1C.data + list1C.count * 4), 1,
                    (void*)(list10.data + (list10.count - 1) * 4));
        list10.count -= 1;
    }
    *(void**)(node + 0) = fn_1_267AA0(arg0, arg1, &list1C, node_);
    *(void**)(node + 4) = fn_1_267AA0(arg0, arg1, &list10, node_);
    if (list10.data != 0) {
        fn_1_236D24((void*)list10.data);
    }
    if (list1C.data != 0) {
        fn_1_236D24((void*)list1C.data);
    }
    return node_;
}
