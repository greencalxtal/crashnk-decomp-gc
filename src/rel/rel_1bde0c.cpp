// REL unit .text 0x1BDE0C..0x1BF900 (GUI focus navigation):
//   fn_1_1BDE0C/fn_1_1BE8A0: bit tests against fn_1_1B1AA0(holder).
//   fn_1_1BDE4C: state switch on fn_80148DA4(arg0) with
//     fn_1_1A32AC probes and fn_8014F1B4 events {2,0,*80242864}.
//   fn_1_1BDF74: per-slot fn_1_1BDFF4 dispatch (b8C slots or +0x68).
//   fn_1_1BDFF4: clone-copy transform: copies the var+0x28 (0x5C)
//     and var+0x2C (0x4C) templates, adds arg1 template offsets,
//     draws via fn_1_1BC5B4/fn_1_1BC8E4; the arg1+0x28 path also
//     measures text (fn_1_F765C/fn_1_1BAB18/fn_80147CD8) and adjusts
//     by the (flag&7 / (flags>>4)&7) alignment floats, skipping the
//     draw (and the frees) when the box exceeds 500x400.
//   fn_1_1BE694/fn_1_1BE780: install/remove current screen.
//   fn_1_1BE7C0: slot install with fn_1_1A1E28 bracketing.
//   fn_1_1BE8E4: refresh all four slots (slot 0x58 gate,
//     fn_801486D8 validity, fn_1_1BFCA8 replacement) or the
//     single-slot scroll computation (fn_1_1C014C/fn_1_1C02C0).
//   fn_1_1BEBA4: directional focus move (spatial search over the
//     +0x30 list when b64 set, else index step via fn_1_1BFCA8 and
//     the f34/f38/f40/f44 scroll window), pre_race/mode-gated
//     fn_1_1_1031B8 "ui:move" events.
//   fn_1_1BF8B8: slot 0x6C dispatch vs fn_80142B78 fallback.
//
// Call arguments checked per call site against retail asm:
// fn_1_1BDDB4-style refs take the stack object; fn_8014F1B4's
// callee reads only (obj, ev); fn_1_1BC5B4/fn_1_1BC8E4 are
// three-argument; fn_1_1BAB18(list, 0x200) two-argument.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// scheduling/register allocation differs (W8 rel-gui).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_43CDC;
extern u32 lbl_1_bss_4AB7C;
extern void* lbl_1_bss_4FD8C;
extern u32 lbl_1_bss_C50C;
extern s32 lbl_80242864;
extern f32 lbl_1_rodata_170F0;
extern f32 lbl_1_rodata_170F4;
extern f32 lbl_1_rodata_170F8;
extern f32 lbl_1_rodata_17100;
extern f32 lbl_1_rodata_17110;
extern f32 lbl_1_rodata_17114;
extern char lbl_1_data_25670[];
extern char lbl_1_data_2567C[];
void fn_800590E4(void* p);
void* memcpy(void* dst, const void* src, int n);
s32 strcmp(const char* a, const char* b);
u32 fn_1_1B1AA0(void* holder);
void* fn_80148DA4(void* obj);
void fn_1_1A32AC(void* a, void* b);
u8 fn_1_1B06CC(void* a, void* b);
void* fn_1_1A23AC();
void* fn_1_1B8E40(s32 size);
void fn_1_1B8EB8(void* p);
void fn_1_1BC5B4(void* widget, void* screen, u8 mode);
void fn_1_1BC8E4(void* widget, void* screen, u8 mode);
void* fn_1_F765C(void* a);
char* fn_1_1BAB18(void* a, s32 b);
void fn_1_1E5148(void* a, void* b, f32* out1, f32* out2);
f32 fn_80147CD8(void* a, void* b);
void fn_8014F1B4(void* obj, void* ev, void* a, s32 b, void* data);
void fn_1_1B8E20(void* p);
void fn_1_1C7A6C(void* a);
void fn_1_1C7ACC(void* a);
void fn_1_1CAB38(void* a, void* b);
void fn_1_1CAB88(void* a);
s32 fn_1_1A1FD8();
void fn_1_1A1E28(s32 a);
u8 fn_801486D8(void* a);
void* fn_1_1BFCA8(void* a, s32 idx, s32 b, s32 dir, s32 excl);
s32 fn_1_1C014C(void* a, void* b);
void fn_1_1C02C0(void* a, void* b, s32 c);
void fn_1_1031B8(void* ctx, void* name, s32 a, s32 b, s32 c, f32 x, f32 y);
u8 fn_1_3BAC8(u32 a);
void fn_80142B78(void* a, void* msg);
void fn_1_1BDFF4(void* arg0, void* arg1, s32 arg2);
s32 fn_1_1BE7C0(void* arg0, s32 arg1, void* arg2);
}

