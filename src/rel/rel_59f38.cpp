// REL unit .text 0x59F38..0x59FB0 (unidentified race code): copies a
// 0x1C-byte spawn record (floats 0x0..0x10, bytes 0x14..0x1B) into the race
// object fields at 0x88 and 0x8B0..0x8CF.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define B(p, o) (*((u8*)(p) + (o)))

extern "C" void fn_1_59F38(void* self, s32 id, void* rec) {
    *(s32*)((u8*)self + 0x8B0) = id;
    u8 b16 = B(rec, 0x16);
    f32 f0 = F(rec, 0);
    B(self, 0xC6C) = b16;
    F(self, 0x88) = f0;
    F(self, 0x8B4) = f0;
    F(self, 0x8B8) = F(rec, 4);
    F(self, 0x8BC) = F(rec, 8);
    F(self, 0x8C0) = F(rec, 0xC);
    F(self, 0x8C4) = F(rec, 0x10);
    B(self, 0x8C8) = B(rec, 0x14);
    B(self, 0x8C9) = B(rec, 0x15);
    B(self, 0x8CA) = b16;
    B(self, 0x8CB) = B(rec, 0x17);
    B(self, 0x8CC) = B(rec, 0x18);
    B(self, 0x8CD) = B(rec, 0x19);
    B(self, 0x8CE) = B(rec, 0x1A);
    B(self, 0x8CF) = B(rec, 0x1B);
}
