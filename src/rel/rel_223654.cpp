// REL unit .text 0x223654..0x224794: config-name queries into
// +0x30..+0x64 (fn_1_223654, strcmp/sscanf conversions), the
// guarded swap callback (fn_1_224060), the global-object setup
// and teardown (fn_1_2241A4/fn_1_2243CC over the
// lbl_1_bss_5F108 fields +0x4BC/+0x4CC/+0x4DC/+0x4EC/+0x4FC),
// the colour forward (fn_1_2244E8) and the descriptor build
// (fn_1_22454C). Names are local placeholders: only offsets,
// slots and call targets are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef signed char s8;
typedef float f32;
typedef double f64;

extern char lbl_1_bss_5F108[];
extern char lbl_1_data_323A8[];
extern void* lbl_1_bss_5F018;
extern void* lbl_1_bss_5F604;
extern u8 lbl_1_bss_5F608;
extern u32 lbl_802333A8;
extern s32 lbl_1_bss_58960;
extern void* lbl_8023F728;
extern void* lbl_80242098;
extern f32 lbl_80239B10[];
extern f32 lbl_1_rodata_178E4;
extern f32 lbl_1_rodata_178E8;
extern f32 lbl_1_rodata_178EC;

extern "C" {
u8 fn_8005A5AC(void* obj, void* meta);
void fn_800590E4(void* obj);
void fn_80057B94(void* a, void* b);
void fn_8006BD54(void* block, void* header);
u32 fn_80046988(s32 size);
u32 fn_8004679C(u32 v);
void* fn_800468DC(u32 key, char* name);
f64 fn_8007CCE8(void* v);
s32 fn_8007DEFC(void* v);
void* fn_8012D5F8(s32 arg);
void __register_global_object(void* obj, void* dtor, void* node);
void fn_1_1A44F8(void);
void* fn_8004E1C0(void);
void* fn_80093924(void* ctx);
void* fn_80094BD8(void* ctx);
void* fn_800ACECC(void* ctx);
void* fn_8008C8E0(void* ctx);
void fn_800A66FC(void* out);
void fn_800288A4(void* list, s32 idx);
void fn_8005B9F8(void* list, void* item);
void fn_800D84A4(void* desc);
void* fn_80100948(void);
void fn_1_221494(void);
void fn_801361BC(void* a, void* b, void* fn, void** slot);
void fn_8011CE18(void* self, void* arg);
void fn_8011D09C(void* self);
void* fn_1_1E8B78(s32 a, s32 b);
void fn_1_1E92BC(void* obj, void* desc, s32 a, void* item, s32 b, s32 c);
void fn_1_1E92FC(void* obj, void* desc, s32 a);
void fn_1_1E933C(void* obj, s32 a);
void fn_1_2250AC(void* base, s32 stride, f32* a, f32* b);
s32 strcmp(const char* a, const char* b);
s32 sscanf(char* str, char* fmt, f32* a, f32* b, f32* c);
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

static inline void* cfgCandidate(void* arg1, char* name) {
    char* gbase = lbl_1_bss_5F108;
    if (*(s8*)(gbase + 0x510) == 0) {
        *(void**)(gbase + 0x514) = fn_8012D5F8(0);
        __register_global_object(gbase + 0x514, (void*)&fn_1_1A44F8, gbase + 0x504);
        *(u8*)(gbase + 0x510) = 1;
    }
    char* holder = *(char**)(gbase + 0x514);
    if (lbl_802333A8 == 0) {
        u32 v = fn_80046988(0x10);
        if (v != 0) {
            v = fn_8004679C(v);
        }
        lbl_802333A8 = v;
    }
    void* old = *(void**)(holder + 8);
    void* nw = fn_800468DC(lbl_802333A8, name);
    if (old != 0) {
        char* hdr = (char*)old - 8;
        s32 cnt = *(s32*)(hdr + 4) - 1;
        *(s32*)(hdr + 4) = cnt;
        if (cnt == 0) {
            fn_8006BD54(*(void**)hdr, hdr);
        }
    }
    *(void**)(holder + 8) = nw;
    void* obj = ((void* (**)(void*, void*))*(void**)arg1)[0x88 / 4](arg1, *(void**)(gbase + 0x514));
    if (obj == 0) {
        return 0;
    }
    void* cand = *(void**)((char*)obj + 0x0C);
    if (cand == 0) {
        return 0;
    }
    if (fn_8005A5AC(cand, lbl_80242098) == 0) {
        return 0;
    }
    return cand;
}

extern "C" void fn_1_223654(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_80057B94(arg0_, *(void**)((char*)arg1 + 8));
    void* cand = cfgCandidate(arg1, lbl_1_data_323A8 + 0x1C);
    if (cand != 0) {
        *(s32*)(arg0 + 0x30) = fn_8007DEFC(*(void**)((char*)cand + 8));
    }
    cand = cfgCandidate(arg1, lbl_1_data_323A8 + 0x24);
    if (cand != 0) {
        char* val = (char*)*(void**)((char*)cand + 8);
        u8 flag;
        if (strcmp(val, lbl_1_data_323A8) == 0) {
            flag = 0;
        } else if (strcmp(val, lbl_1_data_323A8 + 8) == 0) {
            flag = 1;
        } else {
            flag = fn_8007DEFC(val) != 0;
        }
        *(u8*)(arg0 + 0x3C) = flag;
    }
    cand = cfgCandidate(arg1, lbl_1_data_323A8 + 0x30);
    if (cand != 0) {
        *(f32*)(arg0 + 0x34) = (f32)fn_8007CCE8(*(void**)((char*)cand + 8));
    }
    cand = cfgCandidate(arg1, lbl_1_data_323A8 + 0x38);
    if (cand != 0) {
        *(f32*)(arg0 + 0x38) = (f32)fn_8007CCE8(*(void**)((char*)cand + 8));
    }
    cand = cfgCandidate(arg1, lbl_1_data_323A8 + 0x44);
    if (cand != 0) {
        *(f32*)(arg0 + 0x60) = (f32)fn_8007CCE8(*(void**)((char*)cand + 8));
    }
    cand = cfgCandidate(arg1, lbl_1_data_323A8 + 0x58);
    if (cand != 0) {
        *(f32*)(arg0 + 0x64) = (f32)fn_8007CCE8(*(void**)((char*)cand + 8));
    }
    cand = cfgCandidate(arg1, lbl_1_data_323A8 + 0x68);
    if (cand != 0) {
        f32 sp8;
        f32 spC;
        f32 sp10;
        char* val = (char*)*(void**)((char*)cand + 8);
        if (sscanf(val, lbl_1_data_323A8 + 0x10, &sp8, &spC, &sp10) == 3) {
            *(f32*)(arg0 + 0x40) = sp8 / lbl_1_rodata_178E4;
            *(f32*)(arg0 + 0x44) = spC / lbl_1_rodata_178E4;
            *(f32*)(arg0 + 0x48) = sp10 / lbl_1_rodata_178E4;
            *(f32*)(arg0 + 0x4C) = lbl_1_rodata_178E8;
        }
    }
}

extern "C" s32 fn_1_224060(void* arg0_, void* arg1_) {
    if (lbl_1_bss_5F608 != 0) {
        return 0;
    }
    void* var31 = arg0_;
    if (!(var31 != 0 && fn_8005A5AC(var31, lbl_8023F728) != 0)) {
        var31 = 0;
    }
    void* var30 = arg1_;
    if (!(var30 != 0 && fn_8005A5AC(var30, lbl_1_bss_5F018) != 0)) {
        var30 = 0;
    }
    ((void (**)(void*, s32, s32))*(void**)var30)[0x64 / 4](var30, 0xC, 0);
    refAssign((RefObj**)((char*)var30 + 0x68), (RefObj*)var31);
    ((void (**)(void*))*(void**)var30)[0x98 / 4](var30);
    refRelease(*(RefObj**)((char*)var30 + 0x68));
    *(void**)((char*)var30 + 0x68) = 0;
    return 0;
}

extern "C" void fn_1_2241A4(void) {
    char* gbase = lbl_1_bss_5F108;
    fn_8004E1C0();
    RefObj* sp8 = (RefObj*)fn_80100948();
    if (lbl_1_bss_5F018 == 0 || ((*(s32*)((char*)lbl_1_bss_5F018 + 0x24) & 4) == 0)) {
        fn_1_221494();
    }
    fn_801361BC(sp8, lbl_1_bss_5F018, (void*)&fn_1_224060, &lbl_1_bss_5F018);
    refRelease(sp8);
    sp8 = 0;
    void* ctx = fn_8004E1C0();
    refRelease(*(RefObj**)(gbase + 0x4BC));
    void* created = fn_80093924(ctx);
    *(void**)(gbase + 0x4BC) = created;
    fn_800A66FC((char*)created + 0x0C);
    ctx = fn_8004E1C0();
    refRelease(*(RefObj**)(gbase + 0x4CC));
    created = fn_80094BD8(ctx);
    *(void**)(gbase + 0x4CC) = created;
    fn_800A66FC((char*)created + 0x0C);
    ctx = fn_8004E1C0();
    refRelease(*(RefObj**)(gbase + 0x4FC));
    created = fn_800ACECC(ctx);
    *(void**)(gbase + 0x4FC) = created;
    *(f32*)((char*)created + 8) = lbl_80239B10[0];
    *(f32*)((char*)created + 0x0C) = lbl_80239B10[1];
    *(f32*)((char*)created + 0x10) = lbl_80239B10[2];
    *(f32*)((char*)created + 0x14) = lbl_1_rodata_178EC;
    ctx = fn_8004E1C0();
    refRelease(*(RefObj**)(gbase + 0x4DC));
    void* created4 = fn_8008C8E0(ctx);
    *(void**)(gbase + 0x4DC) = created4;
    ((void (**)(void*, s32))*(void**)created4)[0x74 / 4](created4, 0);
    refRelease(sp8);
}

extern "C" void fn_1_2243CC(void) {
    char* gbase = lbl_1_bss_5F108;
    refRelease(*(RefObj**)(gbase + 0x4EC));
    *(void**)(gbase + 0x4EC) = 0;
    refRelease(*(RefObj**)(gbase + 0x4BC));
    *(void**)(gbase + 0x4BC) = 0;
    refRelease(*(RefObj**)(gbase + 0x4CC));
    *(void**)(gbase + 0x4CC) = 0;
    refRelease(*(RefObj**)(gbase + 0x4DC));
    *(void**)(gbase + 0x4DC) = 0;
    refRelease(*(RefObj**)(gbase + 0x4FC));
    *(void**)(gbase + 0x4FC) = 0;
}

extern "C" void fn_1_2244E8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_8011D09C(arg0_);
    f32 vec[4];
    vec[0] = *(f32*)(arg0 + 0x40);
    vec[1] = *(f32*)(arg0 + 0x44);
    vec[2] = *(f32*)(arg0 + 0x48);
    vec[3] = *(f32*)(arg0 + 0x4C);
    void* obj = *(void**)(arg0 + 0x78);
    ((void (**)(void*, f32*))*(void**)obj)[0x74 / 4](obj, vec);
}

