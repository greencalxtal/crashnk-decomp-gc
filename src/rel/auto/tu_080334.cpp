// REL unit .text 0x80334..0x80894: applies a finished event to the progression
// state (fn_1_80334) and two accessors.

#include "rel/progress_state.h"

struct Info {
    u8 pad0[0x15];
    u8 x15;
};

struct Player {
    u8 pad0[8];
    u8 x8;
    u8 pad9[0x38 - 9];
    u32 x38;
    u8 pad3C[0x7C - 0x3C];
    Info* x7C;
    u8 pad80[0x130 - 0x80];
    u32 x130;
    u8 pad134[4];
    u8 x138;
    u8 x139;
    u8 x13A;
    u8 pad13B[0x158 - 0x13B];
    Player* x158;
};

struct Scene {
    u8 pad0[0x3C];
    u8 x3C;
};

struct World {
    u8 pad0[0x10];
    Scene* x10;
};

struct Race {
    u8 pad0[0x18];
    u32 x18;
};

extern "C" {
extern World* lbl_1_bss_84C0;
extern Race* lbl_1_bss_36DB4;
extern void* lbl_1_bss_53058;

s32 fn_1_57474(void* o);
void fn_1_85798(void* p, s32 a, s32 type, Player* player);
void fn_1_808DC(Self* self, s32 a, s32 type, s32 kind);
u8 fn_1_8AAF8(void* p);
s32 fn_1_8AAA8(void* p, s32 id);
void fn_1_855F4(void* p, s32 a, Player* player);
u8 fn_1_80D80(Self* self, s32 mode, s32 type);
void fn_1_80E00(Self* self, s32 id, s32 value, u8 keep);
s32 fn_1_89A1C(void* p, s32 slot);
void* fn_1_258D0(void* a);
void fn_1_25AC4(void* a, int b);
void* fn_1_258D8(void* a);
void fn_1_2614C(void* a, int b);
u8 fn_1_86B08(void* p, s32 idx);
s32 fn_1_AE5EC(s32 a);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
u8 fn_1_87758(void* a, char* name);
void fn_1_87878(void* a);
void fn_1_1D4984(void* a);
u8 fn_1_811B8(Self* self);
}

// fn_1_80114, inlined by retail
static inline void CheckGhost(Self* self, char* name, char* strings) {
    if (fn_1_87758(self->x38, name)) {
        if (strncmp(strings + 0x18C, name, 11) == 0 ||
            strncmp(strings + 0x198, name, 13) == 0) {
            fn_1_1D4984(lbl_1_bss_53058);
        }
    }
    fn_1_87878(self->x38);
}

extern "C" {
void fn_1_80334(Self* self, s32 a, s32 mode, s32 type, Player* player) {
    char* strings = lbl_1_data_EA78;
    if (player->x158 && mode == 0) {
        if (type == 1) {
            if (player->x38 & 2) {
                if (player->x158->x7C->x15 && fn_1_57474(player->x158) == 1) {
                    return;
                }
            } else {
                if ((player->x158->x38 & 2) && fn_1_57474(player) == 1) {
                    self->x188 = 0;
                    fn_1_85798(self->x10, a, type, player);
                    self->x183 = 1;
                    fn_1_808DC(self, a, type, 0);
                    return;
                }
            }
        } else if (type == 3) {
            if (fn_1_8AAF8(self->x30)) {
                if (player->x38 & 2) {
                    if (player->x158->x7C->x15 && fn_1_8AAA8(self->x30, player->x158->x8 - 1) == 1) {
                        return;
                    }
                } else {
                    if ((player->x158->x38 & 2) && fn_1_8AAA8(self->x30, player->x8 - 1) == 1) {
                        self->x183 = 1;
                        fn_1_855F4(self->x10, self->x30->xC4, player);
                        fn_1_808DC(self, self->x30->xC4 + 2, type, 0);
                        return;
                    }
                }
            }
        }
    }
    if (!(player->x38 & 2)) {
        return;
    }
    if (fn_1_80D80(self, mode, type)) {
        u8 id = player->x8;
        s32 place = fn_1_57474(player);
        fn_1_80E00(self, id - 1, place - 1, 1);
    }
    self->x188 = 0;
    switch (mode) {
    case 2:
        if (type == 10) {
            self->x183 = fn_1_811B8(self);
        } else {
            self->x183 = 0;
        }
        break;
    case 0:
        if (type != 3) {
            fn_1_85798(self->x10, a, type, player);
        }
        switch (type) {
        case 1:
            if (fn_1_57474(player) <= 3) {
                self->x183 = 1;
            }
            if (fn_1_57474(player) == 1) {
                self->x183 = 1;
                fn_1_808DC(self, a, type, 0);
            }
            self->x1F9 = fn_1_57474(player) == 1;
            break;
        case 4:
            if (fn_1_57474(player) == 1) {
                self->x183 = 0;
                fn_1_808DC(self, a, type, 0);
            }
            self->x1F9 = fn_1_57474(player) == 1;
            break;
        case 6: {
            s32 kind = fn_1_89A1C(self->x20, a);
            if (kind) {
                fn_1_808DC(self, a, type, kind);
            } else {
                self->x1A4 = 3;
                self->x188 = 0;
                self->x1A0 = 0;
            }
            self->x183 = 0;
            Scene* scene = lbl_1_bss_84C0->x10;
            fn_1_25AC4(fn_1_258D0(lbl_1_bss_84C0), 0);
            fn_1_2614C(fn_1_258D8(lbl_1_bss_84C0), 0);
            scene->x3C = 1;
            break;
        }
        case 2:
            if (fn_1_57474(player) == 1 && player->x138 && player->x139 && player->x13A) {
                self->x183 = 1;
                fn_1_808DC(self, a, type, 0);
            }
            break;
        case 5:
            if (player->x130 == lbl_1_bss_36DB4->x18) {
                fn_1_808DC(self, a, type, 0);
            }
            break;
        case 3:
            break;
        default:
            self->x183 = 0;
            break;
        }
        break;
    case 1:
        if (type == 7) {
            if (fn_1_86B08(self->x3C, a)) {
                char name[0x50];
                fn_1_13A2DC(name, 0x50, strings + 0x1A8, fn_1_AE5EC(a)); // "GhostNTropy%s"
                CheckGhost(self, name, strings);
            }
        }
        break;
    default:
        self->x183 = 0;
        break;
    }
}

s32 fn_1_80820(Self* self) {
    s32 found = fn_1_89A1C(self->x20, lbl_1_bss_28B0->x17C);
    s32 result = 0;
    if (found != 0 && self->x182) {
        result = 1;
    }
    return result;
}

s32 fn_1_8087C(Self* self) {
    return self->x30->xC4;
}

void fn_1_80888(Self* self, s32 value) {
    self->x30->xC4 = value;
}
}