static inline void refAdd(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs + 1;
    }
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline s32 W32(void* p, s32 off) { return *(s32*)((char*)p + off); }
static inline void* WPtr(void* p, s32 off) { return *(void**)((char*)p + off); }
static inline f32 WF(void* p, s32 off) { return *(f32*)((char*)p + off); }
static inline void setW(void* p, s32 off, s32 v) { *(s32*)((char*)p + off) = v; }

static inline s32 notPreRace25670() {
    s32 flag = 1;
    u32 v = lbl_1_bss_C50C;
    if ((v != 0) && (fn_1_3BAC8(v) != 0) && (strcmp((char*)v + 0x630, lbl_1_data_25670) == 0)) {
        flag = 0;
    }
    return flag;
}

extern "C" s32 fn_1_1BDE0C(void* holder, s32 idx) {
    return ((1 << idx) & (s32)fn_1_1B1AA0(holder)) == 0;
}

extern "C" void fn_1_1BDE4C(void* arg0) {
    void* temp = fn_80148DA4(arg0);
    switch (W32(temp, 0x24)) {
    case 0:
        fn_1_1A32AC((char*)*(void**)((char*)WPtr(temp, 0x18) + 0x5C) + 0x18, WPtr(temp, 0x44));
        return;
    case 1: {
        void* t31 = WPtr(temp, 0x10);
        if (*(u8*)((char*)t31 + 0x24) == 0) {
            fn_1_1A32AC((char*)*(void**)((char*)WPtr(temp, 0x18) + 0x5C) + 0x18, WPtr(temp, 0x44));
            if (*(u8*)((char*)temp + 0x6E) != 0) {
                *(u8*)((char*)temp + 0x6D) = 1;
            }
            *(u8*)((char*)t31 + 0x24) = 1;
            s32 ev[3];
            ev[0] = 2;
            ev[1] = 0;
            ev[2] = lbl_80242864;
            fn_8014F1B4(t31, ev, 0, 0, 0);
            return;
        }
        if (*(u8*)((char*)temp + 0x6C) == 0) {
            fn_1_1A32AC((char*)*(void**)((char*)WPtr(temp, 0x18) + 0x5C) + 0x24, WPtr(temp, 0x48));
            *(u8*)((char*)temp + 0x6D) = 0;
            *(u8*)((char*)t31 + 0x24) = 0;
            s32 ev[3];
            ev[0] = 2;
            ev[1] = 0;
            ev[2] = lbl_80242864;
            fn_8014F1B4(t31, ev, &lbl_80242864, 2, 0);
        }
        return;
    }
    }
}

extern "C" void fn_1_1BDF74(void* arg0) {
    if (*(u8*)((char*)arg0 + 0x8C) != 0) {
        for (s32 i = 0; i < 4; i++) {
            fn_1_1BDFF4(arg0, WPtr(arg0, 0x6C + i * 4), i);
        }
        return;
    }
    if (WPtr(arg0, 0x68) != 0) {
        fn_1_1BDFF4(arg0, WPtr(arg0, 0x68), 0);
    }
}

