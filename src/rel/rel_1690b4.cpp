// REL unit .text 0x1690B4..0x169144: stores the holder at +0, zeroes
// +4/+8/+0xC, and lazily builds the singleton in lbl_1_bss_49064
// through allocator slot 0x1C (0x9F0 bytes) plus fn_1_1764A8
// construction. Returns the object.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern u32 lbl_1_bss_49064;
extern void* fn_1_1764A8(void* obj, void* holder);
}

struct Rel1690B4Obj {
    void* f0;
    void* f4;
    void* f8;
    void* fC;
};

typedef void* (*Rel1690B4Slot1C)(void* holder, u32 size);

extern "C" Rel1690B4Obj* fn_1_1690B4(Rel1690B4Obj* self, void* holder) {
    u32 r;
    self->f0 = holder;
    self->f4 = 0;
    self->f8 = 0;
    self->fC = 0;
    if (lbl_1_bss_49064 == 0) {
        r = (u32)((Rel1690B4Slot1C)(*(void***)holder)[0x1C / 4])(holder, 0x9F0);
        if (r != 0) {
            r = (u32)fn_1_1764A8((void*)r, holder);
        }
        lbl_1_bss_49064 = r;
    }
    return self;
}
