// REL unit .text 0x229D08..0x22AA6C: point-sprite emitter setup
// (fn_1_229D08), the build/emit pass over the +0x34.. entries with
// UV scatter over +0x0C and quadratic evaluation into the three
// streams (fn_1_X00229ECC), the teardown (fn_1_22A88C) and the
// slot-0x8C + fn_80058A30 forwarder (fn_1_22AA2C). Refcounted
// fields (+0x04 counter, release via fn_800590E4) follow the
// inc-new / dec-old / store pattern verified in retail.
// Names are local placeholders: only offsets, slots and call
// targets are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern char lbl_1_data_32E38[];
extern float lbl_1_rodata_179C0;
extern float lbl_1_rodata_179C4;

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
u32 fn_8004B0E8(s32 size);
void fn_800590E4(void* obj);
void* fn_8005A8B4(void* obj);
void fn_80058A30(void* obj);
void fn_800CF36C(void* obj);
void* fn_800D48C4(void* ctx);
void fn_800D6454(void* obj, s32 idx, void* buf);
void fn_800D84A4(void* desc);
void* fn_800DE390(void* ctx);
s32 fn_800AE070(void* vec, s32 format);
void* fn_8013FA4C(void* ctx);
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

static inline void* slot5CStr(void* obj, char* name) {
    return ((void* (**)(void*, char*))*(void**)obj)[0x5C / 4](obj, name);
}

extern "C" s32 fn_1_229D08(void* arg0_, void* arg1, s32 arg2, void* arg3_, f32 farg0, f32 farg1) {
    char* arg0 = (char*)arg0_;
    *(f32*)(arg0 + 0x14) = farg0;
    *(f32*)(arg0 + 0x18) = farg1;
    s32 result = 0;
    *(f32*)(arg0 + 0x1C) = lbl_1_rodata_179C0;
    refInc((RefObj*)arg3_);
    refRelease(*(RefObj**)(arg0 + 0x2C));
    *(void**)(arg0 + 0x2C) = arg3_;
    *(s32*)(arg0 + 0x0C) = arg2;
    if (*(void**)(arg0 + 8) == 0) {
        RefObj* val = (RefObj*)fn_800D48C4(fn_8005A8B4(arg0_));
        RefObj* temp = val;
        refInc(temp);
        refRelease(*(RefObj**)(arg0 + 8));
        *(void**)(arg0 + 8) = val;
        refRelease(temp);
    }
    memcpy(*(void**)(arg0 + 8), arg1, 0x28);
    if (*(void**)(arg0 + 0x30) == 0) {
        RefObj* val = (RefObj*)slot5CStr(*(void**)(arg0 + 0x2C), lbl_1_data_32E38);
        refAssign((RefObj**)(arg0 + 0x30), val);
    }
    *(s32*)(arg0 + 0x20) = 0x80;
    if (*(u32*)(arg0 + 0x24) == 0) {
        *(u32*)(arg0 + 0x24) = fn_8004B0E8(*(s32*)(arg0 + 0x20) * arg2);
    } else {
        result = *(s32*)(arg0 + 0x20) * arg2;
    }
    return result;
}

