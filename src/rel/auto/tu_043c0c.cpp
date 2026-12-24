// main_rel unit .text 0x43C0C-0x441E4
#include "global.h"

extern "C" {
struct RaceConfig {
    s32 f00, mode, sub, cpuCount, mask, f14, f18, f1C, f20, f24, f28;
    u8 f2C;
    s32 f30;
    u8 f34, f35;
    s32 f38;
    u8 f3C;
};
struct RaceRequest {
    s32 level;
    RaceConfig cfg;
};

extern char lbl_1_data_5BA8[];
extern char lbl_1_bss_E4E8[];
extern void* lbl_1_bss_950[];
extern void* lbl_1_bss_27C0[];
extern void* lbl_1_bss_28B0[];
extern void* lbl_1_bss_B834[];
extern void* lbl_1_bss_1ED2C[];
s32 fn_1_4B37C(const char* a, s32 b);
u8 fn_1_4B5BC(const char* a, s32 b);
void fn_1_44488(const char* a, const char* b);
void fn_1_80B18(void* manager);
void fn_1_808B8(void* manager);
u8 fn_1_80D80(void* manager, s32 a, s32 b);
void fn_1_80DD0(void* manager, s32 a, s32 n, s32* args);
s32 fn_1_80310(void* manager, s32 a);
void* fn_1_39360(void* a, u32 i);
s32 fn_1_44A1C(s32 a);
s32 fn_1_44CD0(s32 a);
s32 fn_1_45300(const char* key);
void fn_1_9550(void* a, void* b);

// Field by field: retail leaves the padding bytes of the destination untouched.
static inline void CopyRequest(RaceRequest* dst, const RaceRequest& src) {
    dst->level = src.level;
    dst->cfg.f00 = src.cfg.f00;
    dst->cfg.mode = src.cfg.mode;
    dst->cfg.sub = src.cfg.sub;
    dst->cfg.cpuCount = src.cfg.cpuCount;
    dst->cfg.mask = src.cfg.mask;
    dst->cfg.f14 = src.cfg.f14;
    dst->cfg.f18 = src.cfg.f18;
    dst->cfg.f1C = src.cfg.f1C;
    dst->cfg.f20 = src.cfg.f20;
    dst->cfg.f24 = src.cfg.f24;
    dst->cfg.f28 = src.cfg.f28;
    dst->cfg.f2C = src.cfg.f2C;
    dst->cfg.f30 = src.cfg.f30;
    dst->cfg.f34 = src.cfg.f34;
    dst->cfg.f35 = src.cfg.f35;
    dst->cfg.f38 = src.cfg.f38;
    dst->cfg.f3C = src.cfg.f3C;
}

s32 fn_1_43C0C(void) {
    char* base = lbl_1_data_5BA8;
    char* bss = lbl_1_bss_E4E8;
    s32& track = *(s32*)(bss + 0x4E4);
    s32& mode = *(s32*)(bss + 0x4DC);
    s32& sub = *(s32*)(bss + 0x4E0);

    track = fn_1_4B37C(base + 0x108, 0);
    *(s32*)(bss + 0x4E8) = fn_1_4B37C(base + 0x110, 0);
    fn_1_44488(base + 0x11C, base + 0x128);

    s32 cpus = 8 - *(s32*)((char*)lbl_1_bss_B834[0] + 0xF0);
    if (mode == 1 || mode == 3 || mode == 4) {
        cpus = 0;
    } else if (mode == 0) {
        if ((u32)(sub - 4) <= 2 || sub == 0) {
            cpus = 0;
        }
    } else if (mode == 6) {
        cpus = 0;
    }
    if (cpus > 0) {
        fn_1_80B18(lbl_1_bss_1ED2C[0]);
    }
    fn_1_808B8(lbl_1_bss_1ED2C[0]);
    if (fn_1_80D80(lbl_1_bss_1ED2C[0], mode, sub)) {
        s32 name = fn_1_4B37C(base + 0x134, 0);
        s32 args[3];
        args[0] = fn_1_4B37C(base + 0x140, 0);
        args[1] = fn_1_4B37C(base + 0x14C, 0);
        args[2] = track;
        fn_1_80DD0(lbl_1_bss_1ED2C[0], name, 3, args);
    }

    RaceRequest req;
    req.level = *(s32*)(bss + 0x4E8);
    req.cfg.f00 = track;
    req.cfg.mode = mode;
    req.cfg.sub = sub;
    req.cfg.cpuCount = cpus;
    req.cfg.mask = 0;
    req.cfg.f14 = 10;
    req.cfg.f18 = 10;
    req.cfg.f1C = 10;
    req.cfg.f20 = 0;
    req.cfg.f24 = 0;
    req.cfg.f28 = 0;
    req.cfg.f2C = 1;
    req.cfg.f30 = -1;
    req.cfg.f34 = 0;
    req.cfg.f35 = 0;
    req.cfg.f38 = 0;
    req.cfg.f3C = 0;

    u32 mask = 0;
    if (fn_1_4B5BC(base + 0x158, 0)) {
        if (*((u8*)lbl_1_bss_950[0] + 0x369)) {
            mask |= 0x1E;
        } else {
            char* players = (char*)lbl_1_bss_B834[0];
            for (s32 i = 0; i < *(s32*)(players + 0xF0); i++) {
                mask |= 1 << *(s32*)((char*)fn_1_39360(players, i) + 4);
            }
        }
    }
    req.cfg.mask = mask;

    switch (mode) {
    case 0:
        if (sub == 5) {
            req.cfg.f28 = fn_1_80310(lbl_1_bss_1ED2C[0], track);
        }
        break;
    case 4:
        req.cfg.f2C = fn_1_4B5BC(base + 0x168, 0);
        req.cfg.f30 = fn_1_44A1C(0);
        switch (sub) {
        case 12:
            req.cfg.f20 = fn_1_45300(base + 0x178);
            req.cfg.f28 = fn_1_45300(base + 0x184) * 60;
            break;
        case 13:
            req.cfg.f28 = fn_1_45300(base + 0x184) * 60;
            req.cfg.f24 = fn_1_45300(base + 0x190);
            break;
        case 14:
        case 17:
            req.cfg.f28 = fn_1_45300(base + 0x184) * 60;
            break;
        case 15:
            req.cfg.f28 = fn_1_45300(base + 0x184) * 60;
            req.cfg.f20 = fn_1_45300(base + 0x178);
            req.cfg.f34 = fn_1_4B5BC(base + 0x19C, 0);
            if (req.cfg.f34) {
                req.cfg.mask = mask | 0x20;
            }
            break;
        case 16:
            req.cfg.f28 = fn_1_45300(base + 0x184) * 60;
            req.cfg.f20 = fn_1_45300(base + 0x178);
            break;
        }
        break;
    case 3:
        req.cfg.f30 = fn_1_44CD0(0);
        if (sub == 11) {
            req.cfg.f1C = fn_1_4B37C(base + 0x1A8, 0);
        }
        break;
    }

    CopyRequest((RaceRequest*)((char*)lbl_1_bss_28B0[0] + 0x98), req);
    if (*((u8*)lbl_1_bss_950[0] + 0x369)) {
        char* race = (char*)lbl_1_bss_27C0[0];
        RaceRequest demo;
        demo.level = 0;
    demo.cfg.f00 = 0x1C;
    demo.cfg.mode = 7;
    demo.cfg.sub = -1;
    demo.cfg.cpuCount = 0;
    demo.cfg.mask = mask;
    demo.cfg.f14 = 10;
    demo.cfg.f18 = 10;
    demo.cfg.f1C = 10;
    demo.cfg.f20 = 0;
    demo.cfg.f24 = 0;
    demo.cfg.f28 = 0;
    demo.cfg.f2C = 1;
    demo.cfg.f30 = req.cfg.f30;
    demo.cfg.f34 = 0;
    demo.cfg.f35 = 0;
    demo.cfg.f38 = 0;
    demo.cfg.f3C = 0;
        CopyRequest((RaceRequest*)(race + 0x90), demo);
        fn_1_9550(*(void**)(race + 0x118), race + 0x48);
    } else {
        char* race = (char*)lbl_1_bss_27C0[0];
        CopyRequest((RaceRequest*)(race + 0x90), req);
        fn_1_9550(*(void**)(race + 0x118), race + 0x48);
    }
    return 1;
}
}
