// REL unit .text 0xE7EA4..0xE8D04 (HUD: per-player item/weapon slot table).
//
// Object layout used here (offsets verified from
// build/GCNE7D/main_rel/asm/auto/tu_0e7ea4.s):
//   0x014[n]  child entries (name string at +8, id at +0x1C), count at 0x334
//   0x33C[]   int table, 0x3A0.. rows of 3 words (stride 0xC)
//   0x4A4     slot count (<= 8)
//   0x4A8[8]  per-kind id (-1 = free)     0x4C8[8] per-kind slot
//   0x4E8[8]  per-slot value              0x508[8] per-slot pointer
//   0x528[8]  per-slot id                 0x548 max, 0x54C min
// Names are placeholders. Equivalent: the float literals and the string
// table come from rodata/data owned by other units, so bytes cannot match.

#include "fake_tgmath.h"
extern "C" float fabsf(float);

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct SlotInfo {
    u8 pad00[8];
    u16 id;          // 0x08
    u8 pad0a[0x1A];
    s32 group;       // 0x24
    u8 pad28[0x68];
    s32 kind;        // 0x90
    u8 pad94[0x24];
    s32 b8;          // 0xB8
    u8 padbc[0xC];
    s32 c8;          // 0xC8
    u8 padcc[4];
    s32 d0;          // 0xD0
    u8 padd4[4];
    s32 d8;          // 0xD8
    s32 dc;          // 0xDC
};

struct Slot {
    u8 pad00[8];
    SlotInfo* info;  // 0x08
};

struct ListNode {
    ListNode* next;  // 0x00
    u8 pad04[4];
    Slot* slot;      // 0x08
};

struct NamedEntry {
    u8 pad0[4];
    struct VT { u8 pad[0x2C]; void (*fn2c)(NamedEntry*, int); }* vt;  // 0x04
    char name[0x14]; // 0x08
    s32 id;          // 0x1C
    u8 pad20[0x24];
    u8 flag44;       // 0x44
};

struct Viewport {        // camera viewport (per-player), stride 4 via 0x14 table
    u8 pad0[0xC];
    s32 x;           // 0x0C
    s32 y;           // 0x10
    s32 w;           // 0x14
    s32 h;           // 0x18
};

struct Globals28B0 {
    u8 pad[0x17C];
    s32 g17c;        // 0x17C
    s32 g180;        // 0x180
    s32 g184;        // 0x184
    u32 g188;
    u32 g18c;        // 0x18C
    u8 pad190[0x10];
    s32 g1a0;        // 0x1A0
    u8 pad1a4[0xC];
    u8 g1b0;         // 0x1B0
};

struct Screen { u8 pad[0x34]; s32 w; s32 h; };  // lbl_1_bss_4604 target

struct Hud {
    u8 pad0[0x14];
    NamedEntry* child[200];   // 0x014
    s32 childCount;           // 0x334
    u8 pad338[4];
    s32 tbl33c[25];           // 0x33C
    s32 rows[20][3];          // 0x3A0
    u8 pad490[0x14];
    s32 slotCount;            // 0x4A4
    s32 kindId[8];            // 0x4A8
    Slot* kindSlot[8];        // 0x4C8
    s32 value[8];             // 0x4E8
    Slot* slot[8];            // 0x508
    s32 id[8];                // 0x528
    s32 maxVal;               // 0x548
    s32 minVal;               // 0x54C
};

extern "C" {
void fn_1_E340(ListNode** out, u32 list);
void fn_1_1F9D8(ListNode** out, u32 list);
u8 fn_1_59D58(Slot* s);
u8 fn_1_63F6C(SlotInfo* info);
void fn_1_10F990(NamedEntry* e, s32 flag);
void fn_800AD8E4(f32* dst, f32* a, f32* b);
int strcmp(const char* a, const char* b);
extern u32 lbl_1_bss_14254;
extern Globals28B0* lbl_1_bss_28B0;
extern Screen* lbl_1_bss_4604;
extern u8 lbl_1_bss_3AEC5;
extern f32 lbl_1_bss_3AEC8[38];
extern char* lbl_1_bss_58FB8;
extern char lbl_1_data_127D0[];

s32 fn_1_E8BF0(Hud* h, s32 id);
s32 fn_1_E8828(Hud* h, s32 id);
s32 fn_1_E89E4(Hud* h, s32 id);
}

