// REL unit .text 0x234A24..0x235018: fn_1_234A24 is a teardown
// chain (33EA0 level with a byte-flagged fn_1_234B5C call, then
// the 33EE0/33EC4/33E84 levels); fn_1_234B0C/fn_1_234B5C mark an
// object in the registry singleton; fn_1_234BA8 registers the
// kind-2 (fn_1_234D80) and kind-5 (fn_1_234C60) event callbacks;
// the callbacks mediate between the two +0x18 sub-objects;
// fn_1_235018 forwards a computed float through slot 0x20.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern void* lbl_1_bss_60E68;
extern s32 lbl_1_bss_60EB8;
extern s32 lbl_1_bss_60ED8;
extern s32 lbl_1_rodata_1B404;
extern s32 lbl_1_rodata_1B40C;
extern float lbl_1_rodata_17AB4;
extern double lbl_1_rodata_17AB8;
extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EA0[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33EE0[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_234A24(void* arg0, s16 arg1);
void fn_1_234B0C(void* arg0);
void fn_1_234B5C(void* arg0);
void fn_1_234BA8();
void fn_1_234C60(void* arg0, u32 key);
void fn_1_234D80(void* arg0);
void fn_1_235018(void* arg0, void* unused, void* arg2);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2886FC(void* obj, void* arg, int zero);
void fn_1_288848(void* obj, void* arg);
s32 fn_1_2AAA90(void* obj, s32* a, s32* b);
void fn_1_2AB91C(void* obj, s32 result);
void fn_1_2AB914(void* obj, s32 result);
void fn_1_2963D4(s32 obj, void* callback, s32 kind);
s32 fn_1_235478(void* holder, u32 key);
s32 fn_1_235CC4(void* a, void* b);
}

extern "C" void* fn_1_234A24(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_33EA0;
        if (*(u8*)(arg0 + 0x1C) != 0) {
            fn_1_234B5C(arg0_);
        }
        *(void**)(arg0 + 0) = lbl_1_data_33EE0;
        *(void**)(arg0 + 0) = lbl_1_data_33EC4;
        *(void**)(arg0 + 0) = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0_, 1);
        if (arg0 + 8 != 0) {
            fn_1_2321F8(arg0 + 8, 0);
        }
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0x11);
        }
    }
    return arg0_;
}

extern "C" void fn_1_234B0C(void* arg0) {
    fn_1_2886FC(*(void**)(*(char**)(*(char**)lbl_1_bss_60E68 + 0x64) + 0x10), arg0, 0);
    *(u8*)((char*)arg0 + 0x1C) = 1;
}

extern "C" void fn_1_234B5C(void* arg0) {
    fn_1_288848(*(void**)(*(char**)(*(char**)lbl_1_bss_60E68 + 0x64) + 0x10), arg0);
    *(u8*)((char*)arg0 + 0x1C) = 0;
}

extern "C" void fn_1_234BA8() {
    lbl_1_bss_60ED8 = 0;
    lbl_1_bss_60EB8 = 1;
    void* holder = *(void**)(*(char**)(*(char**)lbl_1_bss_60E68 + 0x64) + 0xC);
    s32 result = fn_1_2AAA90(holder, &lbl_1_bss_60EB8, &lbl_1_bss_60ED8);
    fn_1_2AB91C(holder, result);
    fn_1_2963D4(result, (void*)fn_1_234D80, lbl_1_rodata_1B404);
    fn_1_2AB914(holder, result);
    fn_1_2963D4(result, (void*)fn_1_234C60, lbl_1_rodata_1B40C);
}

extern "C" void fn_1_234C60(void* arg0_, u32 key) {
    char* arg0 = (char*)arg0_;
    if (*(s32*)(arg0 + 8) != lbl_1_rodata_1B40C) {
        return;
    }
    char* objC = *(char**)(arg0 + 0xC);
    if (objC == 0) {
        return;
    }
    char* obj10 = *(char**)(arg0 + 0x10);
    if (obj10 == 0) {
        return;
    }
    char* varR4 = *(char**)(obj10 + 0x18);
    char* obj6 = *(char**)(objC + 0x18);
    char* obj8 = *(char**)(varR4 + 0x28);
    char* varR31 = obj6;
    if (obj8 == 0) {
        return;
    }
    char* obj7 = *(char**)(obj6 + 0x28);
    if (obj7 == 0) {
        return;
    }
    char* varR30 = obj7;
    int goBlock10 = 0;
    if (lbl_1_bss_60ED8 != *(s32*)(obj7 + 0x20)) {
        varR30 = obj8;
        if (lbl_1_bss_60ED8 == *(s32*)(obj8 + 0x20)) {
            varR31 = varR4;
            varR4 = obj6;
            goBlock10 = 1;
        }
    } else {
        goBlock10 = 1;
    }
    if (goBlock10) {
        char* obj29 = *(char**)(varR4 + 0x28);
        if (lbl_1_bss_60EB8 == *(s32*)(obj29 + 0x20)) {
            s32 buf[3];
            buf[0] = *(s32*)(arg0 + 0x14) == 1 ? 1 : 0;
            buf[1] = fn_1_235478(obj29, key);
            buf[2] = fn_1_235CC4(varR30, varR31);
            ((void (**)(void*, s32*, void*))*(void**)varR30)[0x24 / 4](varR30, buf, obj29);
        }
    }
}

