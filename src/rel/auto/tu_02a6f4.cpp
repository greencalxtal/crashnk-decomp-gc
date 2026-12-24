// main_rel unit .text 0x2A6F4-0x2A7B0
// fn_1_2A6F4 fills a 0x14-byte event record; fn_1_2A734 reads one bit from a
// message bitstream and forwards it.

typedef unsigned long u32;
typedef unsigned char u8;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" char lbl_1_data_35B8[];
extern "C" char lbl_1_data_35C8[];
extern "C" char lbl_1_data_3680[];
extern "C" void* lbl_1_bss_8904[];
extern "C" void fn_1_27410(void* self, int idx, int a, int b);

struct BitStream {
    u32 unk0;
    u8* bits;   // 0x04
    u32 unk8;
    u32 pos;    // 0x0C
    u32 size;   // 0x10
    u32 read() {
        u32 p = pos;
        if (p + 1 > size) {
            return 0;
        }
        pos = p + 1;
        return (bits[p >> 3] & (1 << (p & 7))) != 0;
    }
};

extern "C" char* fn_1_2A6F4(char* self, u32 a, u32 b) {
    FLD(u32, self, 0x0) = a;
    FLD(char*, self, 0x4) = lbl_1_data_35B8;
    FLD(char*, self, 0x4) = lbl_1_data_35C8;
    FLD(u8, self, 0x8) = 4;
    FLD(u32, self, 0xc) = 0;
    FLD(char*, self, 0x4) = lbl_1_data_3680;
    FLD(u32, self, 0x10) = b;
    return self;
}

extern "C" void fn_1_2A734(char* self, BitStream* stream) {
    void* mgr = lbl_1_bss_8904[0];
    fn_1_27410(mgr, FLD(int, self, 0x10), 1, stream->read());
}
