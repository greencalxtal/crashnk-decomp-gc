// Only .text 0x22E964..0x22EAC0; the neighbours live in other units.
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

extern "C" void fn_1_22E904(void* arg0_, void* arg1);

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

extern "C" void fn_1_22EAC0(void* arg0_, f32* arg1, s32 arg2);

extern "C" void fn_1_22EFD8(void** out, void* arg1);

struct DescLocal {
    s32 f0;         // +0x00
    s32 stride;     // +0x04
    s32 f8;         // +0x08
    s32 fC;         // +0x0C
    f32* buf;       // +0x10
    s32 bufStride;  // +0x14
    s32 f18;  // fn_800D84A4 clears 7 words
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

extern "C" void fn_1_22F150(void* arg0_, void* arg1, void* arg2);

extern "C" s32 fn_1_22F3B8(void* arg0_);
