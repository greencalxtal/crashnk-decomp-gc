// REL unit .text 0x275A0..0x27DA8 (was auto/tu_0275a0): nine functions of the
// input and controls manager. The manager block is the pointer held in
// lbl_1_bss_8904: eight 0x70-byte slots from its start (live flag at +0x20),
// then a handle at +0x3A0 and a pool header pointer at +0x3A4.
//
// Handles: fn_1_136A10(lbl_1_bss_730->+0x54, mode) returns a void** handle h.
// A virtual-style call through it is `(*h)->slot(h, arg)`: the function
// pointer is read from the dispatch object *h at +slot, and h is passed as
// `this`. Those calls are written as VCALL(*h, slot)(h, arg).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
//
// Calling convention: the retail functions take a dummy first argument in r3
// (their real arguments start at r4), so each carries an `unused` parameter.
//
// Callee notes: fn_1_2A288 is called with a second argument of 0 that the
// unit at rel_2a288 ignores; it is declared here with both arguments because
// that is what the retail call site passes.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define W32(p, off) (*(u32*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define REC(m, k) ((u8*)(m) + (k) * 0x70)

typedef s32 (*VCallS)(void* self, s32 arg);
typedef void (*VCallV)(void* self);
#define VCALL_S(o, slot) ((VCallS)PTR(o, slot))
#define VCALL_V(o, slot) ((VCallV)PTR(o, slot))

typedef s32 (*HandleFn)(void* obj, void** h, s32 id);

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_27C0;
extern u32 lbl_1_bss_967C;

void** fn_1_136A10(void* alloc, s32 mode);
s32 fn_1_61418(void* obj, void** h, s32 id);
s32 fn_1_BEB44(void* obj, void** h, s32 id);
s32 fn_1_BC188(void* obj, void** h, s32 id);
s32 fn_1_BA1F8(void* obj, void** h, s32 id);
s32 fn_1_BB554(void* obj, void** h, s32 id);
s32 fn_1_BD76C(void* obj, void** h, s32 id);
s32 fn_1_D2D08(void* obj, void** h, s32 id);
s32 fn_1_D4568(void* obj, void** h, s32 id);
s32 fn_1_D3588(void* obj, void** h, s32 id);
s32 fn_1_D5224(void* obj, void** h, s32 id);
s32 fn_1_DC5E8(void* obj, void** h, s32 id);
s32 fn_1_DEA24(void* obj, void** h, s32 id);
s32 fn_1_DFF6C(void* obj, void** h, s32 id);
s32 fn_1_DF81C(void* obj, void** h, s32 id);
s32 fn_1_CF18C(void* obj, void** h, s32 id);
s32 fn_1_29130(void* mem, void** h, s32 idx);
s32 fn_1_2A6F4(void* mem, void** h, s32 idx);
s32 fn_1_2C544(u32 self, u8 mode, u32 id);
void fn_1_2DA04(void* self, s32 idx);
void fn_1_2A288(void* self, s32 extra);
void fn_1_2A2D8(void* self);
void fn_1_2BD40(u32 v, void* self);
void fn_1_9ABC(void* sink, s32 id, void* rec);
}

// Sum of the 0x84 values of the live slots of the eight-slot array at recs.
extern "C" s32 fn_1_275A0(void* recs) {
    s32 sum = 0;
    s32 k;
    for (k = 0; k < 8; k++) {
        void* r = REC(recs, k);
        if (W32(r, 0x20) != 0) {
            sum += S32(r, 0x84);
        }
    }
    return sum;
}

// Number of live slots in the eight-slot array at recs.
extern "C" s32 fn_1_275E0(void* recs) {
    s32 count = 0;
    s32 k;
    for (k = 0; k < 8; k++) {
        if (W32(REC(recs, k), 0x20) != 0) {
            count += 1;
        }
    }
    return count;
}

// Claim the first free slot of the manager for id and hand it to the sink.
extern "C" void fn_1_27614(void* unused, s32 id) {
    s32 k;
    for (k = 0; k < 8; k++) {
        void* r = REC(lbl_1_bss_8904, k);
        if (W32(r, 0x20) == 0) {
            W32(r, 0x20) = id;
            W32(r, 0x84) = 0;
            *((u8*)r + 0x88) = 0;
            *((u8*)r + 0x89) = 0;
            fn_1_9ABC(lbl_1_bss_27C0, id, r);
            return;
        }
    }
}

// Release the slot whose id matches; calls fn_1_2DA04 first when the
// manager's word at +8 is set.
extern "C" void fn_1_2768C(void* unused, u32 id) {
    s32 idx = -1;
    s32 k;
    for (k = 0; k < 8; k++) {
        if (W32(REC(lbl_1_bss_8904, k), 0x20) == id) {
            idx = k;
            break;
        }
    }
    if (idx >= 0 && idx < 8) {
        if (W32(lbl_1_bss_8904, 0x8) != 0) {
            fn_1_2DA04(PTR(lbl_1_bss_8904, 0x8), idx);
        }
        W32(REC(lbl_1_bss_8904, idx), 0x20) = 0;
        fn_1_2A288(PTR(lbl_1_bss_8904, 0x3A0), 0);
    }
}

