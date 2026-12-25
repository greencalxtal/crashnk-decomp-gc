// REL unit .text 0x5FDA8..0x5FEEC (hot census functions, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_5FDA8: maps a small enum to one of the string/record pointers in
//   lbl_1_data_B318 (two chained switches; case tables read from the retail
//   jump table relocations).
// - fn_1_5FE7C: when the child's +0x8C id grows, rebases a counter at
//   +0x90C/+0x910 to a multiple of 10.
// Field offsets and branch structure from the retail disassembly.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define P(p, off) ((void*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))

extern "C" u8 lbl_1_data_B318;
extern "C" void* lbl_1_bss_84C0;

extern "C" void* fn_1_5FDA8(s32 a) {
    s32 k;
    switch (a) {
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
        k = 4;
        break;
    default:
        k = 0;
        break;
    }
    switch (k) {
    case 0:
        return &lbl_1_data_B318 + 0x16D8;
    case 1:
        return &lbl_1_data_B318 + 0x16F0;
    case 2:
        return &lbl_1_data_B318 + 0x1704;
    case 3:
        return &lbl_1_data_B318 + 0x1718;
    case 4:
        if (a < 27 && a >= 23) {
            return &lbl_1_data_B318 + 0x172C;
        }
        return &lbl_1_data_B318 + 0x1740;
    default:
        return &lbl_1_data_B318 + 0x174;
    }
}

extern "C" void fn_1_5FE7C(void* self) {
    void* child = *(void**)P(self, 8);
    u32 v = U32(child, 0x8C);
    s32 old = *(s32*)((u8*)self + 0x908);
    if (v == (u32)old) {
        return;
    }
    if ((s32)v > old) {
        s32 n;
        s32 prev = *(s32*)((u8*)self + 0x90C);
        void* p = *(void**)((u8*)lbl_1_bss_84C0 + 0x10);
        n = *(s32*)((u8*)p + 0xC) - *(s32*)((u8*)p + 8);
        n = n < 0 ? 0 : n;
        s32 m = n - n % 10;
        U32(self, 0x910) = m - prev;
        U32(self, 0x90C) = m;
    }
    U32(self, 0x908) = v;
}
