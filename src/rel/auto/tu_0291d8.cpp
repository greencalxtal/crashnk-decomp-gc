// main_rel unit .text 0x291D8-0x2970C: fn_1_291D8 (0x291D8, 252 bytes) and fn_1_292D4 (1080 bytes).
// Record decode: fn_1_292D4 reads a 3-bit count, a 16-byte name (compared with the manager's
// name at +0x0C) and per entry a 6-bit and a 3-bit field plus a 16-byte string. fn_1_291D8
// then allocates an event through the allocator's vtable slot 7 (size 0x14) and queues it.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct BitReader {
    u8 pad0[4];
    const u8* data;  // 0x04
    u32 pad8;        // 0x08
    u32 bit;         // 0x0C cursor, in bits
    u32 len;         // 0x10 total bits
};

struct Rec {
    void* allocator;  // 0x00
    void* vtable;     // 0x04
    u8 b08;           // 0x08
    u8 pad09[3];
    u32 w0c;          // 0x0C
    u32 idx;          // 0x10
    u8 ok14;          // 0x14 name matched
    u8 ok15;          // 0x15 count test
};

typedef void* (*AllocFn)(void* self, u32 size);

extern "C" {
extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_48F78;
u32 fn_1_27308(char* self, s32 idx);
void fn_1_27318(char* self, s32 a, s32 idx, s32 type, u32 value, void* src);
s32 fn_1_27548(char* self, s32 idx);
s32 fn_1_275A0(void* mgr);
void fn_1_26E58(void* obj, s32 idx, s32 arg2);
void fn_1_1698D0(void* mgr, void* object);
void* fn_1_29A18(void* mem, void* allocator, u32 slot, u32 value);
void fn_1_635C(BitReader* r, char* dst, u32 maxLen);
int strcmp(const char* a, const char* b);
}

// Reads n bits LSB-first; fails (returns 0, cursor unchanged) when fewer than n are left.
static u32 readBits(BitReader* r, u32 n) {
    if (r->bit + n > r->len)
        return 0;
    u32 v = 0;
    for (u32 i = 0; i < n; i++) {
        u32 p = r->bit + i;
        v |= (u32)((r->data[p >> 3] >> (p & 7)) & 1) << i;
    }
    r->bit += n;
    return v;
}

extern "C" s32 fn_1_291D8(Rec* self) {
    if (self->ok14 && self->ok15) {
        u32 idx = self->idx;
        void* obj = self->allocator;
        u32 slot = fn_1_27308((char*)lbl_1_bss_8904, idx);
        void** vt = *(void***)obj;
        void* mem = ((AllocFn)vt[7])(obj, 0x14);
        if (mem)
            mem = fn_1_29A18(mem, obj, slot, idx);
        fn_1_1698D0(lbl_1_bss_48F78, mem);
    } else if (!self->ok14) {
        fn_1_26E58(lbl_1_bss_8904, self->idx, 0x7f);
    } else if (!self->ok15) {
        fn_1_26E58(lbl_1_bss_8904, self->idx, 0);
    }
    return 1;
}

extern "C" void fn_1_292D4(Rec* self, BitReader* r) {
    void* mgr = lbl_1_bss_8904;
    char name[16];
    char val[16];
    fn_1_635C(r, name, 0x10);
    s32 count = (s32)readBits(r, 3);
    self->ok14 = strcmp(name, (char*)mgr + 0xc) == 0;

    // Flag from the manager's +0x1C word and the entry count plus the manager's total;
    // the retail code computes it as sign(a) + (x >> 31) + (a >= x) with carry.
    u32 a = *(u32*)((u8*)mgr + 0x1c);
    u32 x = (u32)count + (u32)fn_1_275A0(mgr);
    self->ok15 = (u8)((u32)((s32)a >> 31) + (x >> 31) + (a >= x ? 1u : 0u));

    for (s32 i = 0; i < count; i++) {
        u32 v6 = readBits(r, 6);
        u32 v3 = readBits(r, 3);
        fn_1_635C(r, val, 0x10);
        if (self->ok14 && self->ok15)
            fn_1_27318((char*)mgr, i, self->idx, v6, v3, val);
    }
}