extern "C" void fn_1_1BDFF4(void* arg0, void* arg1, s32 arg2) {
    void* var31 = 0;
    if ((arg2 >= 0) && ((u32)arg2 < 4U)) {
        var31 = WPtr(arg0, 0x7C + arg2 * 4);
    }
    if (var31 == 0) {
        return;
    }
    if (arg1 == 0) {
        *(u8*)((char*)var31 + 0x24) = 0;
        return;
    }
    {
        u8 ok = 0;
        if ((WPtr(arg0, 0x58) == 0) || (fn_1_1B06CC(WPtr(arg0, 0x58), fn_1_1A23AC()) != 0)) {
            ok = 1;
        }
        if (ok == 0) {
            *(u8*)((char*)var31 + 0x24) = 0;
            return;
        }
    }
    *(u8*)((char*)var31 + 0x24) = 1;
    if (WPtr(arg1, 0x2C) != 0) {
        char* dst5C = (char*)fn_1_1B8E40(0x5C);
        char* dst4C = (char*)fn_1_1B8E40(0x4C);
        char* src28 = (char*)WPtr(var31, 0x28);
        if (src28 != 0) {
            memcpy(dst5C + 4, src28 + 4, 0x55);
            void* t = WPtr(arg1, 0x2C);
            *(f32*)(dst5C + 0x2C) = *(f32*)(dst5C + 0x2C) + WF(t, 0x24);
            *(f32*)(dst5C + 0x30) = *(f32*)(dst5C + 0x30) + WF(t, 0x28);
            fn_1_1BC5B4(dst5C, WPtr(var31, 0x14), 0);
        }
        char* src2C = (char*)WPtr(var31, 0x2C);
        if (src2C != 0) {
            memcpy(dst4C + 4, src2C + 4, 0x45);
            void* t = WPtr(arg1, 0x2C);
            *(f32*)(dst4C + 0x24) = *(f32*)(dst4C + 0x24) + WF(t, 0x24);
            *(f32*)(dst4C + 0x28) = *(f32*)(dst4C + 0x28) + WF(t, 0x28);
            *(f32*)(dst4C + 0x34) = *(f32*)(dst4C + 0x34) + WF(t, 0x34);
            *(f32*)(dst4C + 0x38) = *(f32*)(dst4C + 0x38) + WF(t, 0x38);
            fn_1_1BC8E4(dst4C, WPtr(var31, 0x14), 0);
        }
        fn_1_1B8EB8(dst4C);
        fn_1_1B8EB8(dst5C);
        return;
    }
    if (WPtr(arg1, 0x28) != 0) {
        char* dst5C = (char*)fn_1_1B8E40(0x5C);
        char* dst4C = (char*)fn_1_1B8E40(0x4C);
        char* src28 = (char*)WPtr(var31, 0x28);
        if (src28 != 0) {
            memcpy(dst5C + 4, src28 + 4, 0x55);
            void* t = WPtr(arg1, 0x28);
            *(f32*)(dst5C + 0x2C) = *(f32*)(dst5C + 0x2C) + WF(t, 0x2C);
            *(f32*)(dst5C + 0x30) = *(f32*)(dst5C + 0x30) + WF(t, 0x30);
            fn_1_1BC5B4(dst5C, WPtr(var31, 0x14), 0);
        }
        if (WPtr(var31, 0x2C) != 0) {
            char* src = (char*)WPtr(var31, 0x2C);
            memcpy(dst4C + 4, src + 4, 0x45);
            void* src28obj = WPtr(arg1, 0x28);
            void* font = fn_1_F765C((char*)src28obj + 0x1C);
            char* text = (char*)fn_1_1BAB18(WPtr(src28obj, 0x58), 0x200);
            f32 spC;
            f32 sp8;
            if ((u32)(W32(font, 0x28) + 0xB9B10000) == 0x4E54U) {
                fn_1_1E5148(font, text, &spC, &sp8);
            } else {
                spC = fn_80147CD8(font, text);
                sp8 = WF(font, 0xC);
            }
            fn_1_1B8EB8(text);
            s32 fl = W32(src28obj, 0x44);
            f32 f7;
            switch (fl & 7) {
            case 1:
                f7 = lbl_1_rodata_170F4;
                break;
            case 2:
                f7 = lbl_1_rodata_170F8;
                break;
            case 4:
                f7 = lbl_1_rodata_170F0;
                break;
            default:
                f7 = lbl_1_rodata_170F4;
                break;
            }
            f32 f8;
            switch (fl & 0x70) {
            case 0x10:
                f8 = lbl_1_rodata_170F4;
                break;
            case 0x20:
                f8 = lbl_1_rodata_170F8;
                break;
            case 0x40:
                f8 = lbl_1_rodata_170F0;
                break;
            default:
                f8 = lbl_1_rodata_170F4;
                break;
            }
            *(f32*)(dst4C + 0x24) = *(f32*)(dst4C + 0x24) + (WF(src28obj, 0x2C) - spC * f7);
            *(f32*)(dst4C + 0x28) = *(f32*)(dst4C + 0x28) + (WF(src28obj, 0x30) - sp8 * f8);
            *(f32*)(dst4C + 0x34) = *(f32*)(dst4C + 0x34) + (WF(src28obj, 0x2C) + spC * (lbl_1_rodata_170F0 - f7));
            *(f32*)(dst4C + 0x38) = *(f32*)(dst4C + 0x38) + (WF(src28obj, 0x30) + sp8 * (lbl_1_rodata_170F0 - f8));
            if (((*(f32*)(dst4C + 0x34) - *(f32*)(dst4C + 0x24)) >= lbl_1_rodata_17110) &&
                ((*(f32*)(dst4C + 0x38) - *(f32*)(dst4C + 0x28)) >= lbl_1_rodata_17114)) {
                *(u8*)((char*)var31 + 0x24) = 0;
                return;
            }
            fn_1_1BC8E4(dst4C, WPtr(var31, 0x14), 0);
        }
        fn_1_1B8EB8(dst4C);
        fn_1_1B8EB8(dst5C);
        return;
    }
    *(u8*)((char*)var31 + 0x24) = 0;
}

