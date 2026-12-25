// main_rel unit .text 0x7D494-0x7D864
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
};

struct Quat {
    f32 s;
    u8 pad4[0xC];
    Vec4 v; // 0x10
};

struct Frame {
    u8 pad0[0x30];
    Vec4 pos; // 0x30
    Quat rot; // 0x40
};

struct Kart {
    u8 pad0[0x20];
    Vec4 dir; // 0x20
    u8 pad30[0x64];
    Frame* frame; // 0x94
};

struct Track {
    u8 pad0[0x2C];
    Kart** kart; // 0x2C
    u8 pad30[0x2C];
    f32 height; // 0x5C
};

struct Ctx {
    u8 pad0[0x78];
    Track* track; // 0x78
};

struct Water {
    s32 unk0;
    f32 amp;  // 0x04
    f32 base; // 0x08
};

struct Gate {
    s32 unk0;
    s32 unk4;
    s32 count[11]; // 0x08, entries 1..10
    s32 mode;      // 0x34
    s32 total;     // 0x38
    u8 pad3C[0x38];
    u8 open; // 0x74
    u8 pad75[0xB];
    Vec4 pos; // 0x80
    Quat rot; // 0x90
};

extern "C" Water* lbl_1_bss_3ECF0;
extern "C" void* lbl_1_bss_43CDC;
extern "C" char lbl_1_data_E9B0[];
extern "C" char lbl_1_data_E9BC[];
extern "C" f32 lbl_1_rodata_14A00;
extern "C" f32 lbl_1_rodata_14A04;
extern "C" f32 lbl_1_rodata_14A08;
extern "C" f32 lbl_1_rodata_14A0C;
extern "C" f32 lbl_1_rodata_14A10;
extern "C" int fn_1_1031B8(void* mgr, char* name, void* pos, int a, int b, f32 f1, f32 f2);

static inline s32 Sum(Gate* g) {
    s32 sum = 0;
    for (s32 i = 10; i > 0; i--) {
        sum += g->count[i];
    }
    return sum;
}

static inline void Offset(Gate* g, const Vec4& d, f32 k) {
    f32 x = d.x * k;
    f32 y = d.y * k;
    f32 z = d.z * k;
    g->pos.x += x;
    g->pos.y += y;
    g->pos.z += z;
}

extern "C" void fn_1_7D494(Gate* g) {
    s32 next = g->mode + 1;
    if (next == 11) {
        g->mode = 1;
        return;
    }
    g->mode = next;
}

extern "C" void fn_1_7D4B8(Gate* g, Ctx* ctx) {
    Track* track = ctx->track;
    Kart* kart = *track->kart;
    g->pos = kart->frame->pos;
    g->rot.s = kart->frame->rot.s;
    g->rot.v = kart->frame->rot.v;

    switch (g->mode) {
    case 2:
    case 5:
        Offset(g, kart->dir, lbl_1_rodata_14A00);
        g->open = Sum(g) < g->total;
        break;
    case 1:
    case 3:
    case 4:
        Offset(g, kart->dir, lbl_1_rodata_14A04);
        g->open = Sum(g) < g->total;
        break;
    case 6:
        Offset(g, kart->dir,
               lbl_1_bss_3ECF0->base - lbl_1_rodata_14A08 * lbl_1_bss_3ECF0->amp - track->height);
        g->open = Sum(g) < g->total;
        break;
    case 7:
    case 8:
    case 9:
        g->open = g->count[g->mode] == 0 && Sum(g) < g->total;
        break;
    case 10:
        g->open = 0;
        break;
    default:
        g->open = 0;
        break;
    }
    fn_1_1031B8(lbl_1_bss_43CDC, g->open ? lbl_1_data_E9B0 : lbl_1_data_E9BC, 0, 0, 0,
                lbl_1_rodata_14A0C, lbl_1_rodata_14A10);
}

extern "C" void fn_1_7D838(Gate* g, s32 idx) {
    if (g->count[idx] > 0) {
        g->count[idx]--;
    }
}

extern "C" s32 fn_1_7D858(Gate* g) {
    return g->total << 5;
}
