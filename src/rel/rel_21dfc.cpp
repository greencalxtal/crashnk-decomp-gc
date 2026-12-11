// REL unit .text 0x21DFC..0x22000 (hot census, "Input and controls"):
// controller-manager queries over the interface array at +0x8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same loops, vtable slots and
// argument forwarding; register colouring and the paired-single f31 save
// differ. fn_1_21E78 really calls slot 0x30 twice when the running maximum
// wins (retail re-loads the object and calls again), mirrored here.
// fn_1_21F30 accumulates the two halves of the 64-bit slot result without a
// carry (retail adds r3 and r4 separately), mirrored with two u32 sums.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

struct InputInterface {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual u8 v2C();                 // +0x2C
    virtual f32 v30(void* arg);        // +0x30
    virtual u64 v34(void* arg);        // +0x34
    virtual void v38();               // +0x38
};

struct InputManager {
    u8 pad[8];                        // 0x00
    InputInterface** items;           // 0x08
    u8 pad2[0x28 - 0x0C];              // 0x0C
    s32 count;                        // 0x28
};

extern f32 lbl_1_rodata_14060;

extern "C" s32 fn_1_21DFC(InputManager* self) {
    s32 all = 1;
    for (s32 i = 0; i < self->count; i++) {
        InputInterface* it = self->items[i];
        if (it->v2C() == 0) all = 0;
    }
    return all;
}

extern "C" f32 fn_1_21E78(InputManager* self, void* arg) {
    f32 m = lbl_1_rodata_14060;
    for (s32 i = 0; i < self->count; i++) {
        InputInterface* it = self->items[i];
        f32 v = it->v30(arg);
        if (m > v) {
            v = m;
        } else {
            v = self->items[i]->v30(arg);
        }
        m = v;
    }
    return m;
}

extern "C" u64 fn_1_21F30(InputManager* self, void* arg) {
    u32 lo = 0, hi = 0;
    for (s32 i = 0; i < self->count; i++) {
        u64 v = self->items[i]->v34(arg);
        lo += (u32)v;
        hi += (u32)(v >> 32);
    }
    return ((u64)hi << 32) | lo;
}

extern "C" void fn_1_21FD0(InputManager* self) {
    InputInterface* it = self->items[0];
    it->v38();
}
