// REL unit .text 0x1BC5B4..0x1BDE0C (tu_1bc5b4): GUI widget draw/
// update family. See per-function notes inline. Register-verified
// call arguments were checked against retail asm (fn_800A6EE0 /
// fn_800A70D8 / fn_800A7450 / fn_800A70F4 / fn_800A6E80 / fn_800A6EFC
// / fn_800A7194 are the 2-4 argument matrix helpers from the DOL;
// fn_8014F1B4 is the 5-argument notify).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef unsigned long long u64;
typedef signed long long s64;

extern "C" {
extern u8 lbl_1_bss_4AA3C[];
extern u8 lbl_1_bss_4AA70[];
extern u8 lbl_1_bss_4AAB0[];
extern s32 lbl_1_bss_4AACC;
extern u8 lbl_1_bss_4AB38[];
extern u8 lbl_1_bss_4AB40[];
extern u8 lbl_1_bss_4AB48[];
extern u8 lbl_1_bss_4AB50[];
extern u8 lbl_1_bss_4AB78[];
extern s32 lbl_1_bss_4AB7C;
extern u8 lbl_1_bss_4ABB0[];
extern void* lbl_1_bss_4FD8C;
extern void* lbl_80233CF8;
extern char lbl_1_data_25500[];
extern char lbl_1_data_25614[];
extern f32 lbl_1_rodata_170F0;
u8 fn_1_1A0578(void* a);
void fn_1_1A0D5C(void* a, s32* b);
void* fn_1_1A23AC();
void fn_1_1A2AF4(f32* a, f32* b);
void* fn_1_1A2B38(char* a);
void fn_1_1A349C();
u8 fn_1_1B06CC(void* a, void* b);
s32 fn_1_1B18D4(void* a);
void* fn_1_1B196C(void* a);
void* fn_1_1B8E40(s32 size);
void fn_1_1B8EB8(void* p);
void* fn_1_1BAB18(void* a, s32 b);
void fn_1_1BDF74(void* a);
void fn_1_1BE7C0(void* a, s32 b, void* c);
u8 fn_1_1BE8A0(void* a, s32 b);
void* fn_1_1BFCA8(void* a, s32 b, s32 c, u8 d, s32 e);
void fn_1_1C7B2C(void* a, s32 b);
void fn_1_1C7BA8(void* a);
void* fn_1_1C7C8C(void* a);
void* fn_1_1C7CA0(void* a);
void fn_1_1CAB38(void* a, void* b);
void fn_1_1E39E8(void* a, void* b);
void fn_1_1E423C(void* a, void* b);
void fn_1_1E4284(void* a, char* b, s32 c, f32 d);
void fn_1_1E5148(void* a, char* b, f32* c, f32* d);
s32 fn_1_441E4(s32 a, s32 b);
s32 fn_1_4B37C(char* a, s32 b);
char* fn_1_4B4AC(char* a, s32 b);
void fn_1_4B5BC(char* a, s32 b);
void fn_1_4B730(char* a, void* b);
void fn_1_4BC60(char* a, s32 b);
u8 fn_8005A5AC(void* p, s32 meta);
void fn_800A66FC(void* p);
void fn_800A6E80(void* m, void* t);
void fn_800A6EE0(void* m, void* t);
void fn_800A6EFC(void* m, void* t);
void fn_800A70D8(void* m, void* t);
void fn_800A70F4(void* m, void* t);
void fn_800A7194(void* m, void* t);
void fn_800A7450(void* out, f32 ax, f32 ay, f32 az);
f32 fn_80147CD8(void* a, char* b);
void fn_801486B4(void* a, u8 b);
u8 fn_80148708(void* a);
void fn_8014E7E4(void* a, f32* b);
void fn_8014E830(void* a, f32* b, f32* c);
void fn_8014F1B4(void* obj, void* ev, void* a, s32 b, void* data);
int sscanf(const char* str, const char* fmt, ...);
int strcmp(const char* a, const char* b);
void* memcpy(void* dst, const void* src, int n);
u32 strlen(const char* s);
u8 fn_801486D8(void* a);
void fn_1_1BC32C(void* a);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

static inline void releaseRef(RefObj* o) {
    if (o != 0) {
        o->refs = o->refs - 1;
        if ((o->refs & 0x7FFFFF) == 0) {
            extern void fn_800590E4(void* p);
            fn_800590E4(o);
        }
    }
}

struct Reader {
    u8 pad0[0xC];
    char* cursor;  // 0x0C
};

struct ListObj {
    s32 f0;
    void* f4;
    void* f8;
    s32 fC;
    s32 f10;
};

struct Widget {
    u8 pad0[0x24];
    s32 f24;     // 0x24 (float bits in use)
    u8 pad28[4];
    f32 f2C;     // 0x2C
    f32 f30;     // 0x30
    f32 f34;     // 0x34
    f32 f38;     // 0x38
    f32 f3C;     // 0x3C
    f32 f40;     // 0x40
    u32 f44;     // 0x44
    u8 pad48[0x10];
    void* f58;   // 0x58
};

struct ScreenBC {
    u8 pad0[0x30];
    void* f30;  // 0x30
};

extern "C" void fn_1_1BC5B4(Widget* arg0, ScreenBC* arg1, u8 arg2) {
    void* inner = arg1->f30;
    if ((arg2 != 0) || (fn_1_1A0578(arg0) == 0)) {
        ((u8*)inner)[0x24] = 0;
        return;
    }
    ((u8*)inner)[0x24] = 1;
    void* t31 = *(void**)((char*)inner + 8);
    (void)t31;
    f32 sp18 = arg0->f2C;
    f32 sp1C = arg0->f30;
    fn_1_1A2AF4(&sp18, &sp1C);
    f32 mtx[16];
    fn_800A66FC(mtx);
    fn_800A66FC(mtx);
    f32 sp14 = arg0->f40;
    f32 sp10 = arg0->f40;
    fn_1_1A2AF4(&sp14, &sp10);
    char* text = (char*)fn_1_1BAB18(arg0->f58, 0x200);
    s32 alignH = 0;
    f32 fracH = 0.0f;
    switch (arg0->f44 & 7) {
    case 1:
        alignH = 0;
        fracH = 0.0f;
        break;
    case 2:
        alignH = 2;
        fracH = 0.5f;
        break;
    case 4:
        alignH = 1;
        fracH = 1.0f;
        break;
    }
    fn_1_1E4284(t31, text, alignH, sp14);
    f32 fracV;
    switch (arg0->f44 & 0x70) {
    case 0x10:
        fracV = 0.0f;
        break;
    case 0x20:
        fracV = 0.5f;
        break;
    case 0x40:
        fracV = 1.0f;
        break;
    default:
        fracV = 0.0f;
        break;
    }
    void* t28 = *(void**)((char*)t31 + 0x30);
    f32 spC;
    f32 sp8;
    if (*(s32*)((char*)t28 + 0x28) + 0xB9B10000U == 0x4E54U) {
        fn_1_1E5148(t28, text, &spC, &sp8);
    } else {
        spC = fn_80147CD8(t28, text);
        sp8 = *(f32*)((char*)t28 + 0xC);
    }
    fn_1_1B8EB8(text);
    f32 tempF5 = fracV * sp10;
    f32 tempF2 = -((sp8 * tempF5) - sp1C);
    f32 tempF1 = sp18 + ((sp14 - 1.0f) * (spC * (fracH * sp14)));
    arg0->f34 = tempF1;
    arg0->f38 = tempF2;
    arg0->f3C = 0.0f;
    fn_800A6EE0(mtx, (char*)arg0 + 0x34);
    f32 vec[3];
    vec[0] = sp14;
    vec[1] = sp10;
    vec[2] = 1.0f;
    fn_800A70D8(mtx, vec);
    void* t3 = *(void**)((char*)inner + 0x10);
    ((void (*)(void*, f32*))(*(void***)t3)[0x88 / 4])(t3, mtx);
}

struct Holder840 {
    u8 pad0[0x14];
    void* f14;  // 0x14
    u8 pad18[0xC];
    void* f24;  // 0x24
};

extern "C" void fn_1_1BC840(Holder840* arg0, void** arg1) {
    fn_1_1BC5B4((Widget*)arg0->f24, (ScreenBC*)arg0->f14, 0);
    void* t5 = *(void**)((char*)arg0->f14 + 0x30);
    char* base = (char*)arg0->f24 + 0x48;
    void* t30 = *(void**)((char*)t5 + 8);
    s32 colors[2];
    fn_1_1A0D5C(base, &colors[0]);
    fn_1_1A0D5C(base + 8, &colors[1]);
    fn_1_1E423C(t30, colors);
    f32 mtx[16];
    fn_800A66FC(mtx);
    fn_800A66FC(mtx);
    ((void (*)(void**, f32*))*(void***)((char*)*arg1 + 0x88))(arg1, mtx);
}

struct Widget8E4 {
    u8 pad0[0x24];
    f32 f24;  // 0x24
    f32 f28;  // 0x28
    u8 pad2C[4];
    f32 f30;  // 0x30
    f32 f34;  // 0x34
    f32 f38;  // 0x38
    u8 pad3C[8];
    u32 f44;  // 0x44
    u8 pad48[0xC];
    u32 f54;  // 0x54
};

struct Screen8E4 {
    u8 pad0[8];
    void* f8;    // 0x08
    u8 padC[0x28];
    void* f34;   // 0x34
};

extern "C" void fn_1_1BC8E4(Widget8E4* arg0, Screen8E4* arg1, u8 arg2) {
    f32 mtx[16];
    fn_800A66FC(mtx);
    void* t31 = arg1->f34;
    if ((arg2 != 0) || (fn_1_1A0578(arg0) == 0)) {
        ((u8*)t31)[0x24] = 0;
        return;
    }
    ((u8*)t31)[0x24] = 1;
    u32 sel = arg0->f44;
    void* t29 = arg1->f8;
    if ((fn_8005A5AC(t29, *(s32*)lbl_1_bss_4ABB0) != 0) && (((u8*)t29)[0x24] != 0)) {
        sel = arg0->f54;
    }
    char* text = (char*)fn_1_1BAB18((void*)(u32)sel, 0x200);
    s32 dyn = fn_1_1B18D4(text);
    void* dyn2 = fn_1_1B196C(text);
    fn_1_1B8EB8(text);
    fn_1_1E39E8(t31, (void*)(u32)dyn);
    void* t27 = *(void**)((char*)t31 + 8);
    f32 sp20 = arg0->f24;
    f32 sp24 = arg0->f28;
    fn_1_1A2AF4(&sp20, &sp24);
    f32 w = arg0->f34 - arg0->f24;
    f32 h = arg0->f38 - arg0->f28;
    f32 vec1[2];
    vec1[0] = 1.0f;
    vec1[1] = 1.0f;
    fn_8014E7E4(t27, vec1);
    fn_800A66FC(mtx);
    f32 vec2[3];
    vec2[0] = w;
    vec2[1] = h;
    vec2[2] = 1.0f;
    fn_800A70D8(mtx, vec2);
    f32 vec3[3];
    vec3[0] = sp20;
    vec3[1] = sp24;
    vec3[2] = 0.0f;
    fn_800A6EE0(mtx, vec3);
    void* t3 = *(void**)((char*)t31 + 0x10);
    ((void (*)(void*, f32*))(*(void***)t3)[0x88 / 4])(t3, mtx);
    if (dyn2 != 0) {
        f32 sp10[2];
        f32 sp8v[2];
        sp8v[0] = *(f32*)((char*)dyn2 + 8);
        sp8v[1] = *(f32*)((char*)dyn2 + 4);
        sp10[0] = *(f32*)((char*)dyn2 + 0);
        sp10[1] = *(f32*)((char*)dyn2 + 0xC);
        fn_8014E830(t27, sp10, sp8v);
    }
}

struct CloneSrc {
    s8 pad0[0xC];
    s32 fC;
};

extern "C" void fn_1_1BCAD8(CloneSrc* arg0, void* arg1) {
    char* clone = (char*)fn_1_1B8E40(0x4C);
    char* s = (char*)arg0;
    *(s32*)(clone + 4) = *(s32*)(s + 4);
    *(s32*)(clone + 8) = *(s32*)(s + 8);
    *(f32*)(clone + 0xC) = *(f32*)(s + 0xC);
    *(f32*)(clone + 0x10) = *(f32*)(s + 0x10);
    *(f32*)(clone + 0x14) = *(f32*)(s + 0x14);
    *(s32*)(clone + 0x18) = *(s32*)(s + 0x18);
    *(s32*)(clone + 0x1C) = *(s32*)(s + 0x1C);
    *(s32*)(clone + 0x20) = *(s32*)(s + 0x20);
    *(f32*)(clone + 0x24) = *(f32*)(s + 0x24);
    *(f32*)(clone + 0x28) = *(f32*)(s + 0x28);
    *(f32*)(clone + 0x2C) = *(f32*)(s + 0x2C);
    *(f32*)(clone + 0x30) = *(f32*)(s + 0x30);
    *(f32*)(clone + 0x34) = *(f32*)(s + 0x34);
    *(f32*)(clone + 0x38) = *(f32*)(s + 0x38);
    *(f32*)(clone + 0x3C) = *(f32*)(s + 0x3C);
    void* t44 = *(void**)(s + 0x44);
    *(f32*)(clone + 0x40) = *(f32*)(s + 0x40);
    *(void**)(clone + 0x44) = t44;
    s32 key = *(s32*)(s + 0x5C);
    *(u8*)(clone + 0x48) = *(u8*)(s + 0x48);
    void* table = fn_1_1A23AC();
    s32 strword = 0;
    s8 foundFlag = 0;
    {
        char* tbl = (char*)table;
        s32 tblCount = *(s32*)(tbl + 0x10);
        char* tblArray = *(char**)(tbl + 4);
        for (s32 i = 0; i < tblCount; i++) {
            char* te = tblArray + i * 0xC;
            if (*(s32*)te == key) {
                if (*(u8*)(te + 8) != 0) {
                    strword = (s32)(u32)*(char**)(te + 4);
                    foundFlag = 1;
                }
                break;
            }
        }
    }
    (void)foundFlag;
    f32 ratio;
    sscanf((const char*)(u32)strword, lbl_1_data_25614, &ratio);
    f32 tempF6 = 1.0f - ratio;
    f32 tempF4 = (tempF6 * (f32)*(s32*)(s + 0x4C)) + (ratio * (f32)*(s32*)(s + 0x54));
    f32 tempF2 = (f32)*(s32*)(s + 0x50);
    *(f32*)(clone + 0x24) = *(f32*)(clone + 0x24) + tempF4;
    f32 tempF12 = (tempF6 * tempF2) + (ratio * (f32)*(s32*)(s + 0x58));
    *(f32*)(clone + 0x28) = *(f32*)(clone + 0x28) + tempF12;
    *(f32*)(clone + 0x34) = *(f32*)(clone + 0x34) + tempF4;
    *(f32*)(clone + 0x38) = *(f32*)(clone + 0x38) + tempF12;
    fn_1_1BC8E4((Widget8E4*)clone, (Screen8E4*)arg1, 0);
    fn_1_1B8EB8(clone);
}

struct HolderCD {
    u8 pad0[0x14];
    void* f14;  // 0x14
    u8 pad18[0xC];
    void* f24;  // 0x24
};

extern "C" void fn_1_1BCD34(HolderCD* arg0, void** arg1) {
    fn_1_1BC8E4((Widget8E4*)arg0->f24, (Screen8E4*)arg0->f14, 0);
    f32 mtx[16];
    fn_800A66FC(mtx);
    fn_800A66FC(mtx);
    ((void (*)(void**, f32*))*(void***)((char*)*arg1 + 0x88))(arg1, mtx);
}

extern "C" void fn_1_1BCD98(HolderCD* arg0, void** arg1) {
    fn_1_1BCAD8((CloneSrc*)arg0->f24, arg0->f14);
    f32 mtx[16];
    fn_800A66FC(mtx);
    fn_800A66FC(mtx);
    ((void (*)(void**, f32*))*(void***)((char*)*arg1 + 0x88))(arg1, mtx);
}

extern "C" void fn_1_1BCDF8(HolderCD* arg0, void** arg1) {
    void* t4 = arg0->f14;
    void* t31 = *(void**)((char*)t4 + 0x38);
    if (fn_1_1A0578(arg0->f24) == 0) {
        ((u8*)t31)[0x24] = 0;
        return;
    }
    ((u8*)t31)[0x24] = 1;
    fn_1_1C7B2C(arg0->f24, 1);
    f32 mtx[16];
    fn_800A66FC(mtx);
    fn_800A66FC(mtx);
    ((void (*)(void**, f32*))*(void***)((char*)*arg1 + 0x88))(arg1, mtx);
}

extern "C" void fn_1_1BCE8C(char* arg0) {
    if ((*(void**)(arg0 + 0x28) != 0) && (*(void**)(arg0 + 0x30) != 0)) {
        void* t30 = *(void**)(arg0 + 0x70);
        void* slotA = fn_1_1C7C8C(*(void**)(arg0 + 0x30));
        u64 start = ((u64 (*)(void*))(*(void***)slotA)[0x94 / 4])(slotA);
        ((void (*)(void*, u64))(*(void***)t30)[0x90 / 4])(t30, start);
        void* t302 = *(void**)(arg0 + 0x70);
        void* slotB = fn_1_1C7C8C(*(void**)(arg0 + 0x30));
        f32 rate = ((f32 (*)(void*))(*(void***)slotB)[0x8C / 4])(slotB);
        ((void (*)(void*, f32))(*(void***)t302)[0x88 / 4])(t302, rate);
        void* list = *(void**)(*(char**)(arg0 + 0x70) + 0x1C);
        void* t26 = **(void***)((char*)list + 0x10);
        f32 mtx[16];
        fn_800A66FC(mtx);
        u64 now = ((u64 (*)(void*))(*(void***)lbl_80233CF8)[0x5C / 4])(lbl_80233CF8);
        void* t28 = *(void**)(arg0 + 0x70);
        void* t27 = *(void**)((char*)fn_1_1C7CA0(*(void**)(arg0 + 0x30)) + 0x68);
        u64 local = ((u64 (*)(void*, u64))(*(void***)t28)[0x98 / 4])(t28, now);
        ((void (*)(void*, f32*, u64))(*(void***)t27)[0x50 / 4])(t27, mtx, local);
        f32 scale = *(f32*)(*(char**)(arg0 + 0x28) + 0x40);
        f32 scales[3];
        scales[0] = scale;
        scales[1] = scale;
        scales[2] = scale;
        fn_800A7194(mtx, scales);
        ((void (*)(void*, f32*))(*(void***)t26)[0x88 / 4])(t26, mtx);
        char* first = **(char***)(*(char**)((char*)t26 + 0x1C) + 0x10);
        f32 pos[3];
        fn_800A6EFC(*(char**)(*(char**)(arg0 + 0x30) + 0x20) + 0x20, pos);
        f32 height = 480.0f;
        f32 width = 640.0f;
        fn_1_1A2AF4(&width, &height);
        pos[1] = height - pos[1];
        char* t5 = *(char**)(arg0 + 0x28);
        f32 delta[3];
        delta[0] = *(f32*)(t5 + 0x34) - pos[0];
        delta[1] = *(f32*)(t5 + 0x38) - pos[1];
        delta[2] = *(f32*)(t5 + 0x3C) - pos[2];
        fn_800A6E80(first + 0x20, delta);
        fn_800A6E80(*(char**)(*(char**)(*(char**)(arg0 + 0x14) + 0x30) + 0x10) + 0x20, pos);
    }
}

struct FlagsObj {
    u8 pad0[0x94];
    s32 f94;  // 0x94
    u8 b98[4];
    s32 f9C;  // 0x9C
};

extern "C" s32 fn_1_1BD0A4(char* arg0, s32 arg1) {
    s32 result = 0;
    if ((fn_1_1BE8A0(arg0, arg1) != 0) && (((u8*)arg0)[arg1 + 0x98] != 0)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_1_1BD100(FlagsObj* arg0) {
    arg0->f94 = fn_1_4B37C(lbl_1_data_25500 + 0x14C, 0);
    fn_1_4B5BC(lbl_1_data_25500 + 0x158, 0);
    for (s32 i = 0; i < 4; i++) {
        ((u8*)arg0)[0x98 + i] = 0;
    }
    fn_1_4BC60(lbl_1_data_25500 + 0x158, 0);
    arg0->f9C = 0;
    for (u32 idx = 0; idx < 4; idx++) {
        ((u8*)arg0)[0x98 + idx] = 0;
        if (((u8*)arg0)[0x98 + idx] != 0) {
            fn_1_441E4(arg0->f9C, idx);
            arg0->f9C = arg0->f9C + 1;
            char* name = fn_1_4B4AC(((char**)(lbl_1_data_25500 + 0x13C))[idx], 0);
            char* cont = *(char**)((char*)arg0 + 0x10);
            void* found = 0;
            s32 cnt = *(s32*)(*(char**)(cont + 0x3C) + 8);
            for (s32 j = 0; j < cnt; j++) {
                char* e = (*(char***)(*(char**)(cont + 0x3C) + 0x10))[j];
                char* names = *(char**)(*(char**)(e + 0x4C) + 8);
                char* entry = *(s32*)(names + 0x10) > 0 ? *(char**)(names + 4) : 0;
                if (strcmp(*(char**)(entry + 0xC), name) == 0) {
                    found = e;
                    break;
                }
            }
            fn_1_1BE7C0(arg0, idx, found);
        }
    }
    char** names = (char**)(lbl_1_data_25500 + 0x13C);
    for (u32 i = 0; i < 4; i++) {
        void* value = fn_1_1A2B38(lbl_1_data_25500 + 0x164);
        fn_1_4B730(names[i], value);
    }
}

extern "C" s32 fn_1_1BD294(char* arg0) {
    for (s32 i = 0; i < 4; i++) {
        if (((u8*)arg0)[0x98 + i] != 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" s32 fn_1_1BD2C8(FlagsObj* arg0, s32 arg1, s32 arg2, u8 arg3) {
    if ((arg1 >= 0) && (arg1 < 4)) {
        if (((u8*)arg0)[0x98 + arg1] != 0) {
            return 0;
        }
        if ((arg3 != 0) && (arg2 == 0xD)) {
            if (arg0->f9C >= arg0->f94) {
                return 1;
            }
            fn_1_441E4(arg0->f9C, arg1);
            arg0->f9C = arg0->f9C + 1;
            ((u8*)arg0)[0x98 + arg1] = 1;
            fn_1_1BE7C0(arg0, arg1, fn_1_1BFCA8(arg0, 0, 0, 1, arg1));
        }
        return 1;
    }
    return 1;
}

struct CopyDst {
    u8 pad0[0x4C];
};

struct CopySrcInner {
    u8 pad0[4];
};

extern "C" void fn_1_1BD398(char* arg0, void** arg1, char* arg2, u8 arg3) {
    char* t31 = (char*)fn_1_1B8E40(0x5C);
    char* t30 = (char*)fn_1_1B8E40(0x58);
    void* src28 = *(void**)(arg0 + 0x28);
    if (src28 != 0) {
        char* s = (char*)src28;
        *(s32*)(t31 + 4) = *(s32*)(s + 4);
        *(s32*)(t31 + 8) = *(s32*)(s + 8);
        *(f32*)(t31 + 0xC) = *(f32*)(s + 0xC);
        *(f32*)(t31 + 0x10) = *(f32*)(s + 0x10);
        *(f32*)(t31 + 0x14) = *(f32*)(s + 0x14);
        *(s32*)(t31 + 0x18) = *(s32*)(s + 0x18);
        *(s32*)(t31 + 0x1C) = *(s32*)(s + 0x1C);
    *(s32*)(t31 + 0x20) = *(s32*)(s + 0x20);
    *(f32*)(t31 + 0x24) = *(f32*)(s + 0x24);
    *(f32*)(t31 + 0x28) = *(f32*)(s + 0x28);
        *(f32*)(t31 + 0x2C) = *(f32*)(s + 0x2C);
        *(f32*)(t31 + 0x30) = *(f32*)(s + 0x30);
        *(f32*)(t31 + 0x34) = *(f32*)(s + 0x34);
        *(f32*)(t31 + 0x38) = *(f32*)(s + 0x38);
        *(f32*)(t31 + 0x3C) = *(f32*)(s + 0x3C);
        *(f32*)(t31 + 0x40) = *(f32*)(s + 0x40);
        *(s32*)(t31 + 0x44) = *(s32*)(s + 0x44);
        *(s32*)(t31 + 0x48) = *(s32*)(s + 0x48);
    *(s32*)(t31 + 0x4C) = *(s32*)(s + 0x4C);
    *(s32*)(t31 + 0x50) = *(s32*)(s + 0x50);
    *(s32*)(t31 + 0x54) = *(s32*)(s + 0x54);
    *(s32*)(t31 + 0x58) = *(s32*)(s + 0x58);
        void* a28 = *(void**)(arg2 + 0x28);
        if (a28 != 0) {
            *(f32*)(t31 + 0x2C) = *(f32*)((char*)a28 + 0x2C);
            *(f32*)(t31 + 0x30) = *(f32*)((char*)a28 + 0x30);
        }
        fn_1_1BC5B4((Widget*)t31, (ScreenBC*)*(void**)(arg0 + 0x14), arg3);
        char* d28 = (char*)src28;
        *(f32*)(d28 + 0x34) = *(f32*)(t31 + 0x34);
        *(f32*)(d28 + 0x38) = *(f32*)(t31 + 0x38);
        *(f32*)(d28 + 0x3C) = *(f32*)(t31 + 0x3C);
    }
    void* src2C = *(void**)(arg0 + 0x2C);
    if (src2C != 0) {
        char* s = (char*)src2C;
        *(s32*)(t30 + 4) = *(s32*)(s + 4);
        *(s32*)(t30 + 8) = *(s32*)(s + 8);
        *(f32*)(t30 + 0xC) = *(f32*)(s + 0xC);
        *(f32*)(t30 + 0x10) = *(f32*)(s + 0x10);
        *(f32*)(t30 + 0x14) = *(f32*)(s + 0x14);
        *(s32*)(t30 + 0x18) = *(s32*)(s + 0x18);
        *(s32*)(t30 + 0x1C) = *(s32*)(s + 0x1C);
        *(s32*)(t30 + 0x20) = *(s32*)(s + 0x20);
        *(f32*)(t30 + 0x24) = *(f32*)(s + 0x24);
        *(f32*)(t30 + 0x28) = *(f32*)(s + 0x28);
        *(f32*)(t30 + 0x2C) = *(f32*)(s + 0x2C);
        *(f32*)(t30 + 0x30) = *(f32*)(s + 0x30);
        *(f32*)(t30 + 0x34) = *(f32*)(s + 0x34);
        *(f32*)(t30 + 0x38) = *(f32*)(s + 0x38);
        *(f32*)(t30 + 0x3C) = *(f32*)(s + 0x3C);
        *(f32*)(t30 + 0x40) = *(f32*)(s + 0x40);
        *(s32*)(t30 + 0x44) = *(s32*)(s + 0x44);
        *(u8*)(t30 + 0x48) = *(u8*)(s + 0x48);
        *(s32*)(t30 + 0x4C) = *(s32*)(s + 0x4C);
        *(s32*)(t30 + 0x50) = *(s32*)(s + 0x50);
        *(s32*)(t30 + 0x54) = *(s32*)(s + 0x54);
        void* a2C = *(void**)(arg2 + 0x2C);
        if (a2C != 0) {
            *(f32*)(t30 + 0x24) = *(f32*)((char*)a2C + 0x24);
            *(f32*)(t30 + 0x28) = *(f32*)((char*)a2C + 0x28);
            *(f32*)(t30 + 0x34) = *(f32*)((char*)a2C + 0x34);
            *(f32*)(t30 + 0x38) = *(f32*)((char*)a2C + 0x38);
        }
        fn_1_1BC8E4((Widget8E4*)t30, (Screen8E4*)*(void**)(arg0 + 0x14), arg3);
    }
    void* a30 = *(void**)(arg0 + 0x30);
    if (a30 != 0) {
        u8 flag = 0;
        void* t25 = *(void***)((char*)*(void**)(arg0 + 0x14) + 0x38);
        if ((arg3 == 0) && (fn_1_1A0578(a30) != 0)) {
            flag = 1;
        }
        ((u8*)t25)[0x24] = flag;
        if (((u8*)t25)[0x24] != 0) {
            fn_1_1C7BA8(a30);
        }
        void* a30b = *(void**)(arg2 + 0x30);
        if (a30b != 0) {
            void* f20 = *(void**)((char*)a30 + 0x20);
            fn_800A66FC((char*)f20 + 0x20);
            fn_800A6EE0((char*)f20 + 0x20, (char*)a30b + 0x34);
            fn_800A7450((char*)f20 + 0x20, *(f32*)((char*)a30b + 0x28), *(f32*)((char*)a30b + 0x2C), *(f32*)((char*)a30b + 0x30));
            f32 vf = *(f32*)((char*)a30b + 0x24);
            f32 vec[3];
            vec[0] = vf;
            vec[1] = vf;
            vec[2] = vf;
            fn_800A70F4((char*)f20 + 0x20, vec);
            void* slot = fn_1_1C7C8C(a30);
            void* objS = slot;
            ((void (*)(void*, u64))(*(void***)objS)[0x90 / 4])(objS, *(u64*)((char*)a30b + 0x48));
            void* slot2 = fn_1_1C7C8C(a30b);
            void* objS2 = slot2;
            f32 f31v = ((f32 (*)(void*))(*(void***)objS2)[0x8C / 4])(objS2);
            void* slot3 = fn_1_1C7C8C(a30);
            void* objS3 = slot3;
            ((void (*)(void*, f32))(*(void***)objS3)[0x88 / 4])(objS3, f31v);
        }
    }
    fn_1_1BCE8C(arg0);
    fn_1_1B8EB8(t30);
    fn_1_1B8EB8(t31);
    if (fn_80148708(arg0) != 0) {
        fn_1_1CAB38(lbl_1_bss_4FD8C, arg0);
    }
    f32 mtx2[16];
    fn_800A66FC(mtx2);
    fn_800A66FC(mtx2);
    ((void (*)(void**, f32*))*(void***)((char*)*arg1 + 0x88))(arg1, mtx2);
}

#ifdef PORT
extern "C" void fn_1_1BD77C(char* arg0) {
    u8 flag = 0;
    char* t31 = *(char**)(arg0 + 8);
    char* t27 = *(char**)(t31 + 0x20);
    if ((*(void**)(t27 + 0x58) != 0) && (fn_1_1B06CC(*(void**)(t27 + 0x58), fn_1_1A23AC()) == 0)) {
        flag = 1;
    }
    fn_1_1BDF74(t27);
    void** arr = *(char**)(t31 + 0x30) ? *(void***)(*(char**)(t31 + 0x30) + 0x10) : 0;
    void** out = *(char**)(arg0 + 0x30) ? *(void***)(*(char**)(arg0 + 0x30) + 0x10) : 0;
    if (arr != 0 && out != 0) {
        for (s32 i = *(s32*)(t31 + 0x34); i < *(s32*)(t31 + 0x34) + *(s32*)(t31 + 0x38); i++) {
            s32 row = i - *(s32*)(t31 + 0x34);
            void* e = arr[i];
            if (e == 0) continue;
            ((void (*)(void*, void*, void*, u8))(*(void***)e)[0x50 / 4])(e, out[row], arr[row], flag);
        }
    }
    char* inner = *(char**)(t31 + 0x30);
    void** arr2 = inner ? *(void***)(inner + 0x10) : 0;
    s32 cnt = inner ? *(s32*)(inner + 8) : 0;
    for (s32 i = 0; arr2 != 0 && i < cnt; i++) {
        u8 off = 0;
        char* e = (char*)arr2[i];
        if (e == 0) continue;
        if ((*(void**)(e + 0x68) == 0) || (fn_1_1B06CC(*(void**)(e + 0x68), fn_1_1A23AC()) == 0)) {
            off = 1;
        }
        fn_801486B4(e, off);
    }
    fn_1_1A349C();
}
#else
extern "C" void fn_1_1BD77C(char* arg0) {
    u8 flag = 0;
    char* t31 = *(char**)(arg0 + 8);
    char* t27 = *(char**)(t31 + 0x20);
    if ((*(void**)(t27 + 0x58) != 0) && (fn_1_1B06CC(*(void**)(t27 + 0x58), fn_1_1A23AC()) == 0)) {
        flag = 1;
    }
    fn_1_1BDF74(t27);
    for (s32 i = *(s32*)(t31 + 0x34); i < *(s32*)(t31 + 0x34) + *(s32*)(t31 + 0x38); i++) {
        s32 row = i - *(s32*)(t31 + 0x34);
        void** arr = *(void***)(*(char**)(t31 + 0x30) + 0x10);
        void** out = *(void***)(*(char**)(arg0 + 0x30) + 0x10);
        void* e = arr[i];
        ((void (*)(void*, void*, void*, u8))(*(void***)e)[0x50 / 4])(e, out[row], arr[row], flag);
    }
    s32 cnt = *(s32*)(*(char**)(t31 + 0x30) + 8);
    for (s32 i = 0; i < cnt; i++) {
        u8 off = 0;
        char* e = (*(char***)(*(char**)(t31 + 0x30) + 0x10))[i];
        if ((*(void**)(e + 0x68) == 0) || (fn_1_1B06CC(*(void**)(e + 0x68), fn_1_1A23AC()) == 0)) {
            off = 1;
        }
        fn_801486B4(e, off);
    }
    fn_1_1A349C();
}
#endif

#ifdef PORT
extern "C" void fn_1_1BD8B8(char* arg0) {
    void* t26 = *(void**)(arg0 + 8);
    void* list24 = *(void**)((char*)t26 + 0x24);
    void** arr = list24 ? *(void***)((char*)list24 + 0x10) : 0;
    void** oarr = *(char**)(arg0 + 0x30) ? *(void***)((char*)*(void**)(arg0 + 0x30) + 0x10) : 0;
    s32 cnt = list24 ? *(s32*)((char*)list24 + 8) : 0;
    for (s32 i = 0; arr != 0 && oarr != 0 && i < cnt; i++) {
        void* e = arr[i];
        void* other = oarr[i];
        if (e == 0 || other == 0) continue;
        if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AA70) == 0) {
            if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AB50) != 0) {
                void** vt = *(void***)e;
                ((void (*)(void*, void*))vt[0x50 / 4])(e, other);
            } else if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AB40) != 0) {
                void** vt = *(void***)e;
                ((void (*)(void*, void*))vt[0x50 / 4])(e, other);
            } else if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AB38) != 0) {
                void** vt = *(void***)e;
                ((void (*)(void*, void*))vt[0x50 / 4])(e, other);
            } else if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AB48) != 0) {
                void** vt = *(void***)e;
                ((void (*)(void*, void*))vt[0x50 / 4])(e, other);
            }
        }
    }
}
#else
extern "C" void fn_1_1BD8B8(char* arg0) {
    void* t26 = *(void**)(arg0 + 8);
    void* list24 = *(void**)((char*)t26 + 0x24);
    s32 cnt = *(s32*)((char*)list24 + 8);
    for (s32 i = 0; i < cnt; i++) {
        void* e = (*(void***)((char*)*(void**)((char*)t26 + 0x24) + 0x10))[i];
        void* other = (*(void***)((char*)*(void**)(arg0 + 0x30) + 0x10))[i];
        if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AA70) == 0) {
            if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AB50) != 0) {
                void** vt = *(void***)e;
                ((void (*)(void*, void*))vt[0x50 / 4])(e, other);
            } else if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AB40) != 0) {
                void** vt = *(void***)e;
                ((void (*)(void*, void*))vt[0x50 / 4])(e, other);
            } else if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AB38) != 0) {
                void** vt = *(void***)e;
                ((void (*)(void*, void*))vt[0x50 / 4])(e, other);
            } else if (fn_8005A5AC(e, *(s32*)lbl_1_bss_4AB48) != 0) {
                void** vt = *(void***)e;
                ((void (*)(void*, void*))vt[0x50 / 4])(e, other);
            }
        }
    }
}
#endif

