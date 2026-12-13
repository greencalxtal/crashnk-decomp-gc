// REL unit .text 0x22E904..0x22F658: GX metric capture
// (fn_1_22E904), validated-item dispatch (fn_1_22E964), the
// one-time object-list build (fn_1_22EAC0), its two-object
// helper (fn_1_22EFD8), the clamped-quad descriptor fill
// (fn_1_22F150) and the density query (fn_1_22F3B8).
// Names are local placeholders: only offsets, slots and call
// targets are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern void* lbl_80239490;
extern void* lbl_1_bss_60B04;
extern f32 lbl_1_rodata_17A30;

extern "C" {
void GXReadPixMetric(void* a, void* b, void* c, void* d, void* e, void* f);
void fn_800590E4(void* obj);
void* fn_8005A8B4(void* obj);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_8005B9F8(void* list, void* item);
void fn_800A66FC(void* out);
void fn_800D84A4(void* desc);
void* fn_1_22E044(void* ctx);
void* fn_1_22E344(void* ctx);
void* fn_8008ABC0(void* ctx);
void* fn_8008AFB0(void* ctx);
void* fn_8008C8E0(void* ctx);
void* fn_8008CC54(void* ctx);
void* fn_8009001C(void* ctx);
void* fn_800924F0(void* ctx);
void* fn_80093924(void* ctx);
void* fn_80094BD8(void* ctx);
void* fn_800DE390(void* ctx);
void fn_1_22EFD8(void** out, void* arg1);
void fn_1_22F150(void* arg0, void* arg1, void* arg2);
}

struct RefObj {
    void* vt;   // +0x00
    s32 refs;   // +0x04
};

