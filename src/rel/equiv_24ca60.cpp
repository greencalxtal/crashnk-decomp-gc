// REL unit .text 0x24CA60..0x24CB2C (Havok physics): constructor of a Havok
// registry object: two base vtables (lbl_1_data_3CF0 then lbl_1_data_35150),
// +8/+0xC/+0x10 cleared, then three singletons from fn_1_247D64,
// fn_1_24C18C and fn_1_251008 appended through fn_1_23A1C8(&vec at +8, end,
// 1, &value); returns self.
// Read from build/GCNE7D/main_rel/asm/auto/tu_24ca60.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8 lbl_1_data_3CF0[];
extern "C" u8 lbl_1_data_35150[];
extern "C" void* fn_1_247D64(void);
extern "C" void* fn_1_24C18C(void);
extern "C" void* fn_1_251008(void);
extern "C" void fn_1_23A1C8(void* vec, void* pos, u32 n, void* item);

static inline void append(void* self, void* value) {
    fn_1_23A1C8((u8*)self + 8, (u8*)W(self, 0x10) + 4 * W(self, 0xC), 1,
                value);
}

extern "C" void* fn_1_24CA60(void* self) {
    W(self, 0) = (u32)lbl_1_data_3CF0;
    W(self, 0) = (u32)lbl_1_data_35150;
    W(self, 8) = 0;
    W(self, 0xC) = 0;
    W(self, 0x10) = 0;
    void* v;
    v = fn_1_247D64();
    append(self, &v);
    v = fn_1_24C18C();
    append(self, &v);
    v = fn_1_251008();
    append(self, &v);
    return self;
}
