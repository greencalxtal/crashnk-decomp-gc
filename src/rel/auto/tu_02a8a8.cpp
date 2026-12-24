// main_rel unit .text 0x2A8A8-0x2A8E8
// Fills a 0x14-byte event record.

typedef unsigned long u32;
typedef unsigned char u8;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" char lbl_1_data_35B8[];
extern "C" char lbl_1_data_35C8[];
extern "C" char lbl_1_data_3698[];

extern "C" char* fn_1_2A8A8(char* self, u32 a, u8 b) {
    FLD(u32, self, 0x0) = a;
    FLD(char*, self, 0x4) = lbl_1_data_35B8;
    FLD(char*, self, 0x4) = lbl_1_data_35C8;
    FLD(u8, self, 0x8) = b;
    FLD(u32, self, 0xc) = 1;
    FLD(char*, self, 0x4) = lbl_1_data_3698;
    FLD(unsigned short, self, 0x10) = b;
    return self;
}