extern "C" void fn_1_1BE694(void* arg0) {
    void* temp = fn_80148DA4(arg0);
    if (W32(temp, 0x30) != 0) {
        fn_1_1C7A6C((void*)(s32)W32(temp, 0x30));
    }
    fn_1_1CAB38(lbl_1_bss_4FD8C, temp);
    void* t31 = WPtr(temp, 0x18);
    refAdd((RefObj*)temp);
    refRelease((RefObj*)WPtr(t31, 0x68));
    *(void**)((char*)t31 + 0x68) = temp;
    if (*(u8*)((char*)t31 + 0x8C) != 0) {
        s32 idx = fn_1_1A1FD8();
        if (idx != -1) {
            fn_1_1BE7C0(t31, idx, temp);
        }
    } else {
        fn_1_1BDFF4(t31, temp, 0);
    }
    fn_1_1A32AC((char*)*(void**)((char*)WPtr(temp, 0x18) + 0x5C) + 0x30, WPtr(temp, 0x4C));
}

extern "C" void fn_1_1BE780(void* arg0) {
    void* temp = fn_80148DA4(arg0);
    if (W32(temp, 0x30) != 0) {
        fn_1_1C7ACC((void*)(s32)W32(temp, 0x30));
    }
    fn_1_1CAB88(lbl_1_bss_4FD8C);
}

extern "C" s32 fn_1_1BE7C0(void* arg0, s32 arg1, void* arg2) {
    if ((arg1 < 0) || ((u32)arg1 >= 4U)) {
        return 0;
    }
    refAdd((RefObj*)arg2);
    char* slotBase = (char*)arg0 + arg1 * 4;
    refRelease((RefObj*)WPtr(slotBase, 0x6C));
    *(void**)(slotBase + 0x6C) = arg2;
    fn_1_1BDFF4(arg0, arg2, arg1);
    if (arg2 != 0) {
        s32 saved = fn_1_1A1FD8();
        fn_1_1A1E28(arg1);
        fn_1_1A32AC((char*)*(void**)((char*)WPtr(arg2, 0x18) + 0x5C) + 0x30, WPtr(arg2, 0x4C));
        fn_1_1A1E28(saved);
    }
    return 1;
}

