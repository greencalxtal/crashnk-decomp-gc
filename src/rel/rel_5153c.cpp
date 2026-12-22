// REL unit .text 0x5153C..0x51768 (front end): queries of one player's input
// helper. self+4 is the kart, whose +8 is the controller state; self+8 points
// at the flag words.
//
// Names are local placeholders: only offsets, constants and call targets are
// verified from retail (build/GCNE7D/main_rel/asm/auto/tu_05153c.s).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

// Retail stores the float to the stack and copies it as a word.
static inline u32 asWord(const f32& v) { return *(const u32*)&v; }

struct Controller {
    u8 pad00[0x30];
    u8 active;     // 0x30
    u8 pad31[7];
    u8 blocked;    // 0x38
    u8 pad39[0x9D - 0x39];
    u8 reversed;   // 0x9D
    u8 pad9E[0xAC - 0x9E];
    f32 distance;  // 0xAC
    u8 flagB0;     // 0xB0
};

struct Kart {
    u8 pad00[8];
    Controller* ctrl;  // 0x08
    u8 state;          // 0x0C
    u8 pad0D[0x8B0 - 0xD];
    s32 player;        // 0x8B0
};

struct Flags {
    u32 pad0;
    u32 word4;  // 0x04
    u32 word8;  // 0x08
};

struct Helper {
    u32 pad0;
    Kart* kart;    // 0x04
    Flags* flags;  // 0x08
};

struct Gauge {
    u8 pad0[8];
    f32 value;  // 0x08
    f32 limit;  // 0x0C
};

struct Target {
    u8 pad00[0x18];
    u32 amount;  // 0x18, f32 bits
};

struct Query {
    u8 pad00[8];
    Target* target;  // 0x08
    u8 pad0C[4];
    f32 x;           // 0x10
    f32 y;           // 0x14
    f32 z;           // 0x18
    u8 pad1C[0xC];
    union {
        f32 range;       // 0x28
        u32 rangeWord;
    };
};

extern "C" {
extern void* lbl_1_bss_12C5C;
extern const f32 lbl_1_rodata_145A8;  // 2.0
extern const f32 lbl_1_rodata_145AC;  // 0.5
extern const f32 lbl_1_rodata_145B0;  // 1.0
extern const f32 lbl_1_rodata_145C0;  // 0.0
extern const f32 lbl_1_rodata_145D4;  // 2.5
extern const f32 lbl_1_rodata_145D8;  // 0.475

Gauge* fn_1_4EDD8(void* table, s32 index);
u8 fn_1_59D80(Kart* kart);

s32 fn_1_5153C(Helper* self) {
    Kart* kart = self->kart;
    u8 result = 0;
    if (kart->ctrl->blocked == 0 && kart->ctrl->active != 0) {
        Gauge* g = fn_1_4EDD8(lbl_1_bss_12C5C, kart->player);
        result = g->value / g->limit >= lbl_1_rodata_145AC;
    }
    return result;
}

u8 fn_1_515B8(Helper* self) {
    Kart* kart = self->kart;
    if (kart->state == 0x19 || kart->state == 0x1A) {
        return 0;
    }
    return kart->ctrl->blocked;
}

s32 fn_1_515E4(Helper* self) {
    if (fn_1_59D80(self->kart) && self->kart->state != 0x17 && self->kart->state != 0x18) {
        return 2;
    }
    return self->kart->ctrl->active ? 1 : 0;
}

s32 fn_1_51650(Helper* self) {
    return self->kart->ctrl->reversed ? -1 : 1;
}

s32 fn_1_51670(Helper* self, Query* q) {
    q->x = lbl_1_rodata_145C0;
    q->y = lbl_1_rodata_145C0;
    q->z = lbl_1_rodata_145D8;
    return 1;
}

u32 fn_1_51698(Helper* self) {
    return self->flags->word8 & 1;
}

u32 fn_1_516A8(Helper* self) {
    return self->flags->word4 & 1;
}

s32 fn_1_516B8(Helper* self, Query* q) {
    f32 range = self->kart->ctrl->distance - lbl_1_rodata_145D4;
    range = range > lbl_1_rodata_145A8 ? range : lbl_1_rodata_145A8;
    q->rangeWord = asWord(range);
    return 1;
}

s32 fn_1_5170C(Helper* self, Query* q) {
    f32 ratio = self->kart->ctrl->distance / q->range;
    f32 amount = lbl_1_rodata_145B0 - (lbl_1_rodata_145B0 < ratio ? lbl_1_rodata_145B0 : ratio);
    q->target->amount = asWord(amount);
    return 1;
}

u8 fn_1_51758(Helper* self) {
    return self->kart->ctrl->flagB0;
}
}
