// REL unit .text 0x99DF4..0x9A170 (cut from auto/tu_0984c4): four functions
// of one stat block. self+0x10 holds a 0x350-byte base block; self+0x360 holds
// a table of 0x13C-byte entries; self+0x1720 holds a second 0x350-byte block.
//
// Names are local placeholders: offsets, sizes and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void* memcpy(void*, const void*, u32);
extern "C" void fn_1_99EA0(void* self, void* dst, void* scale);

// Copies the base block into out and scales it by table entry idx-1.
extern "C" void fn_1_99DF4(void* self, u32 idx, void* out) {
    memcpy(out, (u8*)self + 0x10, 0x350);
    fn_1_99EA0(self, out, (u8*)self + 0x360 + (idx - 1) * 0x13C);
}

// Copies the 0x350-byte block at self+0x1720 to dst. r4 is not read.
extern "C" void fn_1_99E58(void* self, u32, void* dst) {
    memcpy(dst, (u8*)self + 0x1720, 0x350);
}

// Returns the address of table entry idx-1 at self+0x48C.
extern "C" void* fn_1_99E88(void* self, u32 idx) {
    return (u8*)self + 0x48C + (idx - 1) * 0x13C;
}

// Component-wise scale of the block at dst by the table entry at scale. self
// is not read (retail reuses r3 as the loop index). scale is not const:
// retail reloads it after each store to dst.
#define SCALE_F(dofs, sofs) d[(dofs) / 4] *= s[(sofs) / 4]

extern "C" void fn_1_99EA0(void* self, void* dst, void* scale) {
    float* d = (float*)dst;
    float* s = (float*)scale;
    SCALE_F(0x20, 0x00);
    SCALE_F(0x24, 0x04);
    SCALE_F(0x2C, 0x08);
    SCALE_F(0x30, 0x0C);
    SCALE_F(0x38, 0x10);
    SCALE_F(0x6C, 0x14);
    SCALE_F(0x70, 0x18);
    SCALE_F(0x74, 0x1C);
    SCALE_F(0x78, 0x20);
    SCALE_F(0xA4, 0x14);
    SCALE_F(0xA8, 0x18);
    SCALE_F(0x7C, 0x24);
    SCALE_F(0x80, 0x28);
    SCALE_F(0x84, 0x2C);
    SCALE_F(0x88, 0x30);
    SCALE_F(0x8C, 0x34);
    SCALE_F(0x90, 0x38);
    SCALE_F(0x94, 0x3C);
    SCALE_F(0x98, 0x40);
    SCALE_F(0x9C, 0x44);
    SCALE_F(0xA0, 0x48);
    SCALE_F(0xA4, 0x4C);
    SCALE_F(0xA8, 0x50);
    SCALE_F(0x12C, 0x54);
    SCALE_F(0x130, 0x58);
    SCALE_F(0x134, 0x5C);
    SCALE_F(0x138, 0x60);
    SCALE_F(0x13C, 0x64);
    SCALE_F(0x140, 0x68);
    SCALE_F(0x144, 0x6C);
    SCALE_F(0x148, 0x70);
    SCALE_F(0x14C, 0x74);
    SCALE_F(0x150, 0x78);
    SCALE_F(0x154, 0x7C);
    SCALE_F(0x158, 0x80);
    SCALE_F(0x15C, 0x84);
    SCALE_F(0x17C, 0x88);
    SCALE_F(0x184, 0x8C);
    SCALE_F(0x188, 0x90);
    SCALE_F(0x18C, 0x94);
    SCALE_F(0x190, 0x98);
    for (u32 i = 0; i < 12; i++) {
        u32 off = i * 12;
        *(float*)((u8*)d + 0x194 + off) *= *(float*)((u8*)s + 0x9C + off);
        *(float*)((u8*)d + 0x198 + off) *= *(float*)((u8*)s + 0xA0 + off);
    }
}