extern "C" u8 fn_1_1BE8A0(void* holder, s32 idx) {
    return (u8)(((s32)fn_1_1B1AA0(holder) & (1 << idx)) != 0);
}

extern "C" void fn_1_1BE8E4(void* arg0) {
    if (*(u8*)((char*)arg0 + 0x8C) != 0) {
        for (s32 i = 0; i < 4; i++) {
            u8 r = ((u8 (*)(void*, s32))(*(void***)arg0)[22])(arg0, i);
            if (r != 0) {
                void* cur = WPtr(arg0, 0x6C + i * 4);
                if ((cur == 0) || (fn_801486D8(cur) == 0)) {
                    void* cand = fn_1_1BFCA8(arg0, 0, 0, 1, i);
                    refAdd((RefObj*)cand);
                    refRelease((RefObj*)WPtr(arg0, 0x6C + i * 4));
                    *(void**)((char*)arg0 + 0x6C + i * 4) = cand;
                    fn_1_1BDFF4(arg0, cand, i);
                    if (cand != 0) {
                        s32 saved = fn_1_1A1FD8();
                        fn_1_1A1E28(i);
                        fn_1_1A32AC((char*)*(void**)((char*)WPtr(cand, 0x18) + 0x5C) + 0x30, WPtr(cand, 0x4C));
                        fn_1_1A1E28(saved);
                    }
                }
            } else {
                refRelease((RefObj*)WPtr(arg0, 0x6C + i * 4));
                *(void**)((char*)arg0 + 0x6C + i * 4) = 0;
                fn_1_1BDFF4(arg0, 0, i);
            }
        }
        return;
    }
    void* var27 = WPtr(arg0, 0x68);
    if ((var27 == 0) || (fn_801486D8(var27) == 0)) {
        var27 = fn_1_1BFCA8(arg0, 0, 0, 1, -1);
    }
    void* cont = WPtr(arg0, 0x10);
    s32 adj = 0;
    s32 idx = fn_1_1C014C(arg0, var27);
    if (idx != -1) {
        s32 delta = W32(WPtr(cont, 0x30), 8) - W32(cont, 0x38);
        if (idx < W32(cont, 0x40)) {
            idx = delta + idx + 1;
        } else if (idx > W32(cont, 0x44) + delta) {
            idx = idx - (delta + 1);
        }
        if (idx < W32(cont, 0x34) + W32(cont, 0x40)) {
            adj = W32(cont, 0x40) - (idx - W32(cont, 0x34));
        } else if (idx > W32(cont, 0x34) + W32(cont, 0x44)) {
            adj = W32(cont, 0x44) - (idx - W32(cont, 0x34));
        }
    }
    void* var4 = 0;
    if (idx != -1) {
        var4 = *(void**)((char*)WPtr(WPtr(cont, 0x30), 0x10) + idx * 4);
    }
    fn_1_1C02C0(arg0, var4, adj);
}

static inline s32 absDiffF(void* cand, void* cur, s32 off) {
    s32 d = W32(cand, off) - W32(cur, off);
    if ((f32)d < 0.0f) {
        d = -d;
    }
    return d;
}

