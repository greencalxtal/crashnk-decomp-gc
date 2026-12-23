// REL unit .text 0x181B20-0x181B80 (Level data and scene object classes).
// Same shape as fn_1_181AB4 with vtable slot 0x74.
//
// EQUIVALENT (retail: build/GCNE7D/main_rel/asm/auto/tu_181b20.s).

typedef unsigned char u8;
typedef unsigned long long u64;
typedef signed int s32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))

extern "C" {
u64 fn_1_181B20(void* self) {
    void* cont = P(self, 0x08);
    s32 idx = W(self, 0x10);
    if (idx >= W(cont, 0x08)) return 0;
    void* arr = P(cont, 0x10);
    void* elem = P(arr, idx * 4);
    if (elem == 0) return 0;
    void** vt = *(void***)elem;
    return ((u64 (*)(void*, void*))vt[0x74 / 4])(elem, arr);
}
}
