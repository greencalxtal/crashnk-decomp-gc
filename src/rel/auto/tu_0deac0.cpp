// main_rel unit .text 0xDEAC0-0xDF1A0

typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

#define AT(T, p, off) (*(T*)((u8*)(p) + (off)))

struct Node {
    Node* next;   // 0x00
    u32 pad4;
    char* obj;    // 0x08
};

struct Iter {
    void* list;
    Node* node;
    u32 mask;
    u8 key;
};

struct BitStream {
    u32 pad0;
    u8* data;     // 0x04
    u32 pad8;
    u32 pos;      // 0x0C
    u32 limit;    // 0x10
};

extern "C" {
extern void* lbl_1_bss_12C5C;
extern f32 lbl_1_rodata_157C8;

void fn_1_4E498(Iter* it, void* list, s32 mask, s32 key);
void fn_1_1B804(Node** end, void* list);
void fn_1_D119C(void* self, s32 delta);
void fn_1_D1530(void* self, void* stream);
}

// The kart whose id is self+0xA6, when self+0x90 says there is one.
static inline char* findTarget(void* self) {
    if (AT(u8, self, 0x90) == 0) {
        return 0;
    }
    Iter first;
    fn_1_4E498(&first, lbl_1_bss_12C5C, 4, 0xFF);
    Iter it = first;
    u16 id = AT(u16, self, 0xA6);
    for (;;) {
        Node* end;
        fn_1_1B804(&end, it.list);
        if (it.node == end) {
            return 0;
        }
        char* obj = it.node->obj;
        if (id == AT(u16, AT(void*, obj, 0x8), 0x8)) {
            return obj;
        }
        it.node = it.node->next;
        for (;;) {
            Node* innerEnd;
            fn_1_1B804(&innerEnd, it.list);
            if (it.node == innerEnd) {
                break;
            }
            char* next = it.node->obj;
            if (it.mask == 0xFFFFFFFF || (it.mask & AT(u32, next, 0x10)) != 0 ||
                it.key == AT(u8, next, 0xC)) {
                break;
            }
            it.node = it.node->next;
        }
    }
}

extern "C" void* fn_1_DEAC0(void* self) {
    return findTarget(self);
}

// Follows the target kart's position and orientation.
extern "C" void fn_1_DEBF0(void* self, s32 delta) {
    fn_1_D119C(self, delta);
    char* kart = findTarget(self);
    if (kart != 0) {
        AT(f32, self, 0xC) = AT(f32, kart, 0x58);
        AT(f32, self, 0x10) = AT(f32, kart, 0x5C);
        AT(f32, self, 0x14) = AT(f32, kart, 0x60);
        AT(f32, self, 0x20) = -AT(f32, kart, 0x70);
        AT(f32, self, 0x30) = AT(f32, kart, 0x64);
        AT(f32, self, 0x34) = AT(f32, kart, 0x68);
        AT(f32, self, 0x38) = AT(f32, kart, 0x6C);
        AT(f32, self, 0x3C) = lbl_1_rodata_157C8;
    }
}

static inline u8 readBit(BitStream* s) {
    u32 bit = s->pos;
    if (bit + 1 > s->limit) {
        return 0;
    }
    s->pos = bit + 1;
    return ((1 << (bit & 7)) & s->data[bit >> 3]) != 0;
}

// Reads n bits LSB first; 0 and no advance when they do not fit.
static inline u32 readBits(BitStream* s, u32 n) {
    u32 pos = s->pos;
    if (pos + n > s->limit) {
        return 0;
    }
    u32 value = 0;
    for (u32 i = 0; i < n; i++) {
        value |= (u32)((s->data[(pos + i) >> 3] >> ((pos + i) & 7)) & 1) << i;
    }
    s->pos = pos + n;
    return value;
}

// Deserialiser: base item, then flags and the signed target id.
extern "C" void fn_1_DEDF0(void* self, BitStream* s) {
    fn_1_D1530(self, s);
    AT(u8, self, 0xA0) = readBit(s);
    AT(u8, self, 0xA1) = readBit(s);
    AT(u8, self, 0xA2) = readBit(s);
    AT(u8, self, 0xA4) = readBit(s);
    AT(u8, self, 0x90) = readBit(s);
    if (AT(u8, self, 0x90) != 0) {
        s32 id = (s32)readBits(s, 0x10);
        if (readBit(s)) {
            id = -id;
        }
        AT(u16, self, 0xA6) = (u16)id;
    }
    AT(u8, self, 0xA3) = readBit(s);
}