extern "C" void fn_1_234D80(void* arg0_) {
    char* event = (char*)arg0_;
    if (*(s32*)(event + 8) != lbl_1_rodata_1B404) {
        return;
    }
    char* obj10 = *(char**)(event + 0x10);
    if (obj10 == 0) {
        return;
    }
    char* obj14 = *(char**)(event + 0x14);
    if (obj14 == 0) {
        return;
    }
    char* holder10 = *(char**)(obj10 + 0x18);
    char* holder31 = *(char**)(obj14 + 0x18);
    f32 local20[4];
    f32 local30[4];
    local20[0] = *(f32*)(event + 0x20);
    local20[1] = *(f32*)(event + 0x24);
    local20[2] = *(f32*)(event + 0x28);
    local20[3] = *(f32*)(event + 0x2C);
    local30[0] = *(f32*)(event + 0x30);
    local30[1] = *(f32*)(event + 0x34);
    local30[2] = *(f32*)(event + 0x38);
    local30[3] = *(f32*)(event + 0x3C);
    struct Frame {
        s32 w10;
        u8 pad14[0x54];
        u8 flag68;
        u8 pad69[3];
        void* p6C;
    };
    Frame frame;
    frame.flag68 = 1;
    frame.p6C = arg0_;
    char* objA = *(char**)(holder10 + 0x28);
    char* objB = 0;
    if (objA != 0) {
        objB = *(char**)(holder31 + 0x28);
    }
    s32 sp60;
    s32 sp64;
    if (objA != 0 && objB != 0) {
        if (objA == objB) {
            return;
        }
        if (lbl_1_bss_60EB8 != *(s32*)(objA + 0x20)) {
            return;
        }
        if (lbl_1_bss_60EB8 != *(s32*)(objB + 0x20)) {
            return;
        }
        frame.w10 = *(s32*)(*(char**)(*(char**)(event + 0xC) + 8) + 0x1D0);
        sp60 = fn_1_235478(objA, (u32)holder10);
        sp64 = fn_1_235478(objB, (u32)holder31);
        s32 ret = ((s32 (**)(void*, s32*, void*))*(void**)objB)[0x28 / 4](objB, &frame.w10,
                                                                           objA);
        if ((ret & 0xFF) == 0) {
            return;
        }
        frame.w10 = *(s32*)(*(char**)(*(char**)(event + 0xC) + 0xC) + 0x1D0);
        local30[0] *= lbl_1_rodata_17AB4;
        local30[1] *= lbl_1_rodata_17AB4;
        local30[2] *= lbl_1_rodata_17AB4;
        s32 old60 = sp60;
        s32 old64 = sp64;
        sp60 = old64;
        sp64 = old60;
        frame.flag68 = 0;
        ((void (**)(void*, s32*, void*, s32, s32, f32, f32, f32))*(void**)objA)[0x28 / 4](
            objA, &frame.w10, objB, old64, old60, local30[1], local30[0], lbl_1_rodata_17AB4);
        return;
    }
    char* var28;
    u32 singleKey;
    if (objA != 0) {
        var28 = objA;
        singleKey = (u32)holder10;
        frame.w10 = *(s32*)(*(char**)(*(char**)(event + 0xC) + 0xC) + 0x1D0);
    } else {
        objB = *(char**)(holder31 + 0x28);
        if (objB == 0) {
            return;
        }
        var28 = objB;
        singleKey = (u32)holder31;
        frame.w10 = *(s32*)(*(char**)(*(char**)(event + 0xC) + 8) + 0x1D0);
        local30[0] *= lbl_1_rodata_17AB4;
        local30[1] *= lbl_1_rodata_17AB4;
        local30[2] *= lbl_1_rodata_17AB4;
        frame.flag68 = 0;
    }
    if (lbl_1_bss_60EB8 != *(s32*)(var28 + 0x20)) {
        return;
    }
    sp60 = 0;
    sp64 = fn_1_235478(var28, singleKey);
    ((void (**)(void*, s32*))*(void**)var28)[0x2C / 4](var28, &frame.w10);
}

struct Fwd16 {
    s32 f0;
    f32 f4;
    u32 f8;
    u32 fC;
};

extern "C" void fn_1_235018(void* arg0_, void* unused, void* arg2_) {
    (void)unused;
    char* arg0 = (char*)arg0_;
    char* arg2 = (char*)arg2_;
    s32 w14 = *(s32*)(arg0 + 0x14);
    s32 w0 = *(s32*)(arg2 + 0);
    f32 f18 = *(f32*)(arg0 + 0x18);
    u32 diffBits = (u32)(w0 - w14) ^ 0x80000000u;
    f32 arg2f = *(f32*)(arg2 + 4);
    u64 dbits = ((u64)*(u32*)(arg2 + 4) << 32) | diffBits;
    f64 dval = *(f64*)&dbits;
    f32 f1v = (f32)(dval - lbl_1_rodata_17AB8) + (arg2f - f18);
    Fwd16 st;
    st.f0 = w14;
    st.f4 = f18;
    st.f8 = *(u32*)(arg2 + 4);
    st.fC = diffBits;
    ((void (**)(void*, s32, f32, Fwd16))*(void**)arg0_)[0x20 / 4](arg0_, (s32)diffBits, f1v, st);
}