extern "C" s32 fn_1_X00229ECC(void* arg0_, s32 arg1, s32 arg2, s32* arg3, f32 farg0) {
    char* arg0 = (char*)arg0_;
    *(s32*)(arg0 + 0x38) = arg1;
    *(s32*)(arg0 + 0x34) = arg2;
    if (*(void**)(arg0 + 0x30) == 0) {
        RefObj* val = (RefObj*)slot5CStr(*(void**)(arg0 + 0x2C), lbl_1_data_32E38);
        refAssign((RefObj**)(arg0 + 0x30), val);
    }
    if (*(void**)(arg0 + 0x64) == 0) {
        s32 flags = 0;
        flags = 1;
        flags |= 4;
        flags &= (s32)~0x300;
        flags |= 0x200000;
        flags &= (s32)~0xF000;
        flags |= 0x10000;
        RefObj* val64 = (RefObj*)fn_800DE390(fn_8005A8B4(arg0_));
        RefObj* temp64 = val64;
        refInc(temp64);
        refRelease(*(RefObj**)(arg0 + 0x64));
        *(void**)(arg0 + 0x64) = val64;
        refRelease(temp64);
        RefObj* val68 = (RefObj*)fn_800DE390(fn_8005A8B4(arg0_));
        RefObj* temp68 = val68;
        refInc(temp68);
        refRelease(*(RefObj**)(arg0 + 0x68));
        *(void**)(arg0 + 0x68) = val68;
        refRelease(temp68);
        void* ext = *(void**)(arg0 + 0x30);
        ((void (**)(void*, void*, s32*, s32, s32))*(void**)ext)[0x80 / 4](ext, *(void**)(arg0 + 0x64), &flags, *(s32*)(arg0 + 0x0C), 4);
        ((void (**)(void*, void*, s32*, s32, s32))*(void**)ext)[0x80 / 4](ext, *(void**)(arg0 + 0x68), &flags, *(s32*)(arg0 + 0x0C), 4);
        refAssign((RefObj**)(*(char**)(arg0 + 0x30) + 0x18), *(RefObj**)(arg0 + 0x64));
        ((void (**)(void*, s32))*(void**)ext)[0x7C / 4](ext, *(u8*)(arg0 + 0x50) == 0);
        refAssign((RefObj**)(*(char**)(arg0 + 0x30) + 0x18), *(RefObj**)(arg0 + 0x68));
        ((void (**)(void*, s32))*(void**)ext)[0x7C / 4](ext, *(u8*)(arg0 + 0x50) == 0);
        f32 inv58 = lbl_1_rodata_179C4 / (f32)*(s32*)(arg0 + 0x58);
        f32 inv54 = lbl_1_rodata_179C4 / (f32)*(s32*)(arg0 + 0x54);
        RefObj* sp10 = 0;
        if (*(u8*)(arg0 + 0x5C) != 0) {
            void* ctx = fn_8005A8B4(arg0_);
            refRelease(sp10);
            sp10 = (RefObj*)fn_8013FA4C(ctx);
        }
        for (s32 i = 0; i < *(s32*)(arg0 + 0x0C); i++) {
            f32 uv[4];
            if (*(u8*)(arg0 + 0x5C) != 0) {
                u32 ra = ((u32 (**)(void*))*(void**)sp10)[0x54 / 4](sp10);
                uv[2] = inv54 * (f32)(ra % (u32)*(s32*)(arg0 + 0x54));
                u32 rb = ((u32 (**)(void*))*(void**)sp10)[0x54 / 4](sp10);
                uv[3] = inv58 * (f32)(rb % (u32)*(s32*)(arg0 + 0x58));
            } else {
                uv[2] = lbl_1_rodata_179C0;
                uv[3] = lbl_1_rodata_179C0;
            }
            uv[1] = uv[3] + inv58;
            uv[0] = uv[2] + inv54;
            refAssign((RefObj**)(*(char**)(arg0 + 0x30) + 0x18), *(RefObj**)(arg0 + 0x64));
            ((void (**)(void*, s32, s32, f32*))*(void**)ext)[0x9C / 4](ext, 0, i, &uv[2]);
            ((void (**)(void*, s32, s32, f32*))*(void**)ext)[0x9C / 4](ext, 1, i, &uv[0]);
            refAssign((RefObj**)(*(char**)(arg0 + 0x30) + 0x18), *(RefObj**)(arg0 + 0x68));
            ((void (**)(void*, s32, s32, f32*))*(void**)ext)[0x9C / 4](ext, 0, i, &uv[2]);
            ((void (**)(void*, s32, s32, f32*))*(void**)ext)[0x9C / 4](ext, 1, i, &uv[0]);
        }
        refRelease(sp10);
    }
    {
        s32 idx = *(s32*)(arg0 + 0x60);
        RefObj* val = *(RefObj**)(arg0 + 0x64 + idx * 4);
        refAssign((RefObj**)(arg0 + 0x28), val);
    }
    *(s32*)(arg0 + 0x60) = *(s32*)(arg0 + 0x60) == 0;
    s32 desc[8];
    fn_800D84A4(desc);
    desc[0] = 0;
    desc[1] = 0;
    void* cur28 = *(void**)(arg0 + 0x28);
    ((void (**)(void*, s32*, s32))*(void**)cur28)[0x60 / 4](cur28, desc, 1);
    ((void (**)(void*, s32*, s32))*(void**)cur28)[0x64 / 4](cur28, desc, 2);
    refAssign((RefObj**)(*(char**)(arg0 + 0x30) + 0x18), *(RefObj**)(arg0 + 0x28));
    s32 end = arg2 + arg1;
    for (s32 idx = arg2; idx < end; idx++) {
        char* tmp = (char*)((void* (**)(void*, s32))*(void**)arg0_)[0x5C / 4](arg0_, idx);
        f32 t = farg0 + *(f32*)(tmp + 0x7C);
        f32 start = *(f32*)(arg0 + 0x14);
        f32 span = *(f32*)(arg0 + 0x18) - start;
        f32 w = t - span * (f32)(s32)((t - start) / span);
        f32 vecA[3];
        {
            f32 lin0 = *(f32*)(tmp + 0x0C) * w;
            f32 quad0 = (*(f32*)(tmp + 0x18) * w) * w;
            vecA[0] = (*(f32*)(tmp + 0) + lin0) + quad0;
            f32 lin1 = *(f32*)(tmp + 0x10) * w;
            f32 quad1 = (*(f32*)(tmp + 0x1C) * w) * w;
            vecA[1] = (*(f32*)(tmp + 4) + lin1) + quad1;
            f32 lin2 = *(f32*)(tmp + 0x14) * w;
            f32 quad2 = (*(f32*)(tmp + 0x20) * w) * w;
            vecA[2] = (*(f32*)(tmp + 8) + lin2) + quad2;
        }
        void* ext = *(void**)(arg0 + 0x30);
        ((void (**)(void*, s32, f32*))*(void**)ext)[0x84 / 4](ext, idx, vecA);
        f32 vecB[4];
        {
            f32 lin0 = *(f32*)(tmp + 0x34) * w;
            f32 quad0 = (*(f32*)(tmp + 0x44) * w) * w;
            vecB[0] = (*(f32*)(tmp + 0x24) + lin0) + quad0;
            f32 lin1 = *(f32*)(tmp + 0x38) * w;
            f32 quad1 = (*(f32*)(tmp + 0x48) * w) * w;
            vecB[1] = (*(f32*)(tmp + 0x28) + lin1) + quad1;
            f32 lin2 = *(f32*)(tmp + 0x3C) * w;
            f32 quad2 = (*(f32*)(tmp + 0x4C) * w) * w;
            vecB[2] = (*(f32*)(tmp + 0x2C) + lin2) + quad2;
            f32 lin3 = *(f32*)(tmp + 0x40) * w;
            f32 quad3 = (*(f32*)(tmp + 0x50) * w) * w;
            vecB[3] = (*(f32*)(tmp + 0x30) + lin3) + quad3;
        }
        s32 packed = fn_800AE070(vecB, 1);
        ((void (**)(void*, s32, s32))*(void**)ext)[0x8C / 4](ext, idx, packed);
        f32 bufC[8];
        {
            f32 lin54 = *(f32*)(tmp + 0x5C) * w;
            f32 lin58 = *(f32*)(tmp + 0x60) * w;
            f32 lin64 = *(f32*)(tmp + 0x64) * w;
            f32 lin68 = *(f32*)(tmp + 0x68) * w;
            f32 part54 = *(f32*)(tmp + 0x54) + lin54;
            f32 part58 = *(f32*)(tmp + 0x58) + lin58;
            bufC[0] = part54 + lin64 * w;
            bufC[1] = part58 + lin68 * w;
            bufC[2] = lin64;
            bufC[3] = lin68;
            bufC[4] = lin54;
            bufC[5] = lin58;
            bufC[6] = part54;
            bufC[7] = part58;
        }
        fn_800D6454(ext, idx, bufC);
    }
    refRelease(*(RefObj**)(*(char**)(arg0 + 0x30) + 0x18));
    *(void**)(*(char**)(arg0 + 0x30) + 0x18) = 0;
    *arg3 = 0;
    return 1;
}

