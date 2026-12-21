// REL unit .text 0x26394..0x26634 (from tu_026394): fn_1_26394, 672 B.
//
// Constructor of the input-and-controls object (name is a placeholder; the
// class is 0x3F4 bytes). It takes the allocator in r4 and stores it at +0,
// clears a few scalars, and builds four heap parts through the allocator's
// vtable +0x1C (alloc):
//   +0x04        4-byte object whose first word is a vtable pointer
//   +0x20..0x3A0 eight 0x70-byte slots, each with its first word zeroed
//   +0x3A4       8-byte object { allocator, ring } (ring = 0x1C-byte block)
//   +0x3A0       result of fn_1_2A1E0 on a 0x10-byte block
// Two statics cache a lazily built object: lbl_1_bss_2C320 (8-byte object
// via fn_1_AE878) and lbl_1_bss_27C0 (0x14C-byte block via fn_1_9568).
//
// The ring (0x1C bytes) holds a 12-byte-node list: node 0 is a sentinel at
// buf+0 (linked to itself), nodes 1..cap+1 form a circular list, node 1 is the
// cursor. Size cap+2 nodes = (0x40+2)*12 bytes.
//
// Not byte-matched yet: the dead first vtable store in the 4-byte object is
// kept as in retail, and the register allocation of the constructor is
// mwcc's own.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

#pragma force_active on

// retail data labels (REL .data, owned by other units)
extern char lbl_1_data_3418[];   // vtable (first store, overwritten)
extern char lbl_1_data_33F0[];   // vtable (kept)

// cached objects (REL .bss)
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_2C320;

// retail functions this one calls; arguments as the calls set them
extern "C" {
void* fn_1_AE878(void* self, void* allocator);   // list init (rel_ae878.cpp), returns self
void* fn_1_9568(void* block, void* allocator);
void* fn_1_2A1E0(void* block, void* allocator);
}

struct InputRingNode {
    InputRingNode* next;    // 0x00
    InputRingNode* prev;    // 0x04
    void* value;            // 0x08
};

struct InputRing {
    TwinAllocator* allocator;  // 0x00
    InputRingNode* buf;        // 0x04
    InputRingNode* head0;      // 0x08 (= buf)
    InputRingNode* cursor;     // 0x0C (= node 1)
    InputRingNode* head1;      // 0x10 (= buf)
    unsigned long count;       // 0x14 (0)
    unsigned long cap;        // 0x18 (0x40)
};

struct InputPair {             // 8-byte object
    TwinAllocator* allocator;  // 0x00
    InputRing* ring;           // 0x04
};

struct InputSlot {             // 0x70 bytes
    unsigned long f0;          // 0x00 (zeroed)
    unsigned char pad[0x6C];
};

struct InputControls {
    TwinAllocator* allocator;  // 0x00
    void* f04;                 // 0x04
    unsigned long f08;         // 0x08
    unsigned char f0C;         // 0x0C
    unsigned char pad0D[0x1C - 0x0D];
    unsigned long f1C;         // 0x1C
    InputSlot slots[8];        // 0x20..0x3A0
    void* f3A0;                // 0x3A0
    InputPair* f3A4;           // 0x3A4
    unsigned char pad3A8[0x3E1 - 0x3A8];
    unsigned char f3E1;        // 0x3E1
    unsigned char pad3E2[0x3E4 - 0x3E2];
    unsigned long f3E4;        // 0x3E4
    unsigned char pad3E8[0x3F0 - 0x3E8];
    unsigned long f3F0;        // 0x3F0
};

extern "C" InputControls* fn_1_26394(InputControls* self, TwinAllocator* allocator) {
    self->allocator = allocator;
    self->f08 = 0;
    self->f1C = 0;
    self->f3E1 = 0;
    self->f3E4 = 0;

    void* p4 = allocator->alloc(4);
    if (p4 != 0) {
        // retail stores both vtable words; the first store is dead
        *(void**)p4 = lbl_1_data_3418;
        *(void**)p4 = lbl_1_data_33F0;
    }
    self->f04 = p4;

    if (lbl_1_bss_2C320 == 0) {
        void* p8 = allocator->alloc(8);
        if (p8 != 0) {
            p8 = fn_1_AE878(p8, allocator);
        }
        lbl_1_bss_2C320 = p8;
    }

    for (int i = 0; i < 8; i++) {
        self->slots[i].f0 = 0;
    }

    InputPair* pair = (InputPair*)allocator->alloc(8);
    if (pair != 0) {
        pair->allocator = allocator;
        InputRing* ring = (InputRing*)allocator->alloc(0x1C);
        if (ring != 0) {
            ring->allocator = allocator;
            ring->cap = 0x40;
            ring->count = 0;
            ring->buf = (InputRingNode*)ring->allocator->alloc((ring->cap + 2) * 12);
            ring->head1 = ring->buf;
            ring->buf->next = ring->buf;
            ring->buf->prev = ring->buf;
            ring->head0 = ring->buf;

            unsigned long i = 1;
            unsigned long off = 12;
            for (; i < ring->cap + 2; i++) {
                ((InputRingNode*)((char*)ring->buf + off))->next =
                    (InputRingNode*)((char*)ring->buf + off + 12);
                InputRingNode* n = (InputRingNode*)((char*)ring->buf + off);
                off += 12;
                n->prev = (InputRingNode*)((char*)n - 12);
            }
            InputRingNode* node1 = (InputRingNode*)((char*)ring->buf + 12);
            InputRingNode* last = (InputRingNode*)((char*)ring->buf + ring->cap * 12 + 12);
            node1->prev = last;
            last->next = node1;
            ring->cursor = node1;
        }
        pair->ring = ring;
    }
    self->f3A4 = pair;

    if (lbl_1_bss_27C0 == 0) {
        void* p = allocator->alloc(0x14C);
        if (p != 0) {
            p = fn_1_9568(p, allocator);
        }
        lbl_1_bss_27C0 = p;
    }

    void* p16 = allocator->alloc(0x10);
    if (p16 != 0) {
        p16 = fn_1_2A1E0(p16, allocator);
    }
    self->f3A0 = p16;
    self->f0C = 0;
    self->f3F0 = 0;
    return self;
}
