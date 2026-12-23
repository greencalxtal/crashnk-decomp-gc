// Only .text 0x176764..0x17695C; the neighbours live in other units.
// REL unit .text 0x17669C..0x17695C:
//   fn_1_17669C frees the two buffer slots at +0x14/+0x18: for each,
//     releases its buffer (slot+4) and then the slot struct itself
//     through the owner object's slot 0x2C, and clears the slot.
//   fn_1_176764 frees both slots the same way, then allocates a fresh
//     slot struct (0x14 bytes) and buffer for each of the two sizes
//     arg1/arg2 (bits, rounded up to a multiple of 8) through the
//     owner at +0, zeroes the buffer, and stores the slots at
//     +0x14/+0x18 (even when allocation returns null).
//
// EQUIVALENT: same calls and stores; GC/2.7 drops the redundant
// double null checks of the inlined free helper (2 words per slot).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void* memset(void* dst, int val, u32 n);

struct Owner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* slot1C(u32 size);         // +0x1C
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void slot2C(void* ptr);         // +0x2C
};

struct Slot {
    Owner* owner;     // +0x00
    u8* buf;          // +0x04
    u32 bits;         // +0x08
    u32 f0C;          // +0x0C
    u32 f10;          // +0x10
};

struct Obj {
    Owner* owner;     // +0x00
    u8 pad04[0x14 - 0x04];
    Slot* slot14;     // +0x14
    Slot* slot18;     // +0x18
};

static inline void freeSlot(Slot** slotPtr) {
    Slot* slot = *slotPtr;
    if (slot != 0) {
        Owner* owner = slot->owner;
        owner->slot2C(slot->buf);
        owner->slot2C(slot);
        *slotPtr = 0;
    }
}

extern "C" void fn_1_17669C(Obj* obj);

static inline u32 roundUp8(u32 bits) {
    if ((bits & 7) != 0) {
        bits += 8 - (bits & 7);
    }
    return bits;
}

static inline Slot* allocSlot(Owner* owner, s32 arg) {
    Slot* slot = (Slot*)owner->slot1C(0x14);
    if (slot != 0) {
        slot->owner = owner;
        u32 bits = arg * 8;
        slot->bits = bits;
        slot->buf = (u8*)owner->slot1C(roundUp8(bits) >> 3);
        memset(slot->buf, 0, roundUp8(slot->bits) >> 3);
        slot->f0C = 0;
        slot->f10 = 0;
    }
    return slot;
}

extern "C" void fn_1_176764(Obj* obj, s32 arg1, s32 arg2) {
    freeSlot(&obj->slot14);
    freeSlot(&obj->slot18);
    obj->slot14 = allocSlot(obj->owner, arg1);
    obj->slot18 = allocSlot(obj->owner, arg2);
}
