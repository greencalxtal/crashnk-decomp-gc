// REL unit .text 0x16BF90..0x16C1C8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame network session tick. The object at +0x10 samples two host values
// through fn_1_169A60 / fn_1_169A54; when both agree the packet node is the
// +0x8 pointer of the sampled record, otherwise there is no node. With the
// +0x4 state clear nothing runs; a node-less session drains the +0x10 stream
// object through fn_1_16E650. State 2 refreshes fn_1_16B2A4 every 1000 units,
// state >= 2 gives up when the node timer at +0x14 is more than 0xEA60 old,
// states other than 4 just rewind the node with fn_1_171908. State 4 pumps
// fn_1_16C6B0 under 1000 units, rewinds early while +0x10 is set or the +0x20
// send period (1000 / +0x1C) has not elapsed, and otherwise clears the +0x40
// slot selected by +0x82 modulo 16, calls fn_1_16C764, and starts the node
// with fn_1_171094 / fn_1_170B24 before returning 1.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_1_169A60(void** out, void* host);
void fn_1_169A54(s32* out, void* host);
void fn_1_16B2A4(void* self);
void fn_1_16B4CC(void* a);
void fn_1_16BA30(void* self, s32 arg);
u8 fn_1_16C1C8(void* self);
void fn_1_16C6B0(void* self);
void fn_1_16C764(void* self, void* node, void* slot, u32 flag);
void fn_1_16E650(void* stream);
void fn_1_170B24(void* node, void* a, u8 kind, s32 one);
void fn_1_171094(void* node, void* a);
u8 fn_1_171680(void* node);
void fn_1_171868(void* node, u8 kind);
void fn_1_171908(void* node);
}

struct Global {
    u8 pad0000[0x10];
    void* stream10;  // 0x10
    u8 pad14[0x4];
    void* handle18;  // 0x18
    u8 pad1C[0x9CC];
    u32 limit;  // 0x9E8
};

extern "C" Global* lbl_1_bss_49064;

// The sampled host record: +0x4 is the host, +0x8 the cached sample whose +0x8
// is the packet node.
struct Record {
    u8 pad00[0x4];
    void* host04;   // 0x04
    u8* rec08;      // 0x08
};

struct Obj {
    u8 pad00[0x4];
    s32 state04;    // 0x04
    void* arg08;    // 0x08
    u8 pad0C[0x4];
    Record* obj10;  // 0x10
    u8 pad14[0x8];
    u32 divisor1C;  // 0x1C
    u32 last20;     // 0x20
    u8 pad24[0x4];
    u8 kind28;      // 0x28
};

struct Slot {
    u8 pad00[0xC];
    u32 f0C;  // 0x0C
    u32 f10;  // 0x10
};

struct Node {
    u8 pad00[0x8];
    void* next08;  // 0x08
    u8 pad0C[0x4];
    u8 flag10;     // 0x10
    u8 pad11[0x3];
    u32 time14;    // 0x14
    u8 pad18[0x28];
    Slot* slots40[16];  // 0x40..0x7C
    u8 pad80[0x2];
    u16 index82;  // 0x82
};

extern "C" s32 fn_1_16BF90(Obj* self) {
    Record* obj = self->obj10;
    Global* g = lbl_1_bss_49064;
    void* sampled;
    fn_1_169A60(&sampled, obj->host04);
    obj->rec08 = (u8*)sampled;
    s32 other;
    fn_1_169A54(&other, obj->host04);
    Node* node;
    if ((u32)other - (u32)obj->rec08 == 0) {
        node = (Node*)*(void**)(obj->rec08 + 8);
    } else {
        node = 0;
    }
    u32 now = g->limit;
    if (self->state04 == 0) {
        return 0;
    }
    if (fn_1_16C1C8(self) == 0) {
        fn_1_16BA30(self, (s32)self->arg08);
        return 0;
    }
    if (node == 0) {
        if (g->stream10 != 0) {
            fn_1_16E650(g->stream10);
        }
        return 0;
    }
    if (self->state04 == 2 && now - self->last20 > 1000) {
        fn_1_16B2A4(self);
        self->last20 = now;
    }
    fn_1_171868(node, self->kind28);
    if (self->state04 >= 2 && now - node->time14 > 0xEA60) {
        fn_1_16BA30(self, 1);
        return 0;
    }
    if (self->state04 != 4) {
        fn_1_171908(node);
        return 1;
    }
    if (now - node->time14 < 1000) {
        fn_1_16C6B0(self);
    }
    if (node->flag10 != 0 || now - self->last20 < 1000 / self->divisor1C) {
        fn_1_171908(node);
        return 1;
    }
    self->last20 = now;
    fn_1_16B4CC(g->handle18);
    u32 v = node->index82;
    Slot* slot = node->slots40[v % 16];
    slot->f10 = 0;
    slot->f0C = 0;
    fn_1_16C764(self, node, slot, v >> 31);
    if (fn_1_171680(node) == 0) {
        fn_1_16BA30(self, 2);
        return 0;
    }
    fn_1_171094(node, g->handle18);
    fn_1_170B24(node, g->handle18, self->kind28, 1);
    return 1;
}
