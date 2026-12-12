// REL unit .text 0x24524C..0x245344 (Havok physics): a lookup and the
// destructor of a Havok helper.
// fn_1_24524C(self) resolves self->8->0xF0->0xF0 with self->0xC through
// fn_1_254C64, stores the result at self->8->0xF4, and on success copies its
// +0x100 into self->8->0xF8->0x6C, otherwise passes &lbl_1_rodata_183F8 to
// fn_1_2417DC.
// fn_1_2452B8(self, s16 arg) is the destructor chain (34C0C, release of +0xC
// through fn_1_236D24, 34BFC, 3CF0) and frees through fn_1_236F64(self,
// self->4, 0x1A) when arg > 0; returns self.
// Read from build/GCNE7D/main_rel/asm/auto/tu_24524c.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8 lbl_1_data_34C0C[];
extern "C" u8 lbl_1_data_34BFC[];
extern "C" u8 lbl_1_data_3CF0[];
extern "C" u8 lbl_1_rodata_183F8[];
extern "C" void* fn_1_254C64(void* a, u32 b);
extern "C" void fn_1_2417DC(void* p);
extern "C" void fn_1_236D24(void* p);
extern "C" void fn_1_236F64(void* self, u32 a, s32 b);

extern "C" void fn_1_24524C(void* self) {
    void* p = (void*)W((void*)W(self, 8), 0xF0);
    void* q = (void*)W(p, 0xF0);
    void* r = fn_1_254C64(q, W(self, 0xC));
    W((void*)W(self, 8), 0xF4) = (u32)r;
    if (r != 0)
        W((void*)W((void*)W(self, 8), 0xF8), 0x6C) = W(r, 0x100);
    else
        fn_1_2417DC(lbl_1_rodata_183F8);
}

extern "C" void* fn_1_2452B8(void* self, s16 arg) {
    if (self == 0)
        return self;
    W(self, 0) = (u32)lbl_1_data_34C0C;
    fn_1_236D24((void*)W(self, 0xC));
    if (self != 0) {
        W(self, 0) = (u32)lbl_1_data_34BFC;
        if (self != 0)
            W(self, 0) = (u32)lbl_1_data_3CF0;
    }
    if (arg > 0)
        fn_1_236F64(self, W(self, 4), 0x1A);
    return self;
}
