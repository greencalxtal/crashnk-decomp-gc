// REL unit .text 0x24CA60..0x24CB2C: list constructor.
// Stores vtable lbl_1_data_3CF0 then lbl_1_data_35150 at
// +0 (second wins), zeroes +8/+0xC/+0x10, then appends
// the results of the no-arg getters fn_1_247D64(),
// fn_1_24C18C() and fn_1_251008() via
// fn_1_23A1C8(arg0+8, *(arg0+0x10)+*(arg0+0xC)*4, 1, &item)
// with the count/buffer reloaded before each append.
// Returns arg0.

typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_data_35150[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_24CA60(void* arg0);
void* fn_1_247D64();
void* fn_1_24C18C();
void* fn_1_251008();
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
}

extern "C" void* fn_1_24CA60(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_35150;
    *(void**)(arg0 + 8) = 0;
    *(void**)(arg0 + 0xC) = 0;
    *(void**)(arg0 + 0x10) = 0;
    void* item1 = fn_1_247D64();
    fn_1_23A1C8(arg0 + 8,
                *(char**)(arg0 + 0x10) + (u32)*(s32*)(arg0 + 0xC) * 4,
                1, &item1);
    void* item2 = fn_1_24C18C();
    fn_1_23A1C8(arg0 + 8,
                *(char**)(arg0 + 0x10) + (u32)*(s32*)(arg0 + 0xC) * 4,
                1, &item2);
    void* item3 = fn_1_251008();
    fn_1_23A1C8(arg0 + 8,
                *(char**)(arg0 + 0x10) + (u32)*(s32*)(arg0 + 0xC) * 4,
                1, &item3);
    return arg0_;
}