extern "C" void fn_1_1BDA20(char* arg0) {
    if (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB48) != 0) {
        void* obj802 = lbl_80233CF8;
        u64 ret = ((u64 (*)(void*))(*(void***)obj802)[0x5C / 4])(obj802);
        void* obj2 = fn_1_1C7C8C(*(void**)(arg0 + 0x24));
        ((void (*)(void*, s64))(*(void***)obj2)[0x90 / 4])(obj2, -(s64)ret);
    }
}

static inline void notifyEv(void* obj) {
    s32 ev[3];
    ev[0] = 2;
    ev[1] = 0;
    ev[2] = lbl_1_bss_4AB7C;
    fn_8014F1B4(obj, ev, 0, 0, 0);
}

#ifdef PORT
extern "C" void fn_1_1BDAAC(void* arg0) {
    if (arg0 == 0) return;
    if ((fn_8005A5AC(arg0, lbl_1_bss_4AACC) == 0) && (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB50) == 0) && (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB40) == 0) && (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB38) == 0)) {
        if (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB48) != 0) {
            return;
        }
        void* t31 = *(void**)((char*)arg0 + 0x10);
        if ((fn_8005A5AC(t31, *(s32*)lbl_1_bss_4AB78) != 0) || (fn_8005A5AC(t31, *(s32*)lbl_1_bss_4AAB0) != 0)) {
            notifyEv(t31);
        }
    }
}
#else
extern "C" void fn_1_1BDAAC(void* arg0) {
    if ((fn_8005A5AC(arg0, lbl_1_bss_4AACC) == 0) && (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB50) == 0) && (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB40) == 0) && (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB38) == 0)) {
        if (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB48) != 0) {
            return;
        }
        void* t31 = *(void**)((char*)arg0 + 0x10);
        if ((fn_8005A5AC(t31, *(s32*)lbl_1_bss_4AB78) != 0) || (fn_8005A5AC(t31, *(s32*)lbl_1_bss_4AAB0) != 0)) {
            notifyEv(t31);
        }
    }
}
#endif