extern "C" void fn_1_E7EA4(Hud* h) {
    for (int i = 0; i < 8; i++) {
        h->kindId[i] = -1;
        h->kindSlot[i] = 0;
    }
    u32 list = lbl_1_bss_14254;
    if (list == 0) {
        h->slotCount = 0;
        return;
    }
    Slot* found[8];
    ListNode* it = 0;
    h->slotCount = 0;
    fn_1_E340(&it, list);
    for (;;) {
        ListNode* end;
        fn_1_1F9D8(&end, list);
        if (it == end) break;
        Slot* s = it->slot;
        if (fn_1_59D58(s) == 0) {
            found[h->slotCount] = s;
            h->slotCount = h->slotCount + 1;
        }
        it = it->next;
    }
    int i;
    for (i = 0; i < h->slotCount; i++) {
        h->slot[i] = found[i];
        h->id[i] = found[i]->info->id;
        h->value[i] = fn_1_E8828(h, h->id[i]);
        if (h->value[i] > h->maxVal || i == 0) h->maxVal = h->value[i];
        h->value[i] = fn_1_E8828(h, h->id[i]);
        if (h->value[i] < h->minVal || i == 0) h->minVal = h->value[i];
    }
    for (; i < 8; i++) h->slot[i] = 0;
    if (lbl_1_bss_28B0->g18c != 0) {
        for (int j = 0; j < h->slotCount; j++) {
            s32 v = fn_1_E89E4(h, h->id[j]);
            if (v > h->maxVal || j == 0) h->maxVal = v;
            v = fn_1_E89E4(h, h->id[j]);
            if (v < h->minVal || j == 0) h->minVal = v;
        }
    }
    for (int j = 0; j < h->slotCount; j++) {
        Slot* s = found[j];
        s32 k = s->info->kind - 1;
        u16 sid = s->info->id;
        if (sid == h->kindId[k]) {
            h->kindId[k] = sid;
            h->kindSlot[k] = s;
        }
    }
    for (int j = 0; j < h->slotCount; j++) {
        Slot* s = found[j];
        s32 k = s->info->kind - 1;
        u16 sid = s->info->id;
        s32 cur = h->kindId[k];
        if (cur != sid) {
            if (cur == -1) {
                h->kindId[k] = sid;
                h->kindSlot[k] = s;
            } else {
                for (int m = 0; m < 8; m++) {
                    if (h->kindId[m] == -1) {
                        h->kindId[m] = sid;
                        h->kindSlot[m] = s;
                        break;
                    }
                }
            }
        }
    }
}

extern "C" s32 fn_1_E81C0(Hud* h, s32 i) { return h->tbl33c[i]; }

extern "C" u32 fn_1_E81D0(Hud* h, s32 kind, u8 alt, s32 idx) {
    s32 r = kind - 1;
    if (r < 0) return 0;
    if (r >= 20) return 0;
    if (kind == 8) return (&h->rows[0][0])[r * 3 + idx];
    u32 v = h->rows[r][1];
    if (alt != 0) {
        u32 w = h->rows[r][2];
        if (w != 0) return w;
    }
    return v;
}

extern "C" s32 fn_1_E8238(Hud* h, const char* name, s32 id) {
    int i = 0;
    while (i < h->childCount) {
        if (strcmp(h->child[i]->name, name) == 0 && id == h->child[i]->id) break;
        i++;
    }
    if (i < h->childCount) return (s32)h->child[i];
    return 0;
}

