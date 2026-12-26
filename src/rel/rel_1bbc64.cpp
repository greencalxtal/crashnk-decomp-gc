// REL unit .text 0x1BBC64..0x1BBF64 + 0x1BBF64..0x1BC1E0: overlay
// show/hide (arg0: ctx at +0xC, screen at +0x10 with +0/+4 children
// and +0x68, callback at +0x14, arg at +0x18, shown byte at +0x1C).
//   fn_1_1BBC64(arg0, arg1, arg2): fn_1_106D8(*lbl_1_bss_4604, 0),
//     stores arg1/arg2 at +0x14/+0x18, fn_8016680C(+0xC, arg0),
//     interns the name strings in the lbl_1_data_25500 table at
//     +0xEC/+0xF8 into stack slots, three fn_80166BCC links and two
//     fn_80166B24 unlinks between +0xC and the screen children,
//     byte 1 at lbl_1_bss_5F658, vtable slot 19 (+0x4C) call on
//     screen+0x68, fn_80056688(table+0x104) index word (0 when null
//     or fn_8005A5AC(lbl_80233D30) is 0) stored as 2 at
//     screen+0x68 + word, fn_1_1BFC38/fn_1_1BFBC8 on screen+4 with
//     the addref'd screen+0, fn_1_1A456C/fn_1_1A6950(screen), shown
//     byte 1, string releases (fn_8006BD54(block, header)).
//   fn_1_1BBF64(arg0): hide: fn_1_1CA9EC(*lbl_1_bss_4FD8C) when its
//     +4 word is nonzero, shown byte 0, the +0x14 callback called
//     with +0x18 then cleared, fn_1_1A4570(screen), interned strings
//     (lbl_1_data_255EC, lbl_1_data_255F8), three fn_80166BF0 links,
//     byte 0 at lbl_1_bss_5F658, two fn_80166B74 unlinks,
//     fn_1_1BFC38, fn_80166874(+0xC, arg0), fn_1_106D8(..., 1),
//     string releases.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern char lbl_1_data_25500[];
extern char lbl_1_data_255EC[];
extern char lbl_1_data_255F8[];
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_4FD8C;
extern u8 lbl_1_bss_5F658;
extern u32 lbl_802333A8;
extern s32 lbl_80233D30;
void fn_1_106D8(void* ctx, s32 flag);
void* fn_800468DC(u32 pool, const char* text);
u32 fn_80046988(s32 size);
u32 fn_8004679C(u32 self);
void fn_8006BD54(void* block, void* header);
void fn_800590E4(void* p);
void* fn_80056688(void* meta, const char* name);
u8 fn_8005A5AC(void* p, s32 v);
void fn_1_1CA9EC(void* a);
void fn_8016680C(void* a, void* b);
void fn_80166874(void* a, void* b);
void fn_80166BCC(void* a, void* b, void* c);
void fn_80166BF0(void* a, void* b, void* c);
void fn_80166B24(void* a, void* b);
void fn_80166B74(void* a, void* b);
void fn_1_1BFC38(void* a, void** b);
void fn_1_1BFBC8(void* a, void** b);
void fn_1_1A456C(void* a);
void fn_1_1A4570(void* a);
void fn_1_1A6950(void* a);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct ScreenChild {
    RefObj* f0;  // 0x00 screen
    void* f4;    // 0x04 container
    void* f8;    // 0x08
    u8 padC[0x5C];
    void* f68;   // 0x68
};

struct Screen {
    void* f0;    // 0x00
    void* f4;    // 0x04
    u8 pad8[0x60];
    void* f68;   // 0x68
};

typedef void (*Callback)(void* arg);

struct Overlay {
    u8 pad0[0xC];
    void* fC;        // 0x0C
    u8 pad10[4];     // 0x10 screen pointer (seen via screenOf)
    Callback f14;    // 0x14
    void* f18;       // 0x18
    u8 b1C;          // 0x1C
    u8 pad1D[3];
};

static inline void* internOrNull(const char* name) {
    if (name == 0) {
        return 0;
    }
    if (lbl_802333A8 == 0) {
        u32 v = fn_80046988(0x10);
        if (v != 0) {
            v = fn_8004679C(v);
        }
        lbl_802333A8 = v;
    }
    return fn_800468DC(lbl_802333A8, name);
}

