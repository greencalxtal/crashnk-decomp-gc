// REL unit .text 0x24F4D4..0x24F55C: constructor.
// Runs fn_1_241B54(self), stores the lbl_1_data_35234
// vtable at +0, zeroes +0xF4/+0xF8/+0xFC, runs
// fn_1_2419F0(self) (1-arg), stores arg1 at +0xF0,
// increments the lbl_1_data_35230 counter, zeroes
// +0x108/+0x100 (words) and +0x104 (byte), returns self.

typedef unsigned char u8;
typedef signed int s32;

extern char lbl_1_data_35234[];
extern s32 lbl_1_data_35230;

extern "C" {
void* fn_1_24F4D4(void* arg0, void* arg1);
void fn_1_241B54(void* self);
void fn_1_2419F0(void* self);
}

extern "C" void* fn_1_24F4D4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_241B54(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35234;
    *(void**)(arg0 + 0xF4) = 0;
    *(void**)(arg0 + 0xF8) = 0;
    *(void**)(arg0 + 0xFC) = 0;
    fn_1_2419F0(arg0_);
    *(void**)(arg0 + 0xF0) = arg1;
    lbl_1_data_35230 += 1;
    *(void**)(arg0 + 0x108) = 0;
    *(void**)(arg0 + 0x100) = 0;
    *(u8*)(arg0 + 0x104) = 0;
    return arg0_;
}