extern "C" f32* fn_1_E82DC(Hud* h, s32 kind, s32 id) {
    if (lbl_1_bss_3AEC5 == 0) {
        lbl_1_bss_3AEC8[0] = 0.0f;
        lbl_1_bss_3AEC8[1] = 0.0f;
        lbl_1_bss_3AEC8[2] = 0.0f;
        lbl_1_bss_3AEC8[3] = 0.0f;
        lbl_1_bss_3AEC8[4] = 1.0f;
        lbl_1_bss_3AEC8[5] = 0.0f;
        lbl_1_bss_3AEC8[6] = 0.0f;
        lbl_1_bss_3AEC8[7] = 1.0f;
        lbl_1_bss_3AEC8[8] = 0.0f;
        lbl_1_bss_3AEC8[9] = 1.0f;
        lbl_1_bss_3AEC8[10] = 0.0f;
        lbl_1_bss_3AEC8[11] = 1.0f;
        lbl_1_bss_3AEC8[12] = 0.0f;
        lbl_1_bss_3AEC8[13] = 0.0f;
        lbl_1_bss_3AEC8[14] = 1.0f;
        lbl_1_bss_3AEC8[15] = 1.0f;
        lbl_1_bss_3AEC8[16] = 1.0f;
        lbl_1_bss_3AEC8[17] = 1.0f;
        lbl_1_bss_3AEC8[18] = 0.0f;
        lbl_1_bss_3AEC8[19] = 1.0f;
        lbl_1_bss_3AEC8[20] = 1.0f;
        lbl_1_bss_3AEC8[21] = 0.0f;
        lbl_1_bss_3AEC8[22] = 1.0f;
        lbl_1_bss_3AEC8[23] = 1.0f;
        lbl_1_bss_3AEC8[24] = 1.0f;
        lbl_1_bss_3AEC8[25] = 0.5f;
        lbl_1_bss_3AEC8[26] = 0.0f;
        lbl_1_bss_3AEC8[27] = 1.0f;
        lbl_1_bss_3AEC8[28] = 0.0f;
        lbl_1_bss_3AEC8[29] = 1.0f;
        lbl_1_bss_3AEC8[30] = 1.0f;
        lbl_1_bss_3AEC8[31] = 1.0f;
        lbl_1_bss_3AEC8[32] = 1.0f;
        lbl_1_bss_3AEC8[33] = 1.0f;
        lbl_1_bss_3AEC8[34] = 1.0f;
        lbl_1_bss_3AEC8[35] = 1.0f;
        lbl_1_bss_3AEC5 = 1;
    }
    switch (kind) {
    case 0:
        if (id < 0 || fn_1_E8BF0(h, id) < 0) return lbl_1_bss_3AEC8 + 0x20;
        return lbl_1_bss_3AEC8 + (fn_1_E8BF0(h, id) + 1) * 4;
    case 1: return lbl_1_bss_3AEC8 + 4;
    case 3: return lbl_1_bss_3AEC8 + 8;
    case 2: return lbl_1_bss_3AEC8 + 0xC;
    case 4: return lbl_1_bss_3AEC8 + 0x10;
    case 5: return lbl_1_bss_3AEC8 + 0x20;
    default: return lbl_1_bss_3AEC8;
    }
}

// Project a HUD point through per-player matrices into screen space.
extern "C" void fn_1_E84B4(s32 player, s32 /*unused*/, f32* p) {
    char* base = lbl_1_bss_58FB8;
    char* mtx = base + (player << 6);
    Viewport* vp = *(Viewport**)(base + player * 4 + 0x14);
    fn_800AD8E4(p, (f32*)(mtx + 0x24), (f32*)base);   // r6 not used by callee in retail
    fn_800AD8E4(p, p, (f32*)(mtx + 0x124));
    f32 x = p[0];
    if (fabsf(x) >= 1.0f || fabsf(p[1]) >= 1.0f) {
        p[2] = -1.0f;
        return;
    }
    s32 sw = lbl_1_bss_4604->w;
    s32 sh = lbl_1_bss_4604->h;
    f32 w = (f32)(vp->w * 0x280 / sw);
    p[0] = 0.5f * ((1.0f + x) * w) + (f32)(vp->x * 0x280 / sw);
    f32 h = (f32)(vp->h * 0x1E0 / sh);
    p[1] = -(0.5f * ((1.0f + p[1]) * h) - ((f32)(vp->y * 0x1E0 / sh) + h));
}

static inline NamedEntry* findChild(Hud* h, const char* name, s32 id) {
    int i = 0;
    while (i < h->childCount) {
        if (strcmp(h->child[i]->name, name) == 0 && id == h->child[i]->id) break;
        i++;
    }
    return i < h->childCount ? h->child[i] : 0;
}

