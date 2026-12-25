// REL unit .text 0x12FCDC..0x12FF6C: standings table accessors, the
// "player%dplace" lookups and one screen-element destructor.
#include "rel/postrace_dtor.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct Table {
    char pad0[0xB74];
    s32 values[1];
};

struct Rows {
    char pad0[0x38];
    s32 rows[8];
    s32 count;
};

struct Block {
    s32 v[64];
};

extern "C" {
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
s32 fn_1_4B37C(void* a, s32 b);
s32 fn_1_1D4A40(void* h);
s32 fn_1_12FE18(s32 index);
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_B834;
extern char lbl_1_data_173B4[];
extern char lbl_1_data_1778C[];
}

extern "C" void fn_1_12FCDC(void* self, const Block* src) {
    void* p = FLD(void*, self, 4);
    FLD(Block, p, 0x970) = src[0];
    FLD(Block, p, 0xA70) = src[1];
    FLD(s32, p, 0xB70) = src[2].v[0];
}

extern "C" s32 fn_1_12FD34(void* self, s32 key) {
    void* g = lbl_1_bss_B834;
    for (s32 i = 0; i < FLD(s32, self, 0x68); i++) {
        if (FLD(s32, self, 0x28 + i * 4) == FLD(s32, g, 0x168) &&
            FLD(s32, self, 0x8 + i * 4) == key) {
            return i;
        }
    }
    return -1;
}

extern "C" void fn_1_12FD90(void* self, s32 i, s32 value) {
    FLD(Table*, self, 4)->values[i] = value;
}

extern "C" s32 fn_1_12FDA4(s32 place) {
    s32 found = -1;
    for (s32 i = 0; i < fn_1_1D4A40(lbl_1_bss_53058); i++) {
        if (place == fn_1_12FE18(i)) {
            found = i;
            break;
        }
    }
    return found;
}

extern "C" s32 fn_1_12FE18(s32 index) {
    char name[0x40];
    fn_1_13A2DC(name, 0x40, lbl_1_data_173B4, index + 1);
    return fn_1_4B37C(name, 0) - 1;
}

extern "C" s32 fn_1_12FE64(void* self, s32 i) {
    return FLD(Table*, self, 4)->values[i];
}

extern "C" Elem* fn_1_12FE78(Elem* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1778C;
        clearRef(&self->unk28);
        for (s32 i = 0; i < ((Rows*)self)->count; i++) {
            ((Rows*)self)->rows[i] = 0;
        }
        refDtor(&self->unk28);
        rootDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