extern "C" void fn_1_22A88C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* ext = *(char**)(arg0 + 0x30);
    if (ext != 0) {
        void* cur = *(void**)(ext + 0x18);
        if (cur != 0 && (cur == *(void**)(arg0 + 0x64) || cur == *(void**)(arg0 + 0x68))) {
            void* cur2 = *(void**)(ext + 0x18);
            refRelease((RefObj*)cur2);
            *(void**)(ext + 0x18) = 0;
        }
    }
    if (*(void**)(arg0 + 0x2C) != 0) {
        void* owner = *(void**)(arg0 + 0x2C);
        void* got = ((void* (**)(void*))*(void**)owner)[0xE8 / 4](owner);
        if (got == *(void**)(arg0 + 0x28)) {
            ((void (**)(void*, s32))*(void**)owner)[0xE0 / 4](owner, 0);
        }
    }
    if (*(void**)(arg0 + 0x64) != 0) {
        void* obj = *(void**)(arg0 + 0x64);
        ((void (**)(void*))*(void**)obj)[0xD8 / 4](obj);
        refRelease(*(RefObj**)(arg0 + 0x64));
        *(void**)(arg0 + 0x64) = 0;
    }
    if (*(void**)(arg0 + 0x68) != 0) {
        void* obj = *(void**)(arg0 + 0x68);
        ((void (**)(void*))*(void**)obj)[0xD8 / 4](obj);
        refRelease(*(RefObj**)(arg0 + 0x68));
        *(void**)(arg0 + 0x68) = 0;
    }
    refRelease(*(RefObj**)(arg0 + 0x28));
    *(void**)(arg0 + 0x28) = 0;
    fn_800CF36C(arg0_);
}

extern "C" void fn_1_22AA2C(void* arg0) {
    ((void (**)(void*))*(void**)arg0)[0x8C / 4](arg0);
    fn_80058A30(arg0);
}
