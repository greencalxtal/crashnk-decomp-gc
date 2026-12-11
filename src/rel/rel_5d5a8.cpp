// REL unit .text 0x5D5A8..0x5D6C8 (hot census function, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): fn_1_5D5A8 switches on the
// byte at +0xC (the case table read from the retail jump-table relocations),
// updates the visibility flag handed to fn_1_6C43C, hides the widget when the
// child is visible, then runs the four per-frame updaters. Offsets and branch
// structure from the retail disassembly.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define P(p, off) ((void*)((u8*)(p) + (off)))
#define U8(p, off) (*(u8*)((u8*)(p) + (off)))

extern "C" void fn_1_6C43C(void* a, u32 b);
extern "C" void fn_1_6C160(void* a, u32 b, u32 c);
extern "C" void fn_1_6C0D8(void* a);
extern "C" void fn_1_5BD04(void* self);
extern "C" void fn_1_5C6FC(void* self);
extern "C" void fn_1_5CDEC(void* self);
extern "C" void fn_1_5D324(void* self);

extern "C" void fn_1_5D5A8(void* self) {
    s32 k;
    switch (U8(self, 0xC)) {
    case 0:
        k = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 14:
        k = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 13:
        k = 2;
        break;
    case 10:
    case 11:
    case 12:
    case 15:
        k = 3;
        break;
    case 7:
    case 8:
    case 9:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        k = 4;
        break;
    default:
        k = 0;
        break;
    }
    if (k != 4) {
        void* ch = *(void**)P(self, 8);
        u32 arg = 1;
        u8 vis = 1;
        if (U8(ch, 0x30) != 0 && U8(ch, 0x40) == 0) {
            vis = 0;
        }
        if (vis == 0 && U8(*(void**)P(self, 0x3C), 0x1E) != 8) {
            arg = 0;
        }
        fn_1_6C43C(*(void**)P(self, 0x4C), arg);
        if (U8(ch, 0x30) != 0) {
            fn_1_6C160(*(void**)P(self, 0x4C), 0, 0);
            fn_1_6C0D8(*(void**)P(self, 0x4C));
        }
    }
    fn_1_5BD04(self);
    fn_1_5C6FC(self);
    fn_1_5CDEC(self);
    fn_1_5D324(self);
}
