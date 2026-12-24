// Engine unit .text 0x800B2A0C..0x800B2D50: resets the render-object state
// (releases the two reference-counted lists, rebuilds the two entry lists from
// the cached objects and the 8-slot array at 0x458, and allocates the 0x10-byte
// table at 0x444 with the values 0..9 as u16s). Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm. Flags:
// cflags_engine in configure.py (GC/2.7).
//
// Retail calls that take no visible argument in C were checked in the asm:
// fn_8013EF4C and fn_8004B38C receive r3 as left by the previous call (the
// object returned by fn_8005A8B4, or the block just allocated).

#include "ig/ig_object.h"

extern "C" {
void fn_800DEFD0(void* self);
void fn_800B1708(void* self);
void fn_800E5EE0(void* self);
void fn_800E8FE8(void* self);
void fn_800E1580(void* self);
void fn_800A66FC(void* p);
void fn_800A6E3C(void* dst, void* src);
void fn_800282F4(void* vec, igS32 n, igS32 elem);
void* fn_8005A8B4(void* self);
void* fn_8013EF4C(void* obj);
void* fn_8004B124(igS32 size, igS32 heap);
void* fn_8004B38C(void* block);
igS32 fn_800DF1D8(void* self);
void* fn_8005A6D8(void* self, igS32 a, igS32 b);
}

// Reference-counted list (0x42C, 0x430, 0x450, 0x454 and the 8-slot array
// entries): 0x8 count, 0xC capacity, 0x10 items of 0x40 bytes.
struct Ref {
    void* _00;
    igS32 refs;   // 0x4
    igS32 count;  // 0x8
    igS32 cap;    // 0xC
    igU8* items;  // 0x10
};

// Table allocated at 0x444: u16 at 0, 2 and 4, and two pointers.
struct Tbl {
    igU16 f00;
    igU16 f02;
    igU16 f04;
    igU8 _06[2];
    igU16* f08;
    void* f0C;
};

struct Self {
    igU8 _00[0x38];
    igU8 f38;
    igU8 f39;
    igU8 _3A[0x139 - 0x3A];
    igU8 f139;
    igU8 _13A[0x42C - 0x13A];
    Ref* f42C;
    Ref* f430;
    igU8 _434[0x438 - 0x434];
    igS32 f438;
    igS32 f43C;
    igU8 _440[0x444 - 0x440];
    Tbl* f444;
    igS32 f448;
    igU8 _44C[0x450 - 0x44C];
    Ref* f450;
    Ref* f454;
    Ref** f458;  // 8 cached objects
    igU8 _45C[0x4F8 - 0x45C];
    igS32 f4F8;
    igS32 f4FC;
    igU8 f500;
};

// Release one reference; the object is freed when the low 23 bits reach zero.
static void drop(Ref* p) {
    if (p == 0)
        return;
    p->refs -= 1;
    if ((p->refs & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

// Acquire the object fn_8013EF4C finds for self (null stays null).
static Ref* acquire(Self* self) {
    Ref* p = (Ref*)fn_8013EF4C(fn_8005A8B4(self));
    if (p != 0)
        p->refs += 1;
    return p;
}

// Append one 0x40-byte block to a list, growing it through fn_800282F4 when full.
static void append(Ref* list, igU8* block) {
    igS32 n = list->count;
    if (n < list->cap) {
        list->count = n + 1;
    } else {
        fn_800282F4(list, n + 1, 0x40);
    }
    fn_800A6E3C(list->items + (n << 6), block);
}

extern "C" void fn_800B2A0C(Self* self) {
    igU8 tmp[0x40];

    fn_800DEFD0(self);
    fn_800B1708(self);
    fn_800E5EE0(self);
    fn_800E8FE8(self);
    fn_800E1580(self);
    self->f139 = 0;

    drop(self->f42C);
    self->f42C = 0;
    drop(self->f430);
    self->f430 = 0;
    self->f438 = -1;
    self->f43C = -1;
    fn_800A66FC(tmp);
    fn_800A66FC(tmp);

    Ref* a = acquire(self);
    drop(self->f450);
    self->f450 = a;
    append(self->f450, tmp);

    Ref* b = acquire(self);
    drop(self->f454);
    self->f454 = b;
    append(self->f454, tmp);

    self->f458 = (Ref**)fn_8005A6D8(self, 8, 4);
    for (igS32 i = 0; i < 8; i++) {
        self->f458[i] = (Ref*)fn_8013EF4C(fn_8005A8B4(self));
        append(self->f458[i], tmp);
    }

    self->f500 = 1;
    self->f4F8 = 2;
    self->f4FC = 1;
    if (self->f38 != 0)
        self->f39 = 1;

    Tbl* t = (Tbl*)fn_8004B124(0x10, fn_800DF1D8(self));
    if (t != 0) {
        // The block just allocated is passed on in r3 (see the file header).
        void* obj = fn_8004B38C(t);
        t->f0C = ((void* (*)(void*, igU32, igU32))(*(void***)obj)[0xBC / 4])(obj, 0xA, 4);
        t->f08 = (igU16*)((void* (*)(void*, igU32, igU32))(*(void***)obj)[0xBC / 4])(obj, 0xA, 2);
        t->f00 = 10;
        t->f02 = 10;
        t->f04 = 10;
        for (igS32 i = 0; i < 10; i++)
            t->f08[i] = (igU16)i;
    }
    self->f444 = t;
    self->f448 = -1;
}