extern "C" s32 fn_1_1BEBA4(void* arg0, s32 arg1) {
    if ((arg1 == 4) || (arg1 == 5)) {
        return 1;
    }
    void* temp = fn_80148DA4(arg0);
    void* t31 = WPtr(temp, 0x18);
    void* cont = WPtr(t31, 0x10);
    s32 mode16 = W32(WPtr(t31, 0x14), 0x28);
    if (*(u8*)((char*)temp + 0x6D) != 0) {
        return 1;
    }
    s32 curIdx = (*(u8*)((char*)t31 + 0x8C) != 0) ? fn_1_1A1FD8() : -1;
    void* holderBase = *(void**)((char*)WPtr(temp, 0x18) + 0x5C);
    switch (arg1) {
    case 0:
        fn_1_1A32AC((char*)holderBase + 0x3C, WPtr(temp, 0x50));
        break;
    case 1:
        fn_1_1A32AC((char*)holderBase + 0x48, WPtr(temp, 0x54));
        break;
    case 3:
        fn_1_1A32AC((char*)holderBase + 0x54, WPtr(temp, 0x58));
        break;
    case 2:
        fn_1_1A32AC((char*)holderBase + 0x60, WPtr(temp, 0x5C));
        break;
    }
    s32 var30 = notPreRace25670();
    {
        s32 m = *(s32*)((char*)lbl_1_bss_28B0 + 0x60);
        if ((m == 10) || (m == 11)) {
            var30 = 0;
        }
    }
    if (*(u8*)((char*)t31 + 0x64) != 0) {
        s32 best1val = -1, best1dist = -1, best1idx = -1;
        s32 best2val = -1, best2dist = -1, best2idx = -1;
        void* sub = WPtr(cont, 0x30);
        s32 cnt = W32(sub, 8);
        for (s32 i = 0; i < cnt; i++) {
            void* cand = *(void**)((char*)WPtr(sub, 0x10) + i * 4);
            u8 ok;
            if (fn_801486D8(cand) == 0) {
                ok = 0;
            } else if (curIdx != -1) {
                ok = 1;
                for (s32 slot = 0; slot < 4; slot++) {
                    if (slot == curIdx) {
                        continue;
                    }
                    if (cand == WPtr(t31, 0x6C + slot * 4)) {
                        ok = 0;
                        break;
                    }
                }
            } else {
                ok = 1;
            }
            if ((ok == 0) || (cand == temp)) {
                continue;
            }
            switch (arg1) {
            case 0: {
                s32 d = absDiffF(cand, temp, 0x60);
                s32 cv = W32(cand, 0x64);
                s32 uv = W32(temp, 0x64);
                if ((cv < uv) && ((cv >= best1val) || (best1val == -1))) {
                    if ((cv > best1val) || (best1dist == -1) || (best1dist > d)) {
                        best1val = cv;
                        best1dist = d;
                        best1idx = i;
                    }
                } else if ((cv > uv) && ((cv >= best2val) || (best2val == -1)) &&
                           ((cv > best2val) || (best2dist == -1) || (best2dist > d))) {
                    best2val = cv;
                    best2dist = d;
                    best2idx = i;
                }
                break;
            }
            case 1: {
                s32 d = absDiffF(cand, temp, 0x60);
                s32 cv = W32(cand, 0x64);
                s32 uv = W32(temp, 0x64);
                if ((cv > uv) && ((cv <= best1val) || (best1val == -1))) {
                    if ((cv < best1val) || (best1dist == -1) || (best1dist > d)) {
                        best1val = cv;
                        best1dist = d;
                        best1idx = i;
                    }
                } else if ((cv < uv) && ((cv <= best2val) || (best2val == -1)) &&
                           ((cv < best2val) || (best2dist == -1) || (best2dist > d))) {
                    best2val = cv;
                    best2dist = d;
                    best2idx = i;
                }
                break;
            }
            case 2: {
                s32 d = absDiffF(cand, temp, 0x64);
                s32 cv = W32(cand, 0x60);
                s32 uv = W32(temp, 0x60);
                if ((cv < uv) && ((cv >= best1val) || (best1val == -1))) {
                    if ((cv > best1val) || (best1dist == -1) || (best1dist > d)) {
                        best1val = cv;
                        best1dist = d;
                        best1idx = i;
                    }
                } else if ((cv > uv) && ((cv >= best2val) || (best2val == -1)) &&
                           ((cv > best2val) || (best2dist == -1) || (best2dist > d))) {
                    best2val = cv;
                    best2dist = d;
                    best2idx = i;
                }
                break;
            }
            case 3: {
                s32 d = absDiffF(cand, temp, 0x64);
                s32 cv = W32(cand, 0x60);
                s32 uv = W32(temp, 0x60);
                if ((cv > uv) && ((cv <= best1val) || (best1val == -1))) {
                    if ((cv < best1val) || (best1dist == -1) || (best1dist > d)) {
                        best1val = cv;
                        best1dist = d;
                        best1idx = i;
                    }
                } else if ((cv < uv) && ((cv <= best2val) || (best2val == -1)) &&
                           ((cv < best2val) || (best2dist == -1) || (best2dist > d))) {
                    best2val = cv;
                    best2dist = d;
                    best2idx = i;
                }
                break;
            }
            }
        }
        if (best1idx >= 0) {
            setW(t31, 0x28, best1idx);
            *(u8*)((char*)t31 + 0x24) = 1;
            setW(t31, 0x2C, 0);
        } else if (*(u8*)((char*)t31 + 0x66) != 0) {
            if (best2idx >= 0) {
                setW(t31, 0x28, best2idx);
                *(u8*)((char*)t31 + 0x24) = 1;
                setW(t31, 0x2C, 0);
            } else {
                var30 = 0;
            }
        } else {
            var30 = 0;
        }
        if (var30 != 0) {
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_2567C, 0, 0, 0, lbl_1_rodata_170F4, lbl_1_rodata_170F0);
        }
        return 1;
    }

    s32 pair0;
    s32 pair1;
    switch (mode16) {
    case 0:
        pair0 = 0;
        pair1 = 1;
        break;
    case 1:
        pair0 = 2;
        pair1 = 3;
        break;
    }
    if ((arg1 != pair0) && (arg1 != pair1)) {
        return 1;
    }
    if (*(u8*)((char*)t31 + 0x8C) != 0) {
        void* next = 0;
        s32 ci = fn_1_1C014C(t31, temp);
        s32 cnt = W32(WPtr(cont, 0x30), 8);
        if (arg1 == pair1) {
            if (ci < cnt - 1) {
                next = fn_1_1BFCA8(t31, ci + 1, 0, 1, curIdx);
            }
            if ((next == 0) && (*(u8*)((char*)t31 + 0x66) != 0)) {
                next = fn_1_1BFCA8(t31, 0, 0, 1, curIdx);
            }
        } else if (arg1 == pair0) {
            if (ci > 0) {
                next = fn_1_1BFCA8(t31, ci - 1, 0, 0, curIdx);
            }
            if ((next == 0) && (*(u8*)((char*)t31 + 0x66) != 0)) {
                next = fn_1_1BFCA8(t31, cnt - 1, 0, 0, curIdx);
            }
        }
        if (next != 0) {
            setW(t31, 0x28, fn_1_1C014C(t31, next));
            *(u8*)((char*)t31 + 0x24) = 1;
            setW(t31, 0x2C, 0);
        }
        if (var30 != 0) {
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_2567C, 0, 0, 0, lbl_1_rodata_170F4, lbl_1_rodata_170F0);
        }
        return 1;
    }

    void* cont30 = WPtr(cont, 0x30);
    RefObj* sp10 = (RefObj*)fn_1_1BFCA8(t31, W32(cont, 0x34) + W32(cont, 0x40), 0, 1, -1);
    refAdd(sp10);
    RefObj* spC = (RefObj*)fn_1_1BFCA8(t31, W32(cont, 0x34) + W32(cont, 0x44), 0, 0, -1);
    refAdd(spC);
    if ((sp10 == 0) || (spC == 0)) {
        refRelease(spC);
        refRelease(sp10);
        return 1;
    }
    void* r17val = WPtr(WPtr(arg0, 8), 0x20);
    u8 flag18 = (*(u32*)((char*)sp10 + 0xC) == (u32)arg0) && (arg1 == pair0);
    u8 flag19 = (*(u32*)((char*)spC + 0xC) == (u32)arg0) && (arg1 == pair1);
    if ((flag18 != 0) || (flag19 != 0)) {
        RefObj* sp8 = 0;
        if (flag19 != 0) {
            RefObj* cand = (RefObj*)fn_1_1BFCA8(t31, W32(cont, 0x34) + (W32(cont, 0x44) + 1), 0, 1, -1);
            refAdd(cand);
            refRelease(sp8);
            sp8 = cand;
        } else {
            RefObj* cand = (RefObj*)fn_1_1BFCA8(t31, W32(cont, 0x34) + (W32(cont, 0x40) - 1), 0, 0, -1);
            refAdd(cand);
            refRelease(sp8);
            sp8 = cand;
        }
        void* var20 = sp8;
        if (var20 == 0) {
            if (*(u8*)((char*)t31 + 0x66) != 0) {
                s32 idx = (*(u8*)((char*)t31 + 0x65) != 0) ? (W32(cont, 0x38) - 1) : 0;
                if (flag19 != 0) {
                    var20 = fn_1_1BFCA8(t31, idx, 0, 1, -1);
                } else {
                    var20 = fn_1_1BFCA8(t31, (W32(cont30, 8) - 1) - idx, 0, 0, -1);
                }
                *(u8*)((char*)t31 + 0x24) = 1;
            }
        } else {
            *(u8*)((char*)t31 + 0x24) = 1;
        }
        if (*(u8*)((char*)t31 + 0x24) == 1) {
            void* cont10 = WPtr(t31, 0x10);
            s32 scroll = 0;
            setW(t31, 0x28, fn_1_1C014C(t31, var20));
            s32 r5 = W32(t31, 0x28);
            if (r5 != -1) {
                s32 delta = W32(WPtr(cont10, 0x30), 8) - W32(cont10, 0x38);
                if (r5 < W32(cont10, 0x40)) {
                    setW(t31, 0x28, delta + r5 + 1);
                } else if (r5 > W32(cont10, 0x44) + delta) {
                    setW(t31, 0x28, r5 - (delta + 1));
                }
                s32 cur = W32(t31, 0x28);
                if (cur < W32(cont10, 0x34) + W32(cont10, 0x40)) {
                    scroll = W32(cont10, 0x40) - (cur - W32(cont10, 0x34));
                } else if (cur > W32(cont10, 0x34) + W32(cont10, 0x44)) {
                    scroll = W32(cont10, 0x44) - (cur - W32(cont10, 0x34));
                }
            }
            if (*(u8*)((char*)t31 + 0x65) != 0) {
                if ((scroll < 0) && (flag19 != 0)) {
                    scroll = scroll - (W32(cont10, 0x40) - W32(cont10, 0x44));
                } else if ((scroll > 0) && (flag18 != 0)) {
                    scroll = scroll + (W32(cont10, 0x40) - W32(cont10, 0x44));
                }
            }
            setW(t31, 0x2C, scroll);
            var30 = (var20 != r17val);
        }
        if (var30 != 0) {
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_2567C, 0, 0, 0, lbl_1_rodata_170F4, lbl_1_rodata_170F0);
        }
        refRelease(sp8);
        refRelease(spC);
        refRelease(sp10);
        return 1;
    }
    if (var30 != 0) {
        fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_2567C, 0, 0, 0, lbl_1_rodata_170F4, lbl_1_rodata_170F0);
    }
    refRelease(spC);
    refRelease(sp10);
    return 0;
}

extern "C" void fn_1_1BF8B8(void* arg0, void* arg1) {
    if (WPtr(arg1, 8) == (void*)lbl_1_bss_4AB7C) {
        ((void (*)(void*))(*(void***)arg0)[27])(arg0);
        return;
    }
    fn_80142B78(arg0, arg1);
}
