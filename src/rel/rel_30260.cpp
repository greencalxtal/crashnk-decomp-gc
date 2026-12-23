// REL unit .text 0x30260..0x302FC: initialises a 0x44-byte object. Stores arg1 at
// +0, calls fn_1_AE7C0 on +4, points +0xC at a data label and +4 at that label
// + 8, zeroes +0x38/+0x40, sets +0x3C to 1, copies a word from the global at
// 0x84C0 into +0x14, and uses the object at global(0x27C0) + 0x120 as the
// timer block (+0x10): clears its +8 and calls fn_1_9550 on its +0x10.
// Returns the object.
//
// Names are local placeholders: only offsets, symbols and callees are verified
// from retail.

typedef int s32;
typedef unsigned char u8;

struct Game84 {
    char pad0[4];
    s32 unk4;               // 0x04
};

struct Timer {
    char pad0[8];
    s32 unk8;               // 0x08
    char pad0C[4];
    void* unk10;            // 0x10
};

struct Obj {
    s32 unk0;               // 0x00: arg1
    char* unk4;             // 0x04: data label + 8
    char pad08[4];
    char* unkC;             // 0x0C: data label
    Timer* unk10;           // 0x10: global(0x27C0) + 0x120
    s32 unk14;              // 0x14: copied from global(0x84C0)->unk4
    char pad18[0x20];
    s32 unk38;              // 0x38
    u8 unk3C;               // 0x3C
    char pad3D[3];
    s32 unk40;              // 0x40
};

extern "C" {
extern char lbl_1_data_37F4;
extern char* lbl_1_bss_27C0;
extern Game84* lbl_1_bss_84C0;
void fn_1_AE7C0(void* p);
void fn_1_9550(void* handle, void* block);
}

extern "C" void* fn_1_30260(Obj* self, s32 arg1) {
    self->unk0 = arg1;
    fn_1_AE7C0((char*)self + 4);
    self->unkC = &lbl_1_data_37F4;
    self->unk4 = (char*)&lbl_1_data_37F4 + 8;
    self->unk38 = 0;
    self->unk3C = 1;
    self->unk40 = 0;
    volatile s32 spill = 0;  // retail keeps a zeroed stack slot here
    Timer* t = (Timer*)(lbl_1_bss_27C0 + 0x120);
    self->unk10 = t;
    self->unk14 = lbl_1_bss_84C0->unk4;
    t->unk8 = 0;
    fn_1_9550(t->unk10, t);
    return self;
}
