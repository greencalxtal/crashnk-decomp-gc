// REL unit .text 0x181B8C-0x181E70 (Level data and scene object classes):
// six functions over the indexed element table at self+0x8 (count at +0x8 of
// the container, array at +0x10) and the strided block at self+0xC (+0x10,
// 0x40-byte entries). Non-null elements dispatch through vtable slots
// 0x50 / 0x58 / 0x60 / 0x68; null elements call the fn_800A6E3C / fn_800AAAA8 /
// fn_800A6EFC helpers on the strided entry.
//
// EQUIVALENT, not matching (retail: build/GCNE7D/main_rel/asm/auto/tu_181b8c.s).
// Register allocation and frame layout differ; the calls, argument values,
// vtable slots and branch structure are the same.

typedef unsigned char u8;
typedef signed int s32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))

extern "C" {
extern char lbl_802399F0;

void fn_800A6E3C(void* a0, void* a1);
void fn_800AAAA8(void* q, const void* m);
void fn_800A6EFC(void* a, void* b);

s32 fn_1_181B8C(void* self, void* a4) {
    void* cont = P(self, 0x08);
    s32 idx = W(self, 0x10);
    if (idx >= W(cont, 0x08)) {
        fn_800A6E3C(a4, (void*)&lbl_802399F0);
        return 1;
    }
    void* elem = P(P(cont, 0x10), idx * 4);
    if (elem == 0) {
        void* arr = P(P(self, 0x0C), 0x10);
        fn_800A6E3C(a4, (u8*)arr + (idx << 6));
        return 1;
    }
    void** vt = *(void***)elem;
    return ((s32 (*)(void*, void*))vt[0x50 / 4])(elem, a4);
}

s32 fn_1_181C1C(void* self, void* a4) {
    void* cont = P(self, 0x08);
    s32 idx = W(self, 0x10);
    if (idx >= W(cont, 0x08)) return 0;
    void* elem = P(P(cont, 0x10), idx * 4);
    if (elem == 0) {
        void* arr = P(P(self, 0x0C), 0x10);
        fn_800AAAA8(a4, (u8*)arr + (idx << 6));
        return 1;
    }
    void** vt = *(void***)elem;
    return ((s32 (*)(void*, void*))vt[0x58 / 4])(elem, a4);
}

s32 fn_1_181C9C(void* self, void* a4) {
    u8 tmp[0x48];
    void** vt = *(void***)self;
    s32 r = ((s32 (*)(void*, void*))vt[0x50 / 4])(self, tmp);
    fn_800AAAA8(a4, tmp);
    return r;
}

s32 fn_1_181CF0(void* self, void* a4, void* a5) {
    void* cont = P(self, 0x08);
    s32 idx = W(self, 0x10);
    if (idx >= W(cont, 0x08)) return 0;
    void* elem = P(P(cont, 0x10), idx * 4);
    if (elem == 0) {
        void* arr = P(P(self, 0x0C), 0x10);
        fn_800AAAA8(a4, (u8*)arr + (idx << 6));
        void* arr2 = P(P(self, 0x0C), 0x10);
        fn_800A6EFC((u8*)arr2 + (idx << 6), a5);
        return 1;
    }
    void** vt = *(void***)elem;
    return ((s32 (*)(void*, void*))vt[0x60 / 4])(elem, a4);
}

s32 fn_1_181DA0(void* self, void* a4, void* a5, void* a7, void* a8) {
    u8 tmp[0x48];
    void** vt = *(void***)self;
    s32 r = ((s32 (*)(void*, void*, void*, void*))vt[0x50 / 4])(self, tmp, a7, a8);
    fn_800AAAA8(a4, tmp);
    fn_800A6EFC(tmp, a5);
    return r;
}

s32 fn_1_181E14(void* self) {
    void* cont = P(self, 0x08);
    s32 idx = W(self, 0x10);
    if (idx >= W(cont, 0x08)) return 0;
    void* arr = P(cont, 0x10);
    void* elem = P(arr, idx * 4);
    if (elem == 0) return 0;
    void** vt = *(void***)elem;
    return ((s32 (*)(void*, void*))vt[0x68 / 4])(elem, arr);
}
}
