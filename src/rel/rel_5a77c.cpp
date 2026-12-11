// REL unit .text 0x5A77C..0x5A830 (hot census function, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): fn_1_5A77C reads a float
// from the global at lbl_1_bss_12C5C, derives two state words at +0xCD8 and
// +0xCDC from it, and skips the first when a live object reports busy.
// Field offsets and the exact branch structure are from the retail
// disassembly.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define P(p, off) ((void*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))

extern "C" void* lbl_1_bss_12C5C;
extern "C" f32 lbl_1_rodata_146D0;
extern "C" f32 fn_1_4ED20(void* a, void* b);
extern "C" u8 fn_1_6C478(void* a);

extern "C" void fn_1_5A77C(void* self) {
    f32 v = fn_1_4ED20(lbl_1_bss_12C5C, P(self, 0x58));
    U32(self, 0xCD8) = 0;
    void* obj = *(void**)P(self, 0x40);
    if (obj != 0 && fn_1_6C478(obj) != 0) {
        // busy: keep +0xCD8 at 0
    } else if (v < lbl_1_rodata_146D0) {
        U32(self, 0xCD8) = 2;
    } else {
        U32(self, 0xCD8) = 1;
    }
    U32(self, 0xCDC) = 0;
    if (v < lbl_1_rodata_146D0) {
        U32(self, 0xCDC) = 1;
    }
}
