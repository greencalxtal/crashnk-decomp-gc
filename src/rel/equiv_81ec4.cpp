// REL unit .text 0x81EC4..0x82618 (hot census function, game progression):
// fn_1_81EC4, the per-frame progression/notification update. It sweeps the
// three notification string lists of the current entry (unk20/24/28 of the
// 0x2C-stride table at +0x34) when a countdown expires, matches each token
// against the configured names (lbl_1_data_EB5C) and reports changed entries
// through fn_1_85D18; a pending event then fills the 0x44-byte command
// descriptor and is dispatched with fn_1_27180/fn_1_121C4.
// Every field offset, call argument and branch was read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_081ec4.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and
// branch structure; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define U(p, o) (*(u8*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
// entry table at +0x34: base pointer +0x8, 0x2C-byte entries
#define TBL(g, k, off) (*(void**)((u8*)P(P((g), 0x34), 0x8) + (k) * 0x2C + (off)))

struct Entry {
    u8 pad00[0x20];
    void* f20;
    void* f24;
    void* f28;
};

struct Cmd {
    s32 f00, f04, f08, f0C, f10, f14, f18, f1C, f20, f24, f28, f2C;
    s8 f30;
    u8 pad31[3];
    s32 f34;
    s8 f38, f39;
    u8 pad3A[2];
    s32 f3C;
    s8 f40;
    u8 pad41[3];
};

extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_28B0;
extern "C" s32 lbl_1_bss_4604;
extern "C" void* lbl_1_bss_46584;
extern "C" s32 lbl_1_bss_8904;
extern "C" s32 lbl_1_bss_967C;
extern "C" char lbl_1_data_EB5C[];
extern "C" char lbl_1_data_EDF0[];
extern "C" u8 lbl_1_rodata_180[];

extern "C" void fn_1_121C4(s32 a);
extern "C" void fn_1_13A3B0(u8* dst, void* src, s32 max, s32 n);
extern "C" void fn_1_27180(s32 a, s32 b, void* cmd, s32 c, s32 d, s32 e, s32 f);
extern "C" void* fn_1_2D83C(s32 a, s32 b);
extern "C" u8 fn_1_85D18(void* a, u8* s, s32 b);
extern "C" void fn_1_944E4(s32 a, s32 b);
extern "C" s32 fn_1_AE560(s32 a);
extern "C" void fn_1_8683C(s32 a);
extern "C" char* strchr(const char* s, int c);
extern "C" int strcmp(const char* a, const char* b);
extern "C" unsigned int strlen(const char* s);