extern "C" void fn_1_E8644(Hud* h, s32 id) {
    if (lbl_1_bss_28B0->g17c == 0x14) return;
    NamedEntry* w = findChild(h, lbl_1_data_127D0 + 0xBB4, id);
    if (w == 0) w = findChild(h, lbl_1_data_127D0 + 0xBC0, id);
    if (w == 0) return;
    NamedEntry* t = findChild(h, lbl_1_data_127D0 + 0x244, id);
    if (t != 0) {
        w->vt->fn2c(w, w->flag44 == 0);
        fn_1_10F990(t, w->flag44 == 0);
    }
}

extern "C" s32 fn_1_E8828(Hud* h, s32 id) {
    if (fn_1_E8BF0(h, id) < 0 || h->slot[fn_1_E8BF0(h, id)] == 0) return 0;
    SlotInfo* si = h->slot[fn_1_E8BF0(h, id)]->info;
    Globals28B0* g = lbl_1_bss_28B0;
    if (g->g180 != 4) return 0;
    switch (g->g184) {
    case 13: return g->g1a0 - si->c8;
    case 17: return si->d8;
    case 16:
        if (g->g1a0 != 0) return g->g1a0 - si->c8;
        return si->d0;
    case 15: return si->d0;
    case 14: return si->dc;
    case 12: return si->d0;
    default: return 0;
    }
}

extern "C" s32 fn_1_E894C(Hud* h) {
    // second arg (id) passes through unchanged from the caller's r4 in retail
    s32 i = fn_1_E8BF0(h, 0);
    if (i < 0) return 0;
    return h->value[i];
}

extern "C" s32 fn_1_E8994(Hud* h, s32 group) {
    s32 sum = 0;
    for (int i = 0; i < h->slotCount; i++) {
        Slot* s = h->slot[i];
        if (s != 0 && group == s->info->group) sum += h->value[i];
    }
    return sum;
}

extern "C" s32 fn_1_E89E4(Hud* h, s32 id) {
    s32 group = 0;
    if (fn_1_E8BF0(h, id) >= 0 && h->slot[fn_1_E8BF0(h, id)] != 0)
        group = h->slot[fn_1_E8BF0(h, id)]->info->group;
    s32 sum = 0;
    for (int i = 0; i < h->slotCount; i++) {
        Slot* s = h->slot[i];
        if (s != 0 && group == s->info->group) sum += h->value[i];
    }
    return sum;
}

extern "C" s32 fn_1_E8AB0(Hud* h, s32 id) {
    if (h->maxVal == h->minVal) return 0;
    if (lbl_1_bss_28B0->g18c != 0) {
        s32 group = 0;
        if (fn_1_E8BF0(h, id) >= 0 && h->slot[fn_1_E8BF0(h, id)] != 0)
            group = h->slot[fn_1_E8BF0(h, id)]->info->group;
        s32 sum = 0;
        for (int i = 0; i < h->slotCount; i++) {
            Slot* s = h->slot[i];
            if (s != 0 && group == s->info->group) sum += h->value[i];
        }
        return h->maxVal == sum;
    }
    s32 i = fn_1_E8BF0(h, id);
    s32 v = i < 0 ? 0 : h->value[i];
    return h->maxVal == v;
}

extern "C" s32 fn_1_E8BF0(Hud* h, s32 id) {
    for (int i = 0; i < h->slotCount; i++) {
        if (h->id[i] == id) return i;
    }
    return -1;
}

extern "C" s32 fn_1_E8C34(Hud* h, s32 b8) {
    for (int i = 0; i < h->slotCount; i++) {
        Slot* s = h->slot[i];
        if (s != 0 &&
            (b8 == s->info->b8 || (lbl_1_bss_28B0->g1b0 != 0 && fn_1_63F6C(s->info) != 0)))
            return 1;
    }
    return 0;
}

extern "C" Slot* fn_1_E8CD8(Hud* h, s32 i) {
    if (i >= 0 && i < h->slotCount) return h->slot[i];
    return 0;
}
