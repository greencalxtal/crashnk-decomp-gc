// REL unit .text 0x242A8C..0x242BD0 (Havok physics): constructor of a Havok
// registry object. It stores two base vtables (lbl_1_data_3CF0 then
// lbl_1_data_34A98), clears +8/+0xC/+0x10 and appends six singletons obtained
// from fn_1_24D228, fn_1_24DF2C, fn_1_248E40, fn_1_2414D0, fn_1_24ACC8 and
// fn_1_2523BC through fn_1_23A1C8(&vec at +8, end, 1, &value); returns self.
// Read from build/GCNE7D/main_rel/asm/auto/tu_242a8c.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8 lbl_1_data_3CF0[];
extern "C" u8 lbl_1_data_34A98[];
extern "C" void* fn_1_24D228(void);
extern "C" void* fn_1_24DF2C(void);
extern "C" void* fn_1_248E40(void);
extern "C" void* fn_1_2414D0(void);
extern "C" void* fn_1_24ACC8(void);
extern "C" void* fn_1_2523BC(void);
extern "C" void fn_1_23A1C8(void* vec, void* pos, u32 n, void* item);

static inline void append(void* self, void* value) {
    fn_1_23A1C8((u8*)self + 8, (u8*)W(self, 0x10) + 4 * W(self, 0xC), 1,
                value);
}

extern "C" void* fn_1_242A8C(void* self) {
    W(self, 0) = (u32)lbl_1_data_3CF0;
    W(self, 0) = (u32)lbl_1_data_34A98;
    W(self, 8) = 0;
    W(self, 0xC) = 0;
    W(self, 0x10) = 0;
    void* v;
    v = fn_1_24D228();
    append(self, &v);
    v = fn_1_24DF2C();
    append(self, &v);
    v = fn_1_248E40();
    append(self, &v);
    v = fn_1_2414D0();
    append(self, &v);
    v = fn_1_24ACC8();
    append(self, &v);
    v = fn_1_2523BC();
    append(self, &v);
    return self;
}