extern "C" void fn_1_81EC4(void* g) {
    u8 b1[0x40];
    u8 b2[0x40];
    u8 b3[0x40];
    u8 b4[0x40];
    Cmd cmd;

    if (W(P(lbl_1_bss_84C0, 0x10), 0xC) < 0x1388U &&
        lbl_1_rodata_180[W(lbl_1_bss_27C0, 0x124)] != 0) {
        u8 ok1 = 1, ok2 = 1, ok3 = 1, ok4 = 1, ok5 = 1;
        s32 st = W(lbl_1_bss_28B0, 0x17C);
        if (!((u32)(st - 0x11) <= 1U))
            ok5 = 0;
        if (ok5 == 0 && st != 0x10)
            ok4 = 0;
        if (ok4 == 0 && st != 0xF)
            ok3 = 0;
        if (ok3 == 0 && st != 0xE)
            ok2 = 0;
        if (ok2 == 0 && st != 0x13)
            ok1 = 0;
        if (ok1 != 0) {
            char* s = lbl_1_data_EDF0;
            u8 hit = 0;
            while (s != 0) {
                char* semi = strchr(s, ';');
                s32 n;
                if (semi != 0) {
                    n = semi - s;
                    fn_1_13A3B0(b1, s, 0x40, n);
                    if (n < 0x40)
                        b1[n] = 0;
                    s = semi + 1;
                } else {
                    fn_1_13A3B0(b1, s, 0x40, strlen(s));
                    s = 0;
                }
                if (strcmp((char*)b1, lbl_1_data_EB5C) == 0 || (s8)b1[0] == 0)
                    break;
                {
                    u8 nhit = 0;
                    if (fn_1_85D18(P(g, 0x18), b1, 0) != 0 || hit != 0)
                        nhit = 1;
                    hit = nhit;
                }
            }
        }
    }
    if (S(g, 0x198) == 0 && S(g, 0x188) != 0) {
        u8 ok1 = 1, ok2 = 1, ok3 = 1, ok4 = 1, ok5 = 1;
        s32 st = W(lbl_1_bss_28B0, 0x17C);
        if (!((u32)(st - 0x11) <= 1U))
            ok5 = 0;
        if (ok5 == 0 && st != 0x10)
            ok4 = 0;
        if (ok4 == 0 && st != 0xF)
            ok3 = 0;
        if (ok3 == 0 && st != 0xE)
            ok2 = 0;
        if (ok2 == 0 && st != 0x13)
            ok1 = 0;
        if (ok1 != 0 && S(g, 0xA8) != -1)
            S(g, 0x198) = 0x5DC;
    }
    {
        s32 timer = S(g, 0x198);
        if (timer > 0) {
            S(g, 0x198) = timer - S(P(lbl_1_bss_84C0, 0x4), 0x8);
            if (S(g, 0x198) <= 0) {
                void* o = fn_1_2D83C(lbl_1_bss_967C, 0);
                fn_1_944E4((s32)P(o, 0x78), 0);
                {
                    s32 k = S(g, 0xA8);
                    u8 hit = 0;
                    s32 kind = S(g, 0x188);
                    S(g, 0x19C) = kind;
                    S(g, 0x198) = 0;
                    if ((kind < 6 && kind >= 3)) {
                        {
                            char* s = (char*)((Entry*)((u8*)P(P(g, 0x34), 0x8)))[k].f24;
                            while (s != 0) {
                                char* semi = strchr(s, ';');
                                s32 n;
                                if (semi != 0) {
                                    n = semi - s;
                                    fn_1_13A3B0(b2, s, 0x40, n);
                                    if (n < 0x40)
                                        b2[n] = 0;
                                    s = semi + 1;
                                } else {
                                    fn_1_13A3B0(b2, s, 0x40, strlen(s));
                                    s = 0;
                                }
                                if (strcmp((char*)b2, lbl_1_data_EB5C) == 0 || (s8)b2[0] == 0)
                                    break;
                                {
                                    u8 nhit = 0;
                                    if (fn_1_85D18(P(g, 0x18), b2, 0) != 0 || hit != 0)
                                        nhit = 1;
                                    hit = nhit;
                                }
                            }
                        }
                    } else if ((kind < 6 && kind >= 1) ||
                               (kind >= 6 && kind < 0x10 && kind >= 0xB)) {
                        {
                            u8 hit20 = 0;
                            char* s = (char*)((Entry*)((u8*)P(P(g, 0x34), 0x8)))[k].f20;
                            while (s != 0) {
                                char* semi = strchr(s, ';');
                                s32 n;
                                if (semi != 0) {
                                    n = semi - s;
                                    fn_1_13A3B0(b4, s, 0x40, n);
                                    if (n < 0x40)
                                        b4[n] = 0;
                                    s = semi + 1;
                                } else {
                                    fn_1_13A3B0(b4, s, 0x40, strlen(s));
                                    s = 0;
                                }
                                if (strcmp((char*)b4, lbl_1_data_EB5C) == 0 || (s8)b4[0] == 0)
                                    break;
                                {
                                    u8 nhit = 0;
                                    if (fn_1_85D18(P(g, 0x18), b4, 0) != 0 || hit20 != 0)
                                        nhit = 1;
                                    hit20 = nhit;
                                }
                            }
                        }
                    } else if (kind >= 6 && kind < 0xB) {
                        {
                            char* s = (char*)((Entry*)((u8*)P(P(g, 0x34), 0x8)))[k].f28;
                            while (s != 0) {
                                char* semi = strchr(s, ';');
                                s32 n;
                                if (semi != 0) {
                                    n = semi - s;
                                    fn_1_13A3B0(b3, s, 0x40, n);
                                    if (n < 0x40)
                                        b3[n] = 0;
                                    s = semi + 1;
                                } else {
                                    fn_1_13A3B0(b3, s, 0x40, strlen(s));
                                    s = 0;
                                }
                                if (strcmp((char*)b3, lbl_1_data_EB5C) == 0 || (s8)b3[0] == 0)
                                    break;
                                {
                                    u8 nhit = 0;
                                    if (fn_1_85D18(P(g, 0x18), b3, 0) != 0 || hit != 0)
                                        nhit = 1;
                                    hit = nhit;
                                }
                            }
                        }
                    }
                    S(g, 0x188) = 0;
                }
            } else {
                void* o = fn_1_2D83C(lbl_1_bss_967C, 0);
                if (o != 0)
                    fn_1_944E4((s32)P(o, 0x78), 1);
            }
        }
    }
    if (S(g, 0x18C) != -1) {
        s32 idx = S(g, 0x190);
        if (idx != -1 && U(lbl_1_bss_46584, 0xB0) == 0 && U(g, 0x195) != 0) {
            {
                s32 id = fn_1_AE560((s32)TBL(g, idx, 0x8));
                s32 ev = S(g, 0x18C);
                cmd.f00 = 0;
                cmd.f04 = id;
                cmd.f08 = 0;
                cmd.f0C = ev;
                cmd.f10 = 0;
                cmd.f14 = 0;
                cmd.f18 = 0xA;
                cmd.f1C = 0xA;
                cmd.f20 = 0xA;
                cmd.f24 = 0;
                cmd.f28 = 0;
                cmd.f2C = 0;
                cmd.f30 = 1;
                cmd.f34 = -1;
                cmd.f38 = 0;
                cmd.f39 = 0;
                cmd.f3C = 0;
                cmd.f40 = 0;
                fn_1_27180(lbl_1_bss_8904, id, &cmd, 1, 0xA, 0, ev);
                fn_1_121C4(lbl_1_bss_4604);
                if (id == 0x14 && S(g, 0x18C) == 4) {
                    U(g, 0x1F8) = 1;
                    U(g, 0x1F9) = 0;
                }
                S(g, 0xA8) = S(g, 0x190);
                S(g, 0x190) = -1;
                S(g, 0x18C) = -1;
                U(g, 0x195) = 0;
                return;
            }
        }
        if (S(g, 0x18C) != -1 && S(g, 0x190) != -1 &&
            U(lbl_1_bss_46584, 0xB0) == 0 && U(g, 0x195) == 0)
            U(g, 0x194) = 1;
    }
    fn_1_8683C(W(g, 0x14));
}
