// REL unit .text 0x166098..0x1662B4: fn_1_166098 copies a name into
// self+0x69 (0x42 bytes through fn_1_13A368), clears the index at
// self+0xAC and calls virtual slot 0x20. fn_1_166108 enumerates card
// entries: guarded by slot 0xB4, it repeatedly resolves the next index
// through fn_1_167AA8, CARDGetAttributes and CARDGetStatus, filling
// 0x30-byte entries (name copy, the file-info word at +0x24, flag
// bytes from the attribute bits) until the count limit, the 0x7F
// index cap, or an error (-4 ends the list cleanly).
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern char* fn_1_13A368(char* dst, const char* src, int size);
extern s32 CARDGetAttributes(s32 channel, s32 index, u8* attr);
extern s32 CARDGetStatus(s32 channel, s32 index, void* info);
extern s32 fn_1_167AA8(void* self, void* a, void* b, s32 index);
}

struct Rel166098Obj {
    void* f0;
    void* vt;        // 0x04
    u8 pad8[4];
    s32 fC;          // 0x0C
    u8 pad10[0x9C];
    s32 fAC;         // 0xAC
};

struct Rel166098Entry {
    u8 f0;           // 0x00
    u8 pad1[0x23];
    s32 f24;         // 0x24
    u8 f28;          // 0x28
    u8 f29;          // 0x29
    u8 f2A;          // 0x2A
    u8 f2B;          // 0x2B
    u8 f2C;          // 0x2C
    u8 f2D;          // 0x2D
    u8 pad2E[2];
};

struct Rel166098Info {
    u8 pad0[0x20];
    s32 f20;         // 0x20
};

typedef u8 (*Rel166098SlotB4)(void*);
typedef s32 (*Rel166098Slot78)(void*);
typedef void (*Rel166098SlotD0)(void*, s32);
typedef void (*Rel166098SlotD4)(void*);
typedef void (*Rel166098Slot20)(void*, s32, s32, s32);

extern "C" void fn_1_166098(Rel166098Obj* self, const char* src, s32 a, s32 b, s32 c) {
    fn_1_13A368((char*)self + 0x69, src, 0x42);
    self->fAC = 0;
    void** vt = *(void***)((char*)self + 4);
    ((Rel166098Slot20)vt[0x20 / 4])(self, a, b, c);
}

#define REL166098_VT(self) (*(void***)((char*)self + 4))

extern "C" s32 fn_1_166108(Rel166098Obj* self, s32 limit, Rel166098Entry* out, s32* count) {
    Rel166098Entry* entry = out;
    u8 attr;
    Rel166098Info info;
    s32 r;
    if (((Rel166098SlotB4)REL166098_VT(self)[0xB4 / 4])(self) == 0) {
        ((Rel166098Slot78)REL166098_VT(self)[0x78 / 4])(self);
        ((Rel166098SlotD0)REL166098_VT(self)[0xD0 / 4])(self, 3);
        return 0;
    }
    *count = 0;
    while (*count < limit && self->fAC < 0x7F) {
        r = fn_1_167AA8(self, (char*)self + 0x69, (char*)self + 0xAC, self->fAC);
        if (r == 0) {
            r = CARDGetAttributes(self->fC, self->fAC, &attr);
            if (r == 0) {
                r = CARDGetStatus(self->fC, self->fAC, &info);
            }
        } else if (r == -4) {
            self->fAC = -1;
            return 1;
        }
        if (r != 0) {
            self->fAC = -1;
            ((Rel166098SlotD4)REL166098_VT(self)[0xD4 / 4])(self);
            return 0;
        }
        self->fAC += 1;
        entry->f0 = 0;
        fn_1_13A368((char*)entry + 1, (const char*)&info, 0x21);
        entry->f24 = info.f20;
        entry->f28 = 1;
        entry->f29 = 1;
        entry->f2A = (attr >> 4) & 1;
        entry->f2B = (attr >> 3) & 1;
        entry->f2C = 0;
        entry->f2D = 1;
        entry++;
        *count += 1;
    }
    return 1;
}
