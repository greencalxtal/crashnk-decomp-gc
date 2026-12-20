// REL unit .text 0x4C14..0x4DAC (auto/tu_004c14), function fn_1_4C14: the
// constructor of the track-loading server object. It takes the owner
// (allocator) and the object. The object gets its own field defaults
// (+0x08 = 0x65, +0x10 = 3, +0x36C = 0x14, +0x37C = 10000, two 0.1/0.0
// floats), a shared global at lbl_1_bss_48F78 (created once through the
// owner's vtable +0x1C with size 0x18 and fn_1_1690B4), a 0x14-byte child
// with a 0x140-bit array (0x28 bytes, cleared with memset) stored at +0x3C,
// then the "CNK SERVER" name copy (fn_1_50B0) and fn_1_50D8 with seven
// constant arguments. Returns self.
//
// Field offsets, vtable slots, call arguments and constants were read from
// the retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_004c14.s).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

// Virtual slot +0x1C of an object whose first word is its vtable pointer.
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])
typedef void* (*AllocFn)(void* self, u32 size);
#define ALLOC(o, n) (((AllocFn)VFN(o, 0x1C))(o, n))

extern "C" {
extern void* lbl_1_bss_48F78;
extern f32 lbl_1_rodata_158[];   // 0.1f
extern f32 lbl_1_rodata_15C[];   // 0.0f
extern u8 lbl_1_data_D28[];      // "CNK SERVER"

void* fn_1_1690B4(void* a, void* owner);
void fn_1_50B0(void* self, void* name);
void fn_1_50D8(void* self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void* memset(void* dst, s32 val, u32 n);
}

// 0x4C14: constructor.
extern "C" void* fn_1_4C14(void* self, void* owner) {
    u8* s = (u8*)self;

    *(void**)(s + 0x00) = owner;
    s[0x04] = 0;                              // stb
    *(u32*)(s + 0x08) = 0x65;
    *(u32*)(s + 0x0C) = 0;
    *(u32*)(s + 0x10) = 3;
    *(u32*)(s + 0x360) = 0;
    s[0x368] = 0;
    s[0x369] = 0;
    *(u32*)(s + 0x36C) = 0x14;
    *(f32*)(s + 0x370) = lbl_1_rodata_158[0];
    *(u32*)(s + 0x374) = 0;
    *(u32*)(s + 0x378) = 0;
    *(u32*)(s + 0x37C) = 0x2710;
    *(f32*)(s + 0x380) = lbl_1_rodata_15C[0];
    *(u32*)(s + 0x384) = 0;
    *(f32*)(s + 0x388) = lbl_1_rodata_15C[0];

    // Shared global, created once.
    if (lbl_1_bss_48F78 == 0) {
        void* a = ALLOC(owner, 0x18);
        void* r = 0;
        if (a != 0) {
            r = fn_1_1690B4(a, owner);
        }
        lbl_1_bss_48F78 = r;
    }

    // Child object with a 0x140-bit array.
    u8* child = (u8*)ALLOC(owner, 0x14);
    if (child != 0) {
        *(void**)(child + 0x00) = owner;
        *(u32*)(child + 0x08) = 0x140;
        *(void**)(child + 0x04) = ALLOC(owner, 0x28);
        u32 n = *(u32*)(child + 0x08);
        u32 rem = n & 7;
        if (rem != 0) {
            n += 8 - rem;
        }
        memset(*(void**)(child + 0x04), 0, n >> 3);
        *(u32*)(child + 0x0C) = 0;
        *(u32*)(child + 0x10) = 0;
    }
    *(void**)(s + 0x3C) = child;

    fn_1_50B0(self, lbl_1_data_D28);
    fn_1_50D8(self, 0, 0, 3, 9, 2, 0, 0);
    return self;
}