// Dispatch a typed request to the handle's table: check the size with the
// slot at +0x1C, then run the matching worker when that succeeds.
static s32 request(void** h, s32 size, HandleFn worker, s32 id) {
    s32 r = VCALL_S(*h, 0x1C)(h, size);
    if (r != 0) {
        r = worker((void*)r, h, id);
    }
    return r;
}

extern "C" s32 fn_1_27734(void* unused, u8 arg1, s32 arg2) {
    void** h;
    if (lbl_1_bss_8904 == 0) {
        return 0;
    }
    h = fn_1_136A10(PTR(lbl_1_bss_730, 0x54), 1);
    switch (arg1) {
    case 0x01: case 0x02: case 0x03: case 0x04: case 0x05:
    case 0x06: case 0x07: case 0x08: case 0x09: case 0x0A:
    case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F:
    case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19:
    case 0x1A:
        return request(h, 0xE0, fn_1_61418, arg2);
    case 0x26:
        return request(h, 0x80, fn_1_BEB44, arg2);
    case 0x27:
        return request(h, 0x70, fn_1_BC188, arg2);
    case 0x24:
        return request(h, 0x70, fn_1_BA1F8, arg2);
    case 0x25:
        return request(h, 0x80, fn_1_BB554, arg2);
    case 0x28:
        return request(h, 0x80, fn_1_BD76C, arg2);
    case 0x22:
        return request(h, 0xA0, fn_1_D2D08, arg2);
    case 0x29:
        return request(h, 0xC0, fn_1_D4568, arg2);
    case 0x1B:
        return request(h, 0xA0, fn_1_D3588, arg2);
    case 0x1C:
        return request(h, 0x90, fn_1_D5224, arg2);
    case 0x1D:
        return request(h, 0x90, fn_1_DC5E8, arg2);
    case 0x1E:
        return request(h, 0xB0, fn_1_DEA24, arg2);
    case 0x1F:
        return request(h, 0xA0, fn_1_DFF6C, arg2);
    case 0x20:
        return request(h, 0x90, fn_1_DF81C, arg2);
    case 0x33:
        return request(h, 0x44, fn_1_CF18C, arg2);
    default:
        return 0;
    }
}

// Forward to the object at +4 of self: its slot +0x18 (self as argument).
extern "C" void fn_1_27AD4(void* unused, void* self) {
    VCALL_V(PTR(self, 4), 0x18)(self);
}

// Dispatch on the u16 at +8 of self.
extern "C" void fn_1_27B04(void* unused, void* self) {
    u16 type = *(u16*)((u8*)self + 8);
    if (type >= 0x15 && type <= 0x18) {
        VCALL_V(PTR(self, 4), 0xC)(self);
        return;
    }
    switch (type) {
    case 3:
        fn_1_2A2D8(self);
        return;
    case 2:
        VCALL_V(PTR(self, 4), 0xC)(self);
        return;
    default:
        fn_1_2BD40(lbl_1_bss_967C, self);
        return;
    }
}

// Find the slot with id arg2, then query the handle for mode arg1.
extern "C" s32 fn_1_27BA0(void* unused, u8 arg1, u32 arg2) {
    s32 idx = -1;
    s32 k;
    void** h;
    s32 r;
    for (k = 0; k < 8; k++) {
        if (W32(REC(lbl_1_bss_8904, k), 0x20) == arg2) {
            idx = k;
            break;
        }
    }
    switch (arg1) {
    case 1:
        h = fn_1_136A10(PTR(lbl_1_bss_730, 0x54), 0);
        r = VCALL_S(*h, 0x1C)(h, 0x18);
        if (r != 0) {
            r = fn_1_29130((void*)r, h, idx);
        }
        return r;
    case 4:
        h = fn_1_136A10(PTR(lbl_1_bss_730, 0x54), 0);
        r = VCALL_S(*h, 0x1C)(h, 0x14);
        if (r != 0) {
            r = fn_1_2A6F4((void*)r, h, idx);
        }
        return r;
    default:
        if (lbl_1_bss_967C != 0) {
            return fn_1_2C544(lbl_1_bss_967C, arg1, idx);
        }
        return 0;
    }
}

// Pop a node from the pool's free list and link it in before the cursor,
// or defer to the object's +0x14 slot when the pool is full.
extern "C" void fn_1_27CEC(void* unused, void* arg1) {
    void* list = PTR(lbl_1_bss_8904, 0x3A4);
    void* pool = PTR(list, 4);
    if (W32(pool, 0x14) < W32(pool, 0x18)) {
        void* node = PTR(pool, 0xC);
        void* freeHead;
        PTR(pool, 0xC) = PTR(node, 0);
        PTR(PTR(pool, 0xC), 4) = PTR(node, 4);
        freeHead = PTR(pool, 0xC);
        *(void**)PTR(freeHead, 4) = freeHead;
        PTR(node, 8) = arg1;
        PTR(node, 0) = PTR(pool, 8);
        PTR(node, 4) = PTR(PTR(pool, 8), 4);
        *(void**)PTR(PTR(pool, 8), 4) = node;
        PTR(PTR(pool, 8), 4) = node;
        PTR(pool, 8) = node;
        W32(pool, 0x14) = W32(pool, 0x14) + 1;
        return;
    }
    VCALL_V(PTR(arg1, 4), 0x14)(arg1);
}
