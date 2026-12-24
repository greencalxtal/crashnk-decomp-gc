// main_rel unit .text 0x2D414-0x2D79C: spawns the racer objects of a race
// (fn_1_2D414), queues one into the holder's lists (fn_1_2D6E8) and two
// counter helpers. Names are local placeholders.

#include "rel/vv_inlines.h"

struct Holder {
    Allocator* allocator;  // 0x00
    u8 pad04[0x14];
    struct Lists {
        u8 pad0[4];
        List* list;        // 0x04
    }* lists;              // 0x18
};

struct Race {
    u8 pad0[0x54];
    s32 mode;              // 0x54
    s32 sub;               // 0x58
    s32 count;             // 0x5C
    u32 unk60;             // 0x60
};

struct Counts {
    s32 v[6];
};

extern "C" {
extern void* lbl_1_bss_1ED2C;
extern const Counts lbl_1_rodata_14164;
extern char* lbl_1_bss_8904;
extern Race* lbl_1_bss_27C0;
extern void* lbl_1_bss_22108;
extern void* lbl_1_bss_48F78;

s32 fn_1_275E0(void* recs);
s32 fn_1_27548(char* self, s32 idx);
void* fn_1_2756C(void* obj, s32 idx, s32 k);
s32 fn_1_80D60(void* a, s32 b);
s32 fn_1_59B08(s32 id);
void fn_1_9F060(void* a, int b, int c, void* d, void* e);
void* fn_1_63FAC(void* mem, Allocator* a, u8 id, s32 slot, s32 kind, void* t1, void* t2,
                 s32 p8, s32 p9, s32 p10);
void fn_1_661F4(void* self, void* arg);
void fn_1_169840(void* self, void* data);
void fn_1_2D6E8(Holder* self, void* obj);

static inline s32 kindOf(s32 v) {
    switch (v) {
    case 0: return 2;
    case 1: return 1;
    case 2: return 3;
    case 3: return 4;
    default: return 0;
    }
}

void fn_1_2D414(Holder* self) {
    u8 t1[16] __attribute__((aligned(16)));
    u8 t2[16] __attribute__((aligned(16)));
    void* info = lbl_1_bss_1ED2C;
    Counts counts = lbl_1_rodata_14164;

    s32 n = fn_1_275E0(lbl_1_bss_8904);
    for (s32 i = 0; i < n; i++) {
        s32 m = fn_1_27548(lbl_1_bss_8904, i);
        for (s32 j = 0; j < m; j++) {
            counts.v[*(s32*)((char*)fn_1_2756C(lbl_1_bss_8904, i, j) + 0x10)]++;
            fn_1_2756C(lbl_1_bss_8904, i, j);
        }
    }

    s32 num = lbl_1_bss_27C0->count;
    for (s32 k = 0; k < num; k++) {
        s32 slot;
        if (lbl_1_bss_27C0->mode == 0 && lbl_1_bss_27C0->sub == 1)
            slot = k;
        else
            slot = 7 - k;
        s32 kind = 0;
        if (lbl_1_bss_27C0->unk60 != 0) {
            kind = kindOf(fn_1_59B08(fn_1_80D60(info, k)));
            if (counts.v[kind] >= 2) {
                for (s32 c = 1; c < 5; c++) {
                    if (counts.v[c] < 2) {
                        kind = c;
                        break;
                    }
                }
            }
            counts.v[kind]++;
        }
        fn_1_9F060(lbl_1_bss_22108, slot, kind, t1, t2);
        u8 id = fn_1_80D60(info, k);
        Allocator* a = self->allocator;
        void* obj = a->alloc(0x238);
        if (obj != 0)
            obj = fn_1_63FAC(obj, a, id, slot, kind, t1, t2, 0, 0, 0);
        fn_1_2D6E8(self, obj);
    }

    if (lbl_1_bss_27C0->mode == 0 && lbl_1_bss_27C0->sub == 4)
        fn_1_661F4(self->allocator, self);
}

void fn_1_2D6E8(Holder* self, void* obj) {
    pushFront(self->lists->list, obj);
    fn_1_169840(lbl_1_bss_48F78, obj);
}

void fn_1_2D77C(char* self) {
    *(s32*)(self + 0x12C) += 1;
}

void fn_1_2D78C(char* self) {
    *(s32*)(self + 0x12C) -= 1;
}
}
