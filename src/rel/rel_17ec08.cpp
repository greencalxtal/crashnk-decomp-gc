// REL unit .text 0x17EC08..0x17ECE4: fn_1_17EC08. Calls fn_1_17E398 on every
// enabled item whose bit is set, then returns 2 if fn_801362B8 does.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Item {
    u8 pad00[0x60];
    u8 f60; // 0x60
};

struct Items {
    u8 pad00[0x10];
    Item** data; // 0x10
};

struct Bits {
    u8 pad00[0x10];
    u32* words; // 0x10
    s32 count;  // 0x14
};

struct List {
    u8 pad00[0x8];
    s32 count; // 0x8
};

struct Self {
    u8 pad00[0x1C];
    List* f1C;  // 0x1C
    Items* f20; // 0x20
    Bits* f24;  // 0x24
};

extern "C" {
void fn_1_17E398(Item* item, void* arg);
s32 fn_801362B8(void* a, void* b);
}

static inline u32 testBit(u32* words, u32 i) { return words[i >> 5] & (1 << (i & 31)); }
static inline s32 listCount(List* l) { return l ? l->count : 0; }

extern "C" s32 fn_1_17EC08(Self* self, void* arg) {
    for (s32 i = 0; i < self->f24->count; i++) {
        if (testBit(self->f24->words, i)) {
            if (self->f20->data[i]->f60) {
                fn_1_17E398(self->f20->data[i], arg);
            }
        }
    }
    if (listCount(self->f1C) == 0) return 0;
    s32 state = fn_801362B8(arg, self);
    s32 result = 0;
    if (state == 2) result = 2;
    return result;
}