static inline void storeOut(s32* arg1, void* holder) {
    if (holder != 0) {
        *(u8*)(*(char**)arg1 + *(s32*)((char*)holder + 0x20)) = *(u8*)((char*)holder + 0x24);
    }
}

extern "C" void fn_1_1BDBC0(void* arg0, s32* arg1) {
    if ((fn_8005A5AC(arg0, lbl_1_bss_4AACC) != 0) || (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB50) != 0) || (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB40) != 0) || (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB38) != 0) || (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AB48) != 0)) {
        void* t6 = *(void**)((char*)arg0 + 0x14);
        storeOut(arg1, *(void**)((char*)t6 + 0x30));
        storeOut(arg1, *(void**)((char*)t6 + 0x34));
        storeOut(arg1, *(void**)((char*)t6 + 0x38));
    } else {
        if (fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AA70) != 0) {
            for (s32 i = 0; i < 4; i++) {
                void* e = *(void***)((char*)arg0 + 0x7C + i * 4);
                if ((e != 0) && (((u8*)e)[0x24] != 0)) {
                    void* t7 = *(void**)((char*)e + 0x14);
                    storeOut(arg1, *(void**)((char*)t7 + 0x30));
                    storeOut(arg1, *(void**)((char*)t7 + 0x34));
                    storeOut(arg1, *(void**)((char*)t7 + 0x38));
                }
            }
            return;
        }
        fn_8005A5AC(arg0, *(s32*)lbl_1_bss_4AA3C);
    }
}
