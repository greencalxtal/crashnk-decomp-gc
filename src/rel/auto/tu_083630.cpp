// main_rel unit .text 0x83630-0x83778 (game progression and unlocks)
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores as retail;
// struct fields go through byte offsets because the struct is not typed yet.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define FIELD(T, p, off) (*(T*)((u8*)(p) + (off)))

extern void* lbl_1_bss_28B0;

extern "C" {
s32 fn_1_84BD0(void* a);
s32 fn_1_85AA0(void* a);
s32 fn_1_860B4(void* a);
s32 fn_1_86898(void* a);
s32 fn_1_89AA0(void* a, void* b, s32 kind);
}

extern "C" s32 fn_1_83630(void* self) {
    s32 total = fn_1_84BD0(FIELD(void*, self, 0x8)) + 0x50;
    total += fn_1_85AA0(FIELD(void*, self, 0x10));
    total += fn_1_860B4(FIELD(void*, self, 0x18));
    total += fn_1_86898(FIELD(void*, self, 0x14));
    return total;
}

// modes 3, 4, 5 pick kinds 0, 1, 2
extern "C" s32 fn_1_83694(void* self) {
    s32 kind = 0;
    switch (FIELD(s32, self, 0x1A4)) {
    case 3:
        kind = 0;
        break;
    case 4:
        kind = 1;
        break;
    case 5:
        kind = 2;
        break;
    }
    return fn_1_89AA0(FIELD(void*, self, 0x20), FIELD(void*, lbl_1_bss_28B0, 0x17C), kind);
}

extern "C" s32 fn_1_83708(void* self, s32 mode) {
    s32 kind = 0;
    switch (mode) {
    case 3:
        kind = 0;
        break;
    case 4:
        kind = 1;
        break;
    case 5:
        kind = 2;
        break;
    }
    return fn_1_89AA0(FIELD(void*, self, 0x20), FIELD(void*, lbl_1_bss_28B0, 0x17C), kind);
}
