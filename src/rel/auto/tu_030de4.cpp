// main_rel unit .text 0x30DE4-0x30E2C
// fn_1_30DE4 tail-calls the level-clear helper fn_1_30CAC; fn_1_30DEC fills the
// 0x14-byte record at its first argument (kind, two data pointers, flag, count).

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" void fn_1_30CAC(void);
extern "C" char lbl_1_data_35B8[];
extern "C" char lbl_1_data_35C8[];
extern "C" char lbl_1_data_3810[];

// Retail subtracts 4 from r3 before the tail call; fn_1_30CAC takes no
// arguments, so the adjusted pointer is dead and not passed.
extern "C" void fn_1_30DE4(char* self) {
    fn_1_30CAC();
}

// Retail stores the +4 pointer three times; only the last store (lbl_1_data_3810) is visible.
extern "C" void* fn_1_30DEC(char* self, u32 a, u32 b) {
    FLD(u32, self, 0x0) = a;
    FLD(char*, self, 0x4) = lbl_1_data_35B8;
    FLD(char*, self, 0x4) = lbl_1_data_35C8;
    FLD(u8, self, 0x8) = 5;
    FLD(u32, self, 0xc) = 1;
    FLD(char*, self, 0x4) = lbl_1_data_3810;
    FLD(u32, self, 0x10) = b;
    return self;
}