struct DescLocal {
    s32 f0;         // +0x00
    s32 stride;     // +0x04
    s32 f8;         // +0x08
    s32 fC;         // +0x0C
    f32* buf;       // +0x10
    s32 bufStride;  // +0x14
};

extern "C" void fn_1_22454C(void* arg0_, u8 arg1) {
    char* arg0 = (char*)arg0_;
    fn_8011CE18(arg0_, (void*)(s32)arg1);
    if (arg1 == 0) {
        s32 flags = 0;
        flags = 1;
        flags &= (s32)~0x300;
        flags |= 0x10000;
        flags |= 1;
        void* sp8 = fn_1_1E8B78(0, 1);
        ((void (**)(void*, s32*, s32, s32, s32))*(void**)sp8)[0x74 / 4](sp8, &flags, 4, 0, 0);
        ((void (**)(void*, s32, s32, s32))*(void**)sp8)[0x90 / 4](sp8, 4, 1, 0);
        ((void (**)(void*, s32, s32))*(void**)sp8)[0x94 / 4](sp8, 0, 4);
        char* list = *(char**)(arg0 + 0x20);
        while (*(s32*)(list + 8) != 0) {
            s32 cnt = *(s32*)(list + 8);
            void* last = *(void**)(*(char**)(list + 0x10) + (cnt - 1) * 4);
            refRelease((RefObj*)last);
            fn_800288A4(list, cnt - 1);
            *(void**)(*(char**)(list + 0x10) + *(s32*)(list + 8) * 4) = 0;
            list = *(char**)(arg0 + 0x20);
        }
        fn_8005B9F8(list, sp8);
        DescLocal desc;
        fn_800D84A4(&desc);
        desc.stride = 3;
        desc.f0 = 0;
        desc.f8 = 0;
        void* entry34 = *(void**)((char*)sp8 + lbl_1_bss_58960 * 4 + 0x34);
        desc.fC = *(s32*)((char*)entry34 + 0x0C);
        fn_1_1E92BC(sp8, &desc, 1, entry34, 0, 3);
        f32 vec10[2];
        f32 vec18[2];
        vec10[0] = lbl_1_rodata_178E8;
        vec10[1] = lbl_1_rodata_178E8;
        vec18[0] = 0.0f;
        vec18[1] = 0.0f;
        fn_1_2250AC(desc.buf, desc.bufStride, vec18, vec10);
        fn_1_1E92FC(sp8, &desc, 0);
        fn_1_1E933C(sp8, -1);
        refRelease((RefObj*)sp8);
    }
    refAssign((RefObj**)(arg0 + 0x0C), (RefObj*)lbl_1_bss_5F604);
}