static inline void releaseStr(char* s) {
    if (s != 0) {
        char* h = s - 8;
        s32 c = *(s32*)(h + 4) - 1;
        *(s32*)(h + 4) = c;
        if (c == 0) {
            fn_8006BD54(*(void**)h, h);
        }
    }
}

static inline Screen* screenOf(Overlay* o) {
    return *(Screen**)((char*)o + 0x10);
}

extern "C" void fn_1_1BBC64(Overlay* arg0, void* arg1, void* arg2) {
    fn_1_106D8(lbl_1_bss_4604, 0);
    arg0->f14 = (Callback)arg1;
    arg0->f18 = arg2;
    fn_8016680C(arg0->fC, arg0);
    char* s1 = (char*)internOrNull(lbl_1_data_25500 + 0xEC);
    char* s2 = (char*)internOrNull(lbl_1_data_25500 + 0xF8);
    Screen* scr = screenOf(arg0);
    fn_80166BCC(arg0->fC, s1, scr->f68);
    fn_80166BCC(arg0->fC, scr->f68, ((ScreenChild*)scr->f4)->f8);
    fn_80166BCC(arg0->fC, ((ScreenChild*)scr->f4)->f8, s2);
    fn_80166B24(arg0->fC, scr->f68);
    fn_80166B24(arg0->fC, ((ScreenChild*)scr->f4)->f8);
    lbl_1_bss_5F658 = 1;
    void* node = scr->f68;
    void** vt = *(void***)node;
    void* res19 = ((void* (*)(void*))vt[0x4C / 4])(node);
    void* var = fn_80056688(res19, lbl_1_data_25500 + 0x104);
    if ((var == 0) || (fn_8005A5AC(var, lbl_80233D30) == 0)) {
        var = 0;
    }
    s32 off = *(s32*)((char*)var + 8);
    *(s32*)((char*)node + off) = 2;
    RefObj* r1 = (RefObj*)scr->f0;
    if (r1 != 0) {
        r1->refs = r1->refs + 1;
    }
    fn_1_1BFC38(scr->f4, (void**)&r1);
    if (r1 != 0) {
        r1->refs = r1->refs - 1;
        if ((r1->refs & 0x7FFFFF) == 0) {
            fn_800590E4(r1);
        }
    }
    RefObj* r2 = (RefObj*)scr->f0;
    if (r2 != 0) {
        r2->refs = r2->refs + 1;
    }
    fn_1_1BFBC8(scr->f4, (void**)&r2);
    if (r2 != 0) {
        r2->refs = r2->refs - 1;
        if ((r2->refs & 0x7FFFFF) == 0) {
            fn_800590E4(r2);
        }
    }
    fn_1_1A456C(scr);
    fn_1_1A6950(scr);
    arg0->b1C = 1;
    releaseStr(s2);
    releaseStr(s1);
}

extern "C" void fn_1_1BBF64(Overlay* arg0) {
    if (*(s32*)((char*)lbl_1_bss_4FD8C + 4) != 0) {
        fn_1_1CA9EC(lbl_1_bss_4FD8C);
    }
    arg0->b1C = 0;
    Callback cb = arg0->f14;
    if (cb != 0) {
        cb(arg0->f18);
        arg0->f14 = 0;
    }
    arg0->f18 = 0;
    Screen* scr = screenOf(arg0);
    fn_1_1A4570(scr);
    char* s1 = (char*)internOrNull(lbl_1_data_255EC);
    char* s2 = (char*)internOrNull(lbl_1_data_255F8);
    fn_80166BF0(arg0->fC, s1, scr->f68);
    fn_80166BF0(arg0->fC, scr->f68, ((ScreenChild*)scr->f4)->f8);
    fn_80166BF0(arg0->fC, ((ScreenChild*)scr->f4)->f8, s2);
    lbl_1_bss_5F658 = 0;
    fn_80166B74(arg0->fC, scr->f68);
    fn_80166B74(arg0->fC, ((ScreenChild*)scr->f4)->f8);
    RefObj* r1 = (RefObj*)scr->f0;
    if (r1 != 0) {
        r1->refs = r1->refs + 1;
    }
    fn_1_1BFC38(scr->f4, (void**)&r1);
    if (r1 != 0) {
        r1->refs = r1->refs - 1;
        if ((r1->refs & 0x7FFFFF) == 0) {
            fn_800590E4(r1);
        }
    }
    fn_80166874(arg0->fC, arg0);
    fn_1_106D8(lbl_1_bss_4604, 1);
    releaseStr(s2);
    releaseStr(s1);
}
