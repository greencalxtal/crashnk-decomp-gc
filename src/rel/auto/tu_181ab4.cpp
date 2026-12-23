// REL unit .text 0x181AB4-0x181B14 (Level data and scene object classes).
// Looks up element idx of the container at +0x8 (array at +0x10, count at
// +0x8 of the container). Returns 0 when out of range or empty, else the
// 64-bit result of the element's vtable slot 0x70. The array base goes in r4
// of the call, as in retail.
//
// EQUIVALENT (retail: build/GCNE7D/main_rel/asm/auto/tu_181ab4.s).

typedef unsigned char u8;
typedef unsigned long long u64;
typedef signed int s32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))

extern "C" {
u64 fn_1_181AB4(void* self) {
    void* cont = P(self, 0x08);
    s32 idx = W(self, 0x10);
    if (idx >= W(cont, 0x08)) return 0;
    void* arr = P(cont, 0x10);
    void* elem = P(arr, idx * 4);
    if (elem == 0) return 0;
    void** vt = *(void***)elem;
    return ((u64 (*)(void*, void*))vt[0x70 / 4])(elem, arr);
}
}