static inline void refInc(RefObj* p) {
    if (p != 0) {
        p->refs++;
    }
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void refAssign(RefObj** slot, RefObj* val) {
    refInc(val);
    refRelease(*slot);
    *slot = val;
}

extern "C" void fn_1_22E904(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    ((void (**)(void*))*(void**)arg1)[0x2AC / 4](arg1);
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    GXReadPixMetric(&sp1C, &sp18, &sp14, &sp10, &spC, &sp8);
    *(s32*)(arg0 + 0x0C) = sp18;
}

extern "C" void fn_1_22E964(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* list = *(char**)(arg0 + 0x0C);
    RefObj* spC = *(RefObj**)(*(char**)(list + 0x10) + (*(s32*)(list + 8) - 5) * 4);
    refInc(spC);
    void* var29 = spC;
    if (!(var29 != 0 && fn_8005A5AC(var29, lbl_80239490) != 0)) {
        var29 = 0;
    }
    RefObj* sp8 = (RefObj*)var29;
    refInc(sp8);
    if (sp8 != 0) {
        fn_1_22F150(arg0_, arg1, sp8);
    }
    for (s32 i = 0; i < *(s32*)(*(char**)(arg0 + 0x0C) + 8); i++) {
        void* item = *(void**)(*(char**)(*(char**)(arg0 + 0x0C) + 0x10) + i * 4);
        ((void (**)(void*, void*))*(void**)item)[0x54 / 4](item, arg1);
    }
    *(u8*)(arg0 + 0x11) = 1;
    refRelease(sp8);
    refRelease(spC);
}

extern "C" void fn_1_22EAC0(void* arg0_, f32* arg1, s32 arg2) {
    char* arg0 = (char*)arg0_;
    *(s32*)(arg0 + 0x20) = arg2;
    *(f32*)(arg0 + 0x14) = arg1[0];
    *(f32*)(arg0 + 0x18) = arg1[1];
    *(f32*)(arg0 + 0x1C) = arg1[2];
    if (*(s32*)(*(char**)(arg0 + 0x0C) + 8) == 0) {
        void* list = *(void**)(arg0 + 0x0C);
        RefObj* obj3C = (RefObj*)fn_1_22E344(fn_8005A8B4(arg0_));
        fn_8005B9F8(list, obj3C);
        RefObj* obj38 = (RefObj*)fn_8008ABC0(fn_8005A8B4(arg0_));
        f32 vec40[4];
        vec40[0] = lbl_1_rodata_17A30;
        vec40[1] = lbl_1_rodata_17A30;
        vec40[2] = lbl_1_rodata_17A30;
        vec40[3] = lbl_1_rodata_17A30;
        ((void (**)(void*, f32*, f32*))*(void**)obj38)[0x74 / 4](obj38, vec40, &lbl_1_rodata_17A30);
        fn_8005B9F8(list, obj38);
        RefObj* obj34 = (RefObj*)fn_8008C8E0(fn_8005A8B4(arg0_));
        ((void (**)(void*, s32))*(void**)obj34)[0x74 / 4](obj34, 1);
        fn_8005B9F8(list, obj34);
        RefObj* obj30 = (RefObj*)fn_8008AFB0(fn_8005A8B4(arg0_));
        RefObj* obj2C = (RefObj*)fn_8008CC54(fn_8005A8B4(arg0_));
        ((void (**)(void*, s32, s32, s32, s32))*(void**)obj30)[0x74 / 4](obj30, 0, 0, 0, 0);
        ((void (**)(void*, s32))*(void**)obj2C)[0x74 / 4](obj2C, 0);
        fn_8005B9F8(list, obj30);
        fn_8005B9F8(list, obj2C);
        RefObj* obj28 = (RefObj*)fn_800924F0(fn_8005A8B4(arg0_));
        ((void (**)(void*, s32))*(void**)obj28)[0x74 / 4](obj28, 0);
        fn_8005B9F8(list, obj28);
        RefObj* obj24 = (RefObj*)fn_80093924(fn_8005A8B4(arg0_));
        RefObj* obj20 = (RefObj*)fn_80094BD8(fn_8005A8B4(arg0_));
        fn_800A66FC((char*)obj24 + 0x0C);
        fn_800A66FC((char*)obj20 + 0x0C);
        fn_8005B9F8(list, obj24);
        fn_8005B9F8(list, obj20);
        void* v8 = 0;
        fn_1_22EFD8(&v8, arg0_);
        RefObj* obj1C = (RefObj*)v8;
        refInc((RefObj*)v8);
        refRelease((RefObj*)v8);
        fn_8005B9F8(list, obj1C);
        RefObj* obj18 = (RefObj*)fn_8008AFB0(fn_8005A8B4(arg0_));
        RefObj* obj14 = (RefObj*)fn_8008CC54(fn_8005A8B4(arg0_));
        ((void (**)(void*, s32, s32, s32, s32))*(void**)obj18)[0x74 / 4](obj18, 1, 1, 1, 1);
        ((void (**)(void*, s32))*(void**)obj14)[0x74 / 4](obj14, 1);
        fn_8005B9F8(list, obj18);
        fn_8005B9F8(list, obj14);
        RefObj* obj10 = (RefObj*)fn_8008C8E0(fn_8005A8B4(arg0_));
        ((void (**)(void*, s32))*(void**)obj34)[0x74 / 4](obj34, 1);
        fn_8005B9F8(list, obj10);
        RefObj* objC = (RefObj*)fn_1_22E044(fn_8005A8B4(arg0_));
        fn_8005B9F8(list, objC);
        refRelease(objC);
        refRelease(obj10);
        refRelease(obj14);
        refRelease(obj18);
        refRelease(obj1C);
        refRelease(obj20);
        refRelease(obj24);
        refRelease(obj28);
        refRelease(obj2C);
        refRelease(obj30);
        refRelease(obj34);
        refRelease(obj38);
        refRelease(obj3C);
    }
    *(u8*)(arg0 + 0x10) = 1;
    *(u8*)(arg0 + 0x12) = 0;
}

extern "C" void fn_1_22EFD8(void** out, void* arg1) {
    s32 flag = 1;
    RefObj* spC = (RefObj*)fn_800DE390(fn_8005A8B4(arg1));
    ((void (**)(void*, s32*, s32, s32, s32))*(void**)spC)[0x54 / 4](spC, &flag, 4, 0, 0);
    RefObj* sp8 = (RefObj*)fn_8009001C(fn_8005A8B4(arg1));
    refAssign((RefObj**)((char*)sp8 + 0x0C), spC);
    ((void (**)(void*, s32, s32, s32))*(void**)sp8)[0x90 / 4](sp8, 4, 1, 0);
    ((void (**)(void*, s32, s32))*(void**)sp8)[0x94 / 4](sp8, 0, 4);
    *out = sp8;
    refInc(*(RefObj**)out);
    refRelease(sp8);
    refRelease(spC);
}

struct DescLocal {
    s32 f0;         // +0x00
    s32 stride;     // +0x04
    s32 f8;         // +0x08
    s32 fC;         // +0x0C
    f32* buf;       // +0x10
    s32 bufStride;  // +0x14
};

static inline f32 clampUnit(f32 v) {
    f32 r = 1.0f;
    if (v < 1.0f) {
        r = v;
    }
    if (r > -1.0f) {
        return r;
    }
    return -1.0f;
}

extern "C" void fn_1_22F150(void* arg0_, void* arg1, void* arg2) {
    char* arg0 = (char*)arg0_;
    void* temp31 = *(void**)((char*)arg2 + 0x0C);
    DescLocal desc;
    fn_800D84A4(&desc);
    desc.stride = 0;
    desc.f0 = 0;
    desc.f8 = 0;
    desc.fC = 4;
    ((void (**)(void*, DescLocal*, s32, s32))*(void**)temp31)[0x60 / 4](temp31, &desc, 1, 0);
    s32 spC;
    s32 sp8;
    s32 bcRet = ((s32 (**)(void*))*(void**)arg1)[0xBC / 4](arg1);
    ((void (**)(void*, s32, s32*, s32*))*(void**)arg1)[0xC8 / 4](arg1, bcRet, &spC, &sp8);
    s32 r0 = *(s32*)(arg0 + 0x20);
    f32 cx = *(f32*)(arg0 + 0x14);
    f32 cy = *(f32*)(arg0 + 0x18);
    f32 halfW = (2.0f * (f32)r0) / (f32)spC;
    f32 x0 = cx - halfW;
    f32 x1 = cx + halfW;
    f32 halfH = (2.0f * (f32)r0) / (f32)sp8;
    f32 y0 = cy - halfH;
    f32 y1 = cy + halfH;
    f32 cx0 = clampUnit(x0);
    f32 cx1 = clampUnit(x1);
    f32 cy0 = clampUnit(y0);
    f32 cy1 = clampUnit(y1);
    f32* buf = desc.buf;
    s32 stride = desc.bufStride;
    buf[0] = cx0;
    buf[1] = cy0;
    buf[2] = 0.999f;
    *(f32*)((char*)buf + stride + 0) = cx1;
    *(f32*)((char*)buf + stride + 4) = cy0;
    *(f32*)((char*)buf + stride + 8) = 0.999f;
    *(f32*)((char*)buf + stride * 2 + 0) = cx0;
    *(f32*)((char*)buf + stride * 2 + 4) = cy1;
    *(f32*)((char*)buf + stride * 2 + 8) = 0.999f;
    *(f32*)((char*)buf + stride * 3 + 0) = cx1;
    *(f32*)((char*)buf + stride * 3 + 4) = cy1;
    *(f32*)((char*)buf + stride * 3 + 8) = 0.999f;
    ((void (**)(void*, DescLocal*, s32, void*))*(void**)temp31)[0x64 / 4](temp31, &desc, 0, (char*)buf + stride * 3);
}

extern "C" s32 fn_1_22F3B8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* list = *(char**)(arg0 + 0x0C);
    RefObj* spC = *(RefObj**)(*(char**)(list + 0x10) + (*(s32*)(list + 8) - 1) * 4);
    refInc(spC);
    void* var30 = spC;
    if (!(var30 != 0 && fn_8005A5AC(var30, lbl_1_bss_60B04) != 0)) {
        var30 = 0;
    }
    RefObj* sp8 = (RefObj*)var30;
    refInc(sp8);
    if (sp8 != 0) {
        s32 r7 = *(s32*)(arg0 + 0x20);
        *(f32*)(arg0 + 0x24) = (f32)*(s32*)((char*)sp8 + 0x0C) / (f32)(r7 * (r7 * 4));
        refRelease(sp8);
        refRelease(spC);
        return 1;
    }
    refRelease(spC);
    return 0;
}
