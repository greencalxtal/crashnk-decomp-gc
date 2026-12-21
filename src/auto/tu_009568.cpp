// REL unit .text 0x9568..0x96F4 (auto/tu_009568): constructor-style initialiser
// for a 0x14C-byte object. fn_1_9568 resets the word at +0x40 (fn_1_9468),
// stores its second argument at +0x44, then copies the 0x4C-byte parameter
// block at lbl_1_bss_27C4 into +0x4C..+0x88 (words, with bytes at +0x7C and
// +0x84 taken from block offsets 0x30 and 0x38). It clears the flag bytes and
// words at +0x85, +0x8C, +0xC9, +0xCC, +0x10D and +0x110, and sets the
// self pointer at +0x118 and +0x130 and +0x140. The objects at +0x48, +0x120
// and +0x138 are written several times in sequence (the later stores win in
// retail as well), and the 0x11C, 0x124, 0x134, 0x13C and 0x144 fields
// follow. It ends with a call to fn_1_138698 whose result goes to +0x148 and
// returns the object.
//
// Retail stores in order: 0x44, 0x48 (lbl_1_data_1C04, then lbl_1_data_1BE8),
// the 0x4C..0x88 copy, the zero fields, 0x118 (self), 0x48 (lbl_1_data_1BCC),
// 0x11C = 0x16, 0x120 (1C04, BB0, B94), 0x124 = 0, 0x130 (self), 0x134 = 0x15,
// 0x138 (1C04, B78, B5C), 0x13C = byte at lbl_1_data_1B58, 0x140 (self),
// 0x144 = 0x17, then 0x148 = fn_1_138698(arg1, 0x10, 0x10, block[0x3C], 0x17,
// &B5C, &B58, &B78).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef unsigned char u8;

extern "C" {
void* lbl_1_data_1B5C[];
void* lbl_1_data_1B78[];
void* lbl_1_data_1B94[];
void* lbl_1_data_1BB0[];
void* lbl_1_data_1BCC[];
void* lbl_1_data_1BE8[];
void* lbl_1_data_1C04[];
u8 lbl_1_data_1B58[];
u32 lbl_1_bss_27C4[];
void fn_1_9468(void* p);
int fn_1_138698(int a, int b, int c, int d, int e, void* f, u8* g, void* h);
}

#define OBJ_WORD(p, off) (*(u32*)((u8*)(p) + (off)))
#define OBJ_PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define OBJ_BYTE(p, off) (*(u8*)((u8*)(p) + (off)))

extern "C" void* fn_1_9568(void* self, int arg1) {
    fn_1_9468(self);
    OBJ_WORD(self, 0x44) = (u32)arg1;
    OBJ_PTR(self, 0x48) = lbl_1_data_1C04;
    OBJ_PTR(self, 0x48) = lbl_1_data_1BE8;

    // Parameter block copy: words 0..11 to +0x4C..+0x78.
    OBJ_WORD(self, 0x4C) = lbl_1_bss_27C4[0];
    OBJ_WORD(self, 0x50) = lbl_1_bss_27C4[1];
    OBJ_WORD(self, 0x54) = lbl_1_bss_27C4[2];
    OBJ_WORD(self, 0x58) = lbl_1_bss_27C4[3];
    OBJ_WORD(self, 0x5C) = lbl_1_bss_27C4[4];
    OBJ_WORD(self, 0x60) = lbl_1_bss_27C4[5];
    OBJ_WORD(self, 0x64) = lbl_1_bss_27C4[6];
    OBJ_WORD(self, 0x68) = lbl_1_bss_27C4[7];
    OBJ_WORD(self, 0x6C) = lbl_1_bss_27C4[8];
    OBJ_WORD(self, 0x70) = lbl_1_bss_27C4[9];
    OBJ_WORD(self, 0x74) = lbl_1_bss_27C4[10];
    OBJ_WORD(self, 0x78) = lbl_1_bss_27C4[11];
    OBJ_BYTE(self, 0x7C) = ((u8*)lbl_1_bss_27C4)[0x30];
    OBJ_WORD(self, 0x80) = lbl_1_bss_27C4[13];
    OBJ_BYTE(self, 0x84) = ((u8*)lbl_1_bss_27C4)[0x38];
    OBJ_BYTE(self, 0x85) = 0;
    OBJ_WORD(self, 0x88) = lbl_1_bss_27C4[15];

    OBJ_BYTE(self, 0x8C) = 0;
    OBJ_BYTE(self, 0xC9) = 0;
    OBJ_WORD(self, 0xCC) = 0;
    OBJ_BYTE(self, 0x10D) = 0;
    OBJ_WORD(self, 0x110) = 0;
    OBJ_PTR(self, 0x118) = self;
    OBJ_PTR(self, 0x48) = lbl_1_data_1BCC;
    OBJ_WORD(self, 0x11C) = 0x16;
    OBJ_PTR(self, 0x120) = lbl_1_data_1C04;
    OBJ_PTR(self, 0x120) = lbl_1_data_1BB0;
    OBJ_WORD(self, 0x124) = 0;
    OBJ_PTR(self, 0x130) = self;
    OBJ_PTR(self, 0x120) = lbl_1_data_1B94;
    OBJ_WORD(self, 0x134) = 0x15;
    OBJ_PTR(self, 0x138) = lbl_1_data_1C04;
    OBJ_PTR(self, 0x138) = lbl_1_data_1B78;
    OBJ_BYTE(self, 0x13C) = lbl_1_data_1B58[0];
    OBJ_PTR(self, 0x140) = self;
    OBJ_PTR(self, 0x138) = lbl_1_data_1B5C;
    OBJ_WORD(self, 0x144) = 0x17;
    OBJ_WORD(self, 0x148) = (u32)fn_1_138698(arg1, 0x10, 0x10, (int)lbl_1_bss_27C4[15],
                                             0x17, lbl_1_data_1B5C, lbl_1_data_1B58,
                                             lbl_1_data_1B78);
    return self;
}
