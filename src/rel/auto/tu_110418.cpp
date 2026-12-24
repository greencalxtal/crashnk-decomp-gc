// REL unit .text 0x110418..0x110ABC (auto/tu_110418.cpp): fn_1_110418 (name
// probe over lbl_1_data_166D8), fn_1_110590 (refcounted handle lookup) and
// fn_1_110730 (HUD object setup). Refcounts live at +4, the release check is
// (rc & 0x7FFFFF) == 0, as in rel_11458.cpp. Field offsets are from retail;
// the object shapes are not named, so the code goes through offset helpers.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
void fn_800590E4(void* p);
s32 fn_8003D81C(void* a, void* b);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_8005B9F8(void* list, void* value);
void* fn_8005BF04(void* table, void* key, char* name);
void* fn_8008CC54(void* pool);
void fn_80112E94(void* a, void* b);
void* fn_80134B3C(void* a);
void* fn_1_2186F4(void* p);
void* fn_1_392DC(void* base, u32 index);
u8 fn_1_59B60(void* a);
void* fn_1_68E30(void* pool, char* name, s32 a, void* d);
void fn_1_6C43C(void* p, s32 v);
void* fn_1_6EE4(void* g, char* name);
void fn_1_10FF40(void* self);
void fn_1_110ABC(void* p);

extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_B834;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_16CB0;
extern void* lbl_802336C4;
extern void* lbl_8023EBE8;
extern void* lbl_802413B0;
extern char lbl_1_data_166D8[];
extern char lbl_1_data_16840[];
}

static inline void* P(void* b, u32 off) { return *(void**)((char*)b + off); }
static inline void setP(void* b, u32 off, void* v) { *(void**)((char*)b + off) = v; }
static inline s32 W(void* b, u32 off) { return *(s32*)((char*)b + off); }
static inline void addref(void* o) {
    if (o) ++*(s32*)((char*)o + 4);
}
static inline void releaseRaw(void* o) {
    s32 c = --*(s32*)((char*)o + 4);
    if ((c & 0x7FFFFF) == 0) fn_800590E4(o);
}
static inline void release(void* o) {
    if (o) releaseRaw(o);
}

typedef void (*VFnI)(void*, s32);

extern "C" s32 fn_1_110418(void* unused, void* obj) {
    // unused: r3 is overwritten before the first read, only r4 (obj) is used.
    char* d = lbl_1_data_166D8;
    if (fn_8003D81C(obj, d + 0x124) == 0) return 5;
    if (fn_8003D81C(obj, d + 0x128) == 0 || fn_8003D81C(obj, d + 0x12C) == 0 ||
        fn_8003D81C(obj, d + 0x130) == 0)
        return 4;
    if (fn_8003D81C(obj, d + 0x134) == 0 || fn_8003D81C(obj, d + 0x138) == 0) return 1;
    if (fn_8003D81C(obj, d + 0x13C) == 0) return 6;
    if (fn_8003D81C(obj, d + 0x140) == 0) return 3;
    if (fn_8003D81C(obj, d + 0x144) == 0 || fn_8003D81C(obj, d + 0x148) == 0 ||
        fn_8003D81C(obj, d + 0x154) == 0)
        return 2;
    if (fn_8003D81C(obj, d + 0x158) == 0 || fn_8003D81C(obj, d + 0x160) == 0) return 0;
    return 0;
}

// out: handle slot written with a new reference (or NULL). unused: r4, not read.
extern "C" void fn_1_110590(void** out, void* unused, char* name) {
    void* a = fn_1_6EE4(lbl_1_bss_E78, name);
    void* c = fn_8005BF04(a, lbl_802336C4, lbl_1_data_16840);
    if (!(c && (fn_8005A5AC(c, lbl_802413B0) & 0xFF))) c = 0;
    void* spC = c;
    addref(spC);
    if (spC == 0) {
        *out = 0;
    } else {
        void* sp8 = P(spC, 0x14);
        addref(sp8);
        releaseRaw(a);
        *out = sp8;
        addref(*out);
        release(sp8);
        release(spC);
    }
}

extern "C" void fn_1_110730(void* self) {
    char* G = (char*)lbl_1_bss_28B0;
    if (W(G, 0x180) != 0 || W(G, 0x184) != 0) return;

    fn_1_10FF40(self);
    void* old8 = P(self, 8);
    void* M = P(lbl_1_bss_730, 0x6C);
    release(old8);
    setP(self, 8, fn_80134B3C(M));

    u8 t = fn_1_59B60(P(fn_1_392DC(lbl_1_bss_B834, 0), 0));
    char* name = lbl_1_data_166D8 + 0x180;
    if (t) name = lbl_1_data_166D8 + 0x174;
    // The retail call leaves r6 unset here: the 4th argument is garbage.
    setP(self, 0xC, fn_1_68E30(lbl_1_bss_16CB0, name, 1, 0));
    char* Y = (char*)P(P(self, 0xC), 0);
    Y[0x60] = 0;
    setP(self, 0x10, fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_166D8 + 0x18C, 1, Y));
    char* X = (char*)P(P(self, 0x10), 0);
    X[0x60] = 1;
    fn_1_6C43C(P(self, 0x10), 1);

    X = (char*)P(P(self, 0x10), 0);
    Y = (char*)P(P(self, 0xC), 0);
    char* A = (char*)P(X, 0x1C);
    char* B = (char*)P(A, 0x20);
    char* C1 = (char*)P(B, 0x10);
    char* D = (char*)P(C1, 0);
    char* E = (char*)P(D, 0x30);
    char* F = (char*)P(E, 0x10);
    void* r28 = P(F, (u32)W(X, 0x54) * 4);
    addref(r28);
    release(P(Y, 0xCC));
    setP(Y, 0xCC, r28);

    X = (char*)P(P(self, 0x10), 0);
    Y = (char*)P(P(self, 0xC), 0);
    addref(X);
    release(P(Y, 0xD0));
    setP(Y, 0xD0, X);

    fn_80112E94(P(self, 8), P(P(self, 0x10), 0));

    void* sp8 = 0;
    fn_1_110590(&sp8, self, lbl_1_data_166D8 + 0xD8);
    void* S1 = sp8;

    void* r30 = S1;
    if (!(r30 && (fn_8005A5AC(r30, lbl_8023EBE8) & 0xFF))) r30 = 0;

    void* T = fn_8008CC54(P(lbl_1_bss_730, 0x6C));
    VFnI vf = *(VFnI*)((char*)P(T, 0) + 0x74);
    vf(T, 0);
    fn_8005B9F8(P(r30, 0x20), T);

    void* U = fn_1_2186F4(P(lbl_1_bss_730, 0x6C));
    fn_80112E94(U, S1);
    if (P(self, 8)) {
        fn_80112E94(P(self, 8), U);
        fn_1_110ABC(self);
    }
    release(U);
    release(T);
    release(S1);
}
