// REL unit .text 0x165C18..0x165C88: initialises an object: argument
// at +0, the lbl_1_data_1DEEC vtable pointer at +4, a byte flag 1 at
// +8, -1 at +0xC and +0x10 and zeroes at +0x14/+0x18/+0x1C, then calls
// virtual slot 0x68 (through the new vtable) with (-1, 1) and returns
// the object.
// Names are placeholders: only offsets and callees are verified from
// the retail code.
typedef unsigned char u8;
typedef signed long s32;

extern "C" {
extern char lbl_1_data_1DEEC;
}

struct Rel165C18Obj {
    s32 f0;      // 0x00
    void* vt;    // 0x04
    u8 f8;       // 0x08
    u8 pad9[3];
    s32 fC;      // 0x0C
    s32 f10;     // 0x10
    s32 f14;     // 0x14
    s32 f18;     // 0x18
    s32 f1C;     // 0x1C
};

typedef void (*Rel165C18Slot68)(void*, s32, s32);

extern "C" Rel165C18Obj* fn_1_165C18(Rel165C18Obj* self, s32 arg1) {
    self->f0 = arg1;
    self->vt = &lbl_1_data_1DEEC;
    self->f8 = 1;
    self->fC = -1;
    self->f10 = -1;
    self->f14 = 0;
    self->f18 = 0;
    self->f1C = 0;
    ((Rel165C18Slot68)((void**)self->vt)[0x68 / 4])(self, -1, 1);
    return self;
}
