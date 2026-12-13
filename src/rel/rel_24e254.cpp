// REL unit .text 0x24E254..0x24E2D0: list constructor.
// Stores vtable lbl_1_data_3CF0 then lbl_1_data_35220 at
// +0 (second wins), zeroes +8/+0xC/+0x10, appends the
// result of the no-arg getter fn_1_2426FC() via
// fn_1_23A1C8(arg0+8, *(arg0+0x10)+*(arg0+0xC)*4, 1, &item).
// Returns arg0.

typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_data_35220[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_24E254(void* arg0);
void* fn_1_2426FC();
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
}

extern "C" void* fn_1_24E254(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_35220;
    *(void**)(arg0 + 8) = 0;
    *(void**)(arg0 + 0xC) = 0;
    *(void**)(arg0 + 0x10) = 0;
    void* item = fn_1_2426FC();
    fn_1_23A1C8(arg0 + 8,
                *(char**)(arg0 + 0x10) + (u32)*(s32*)(arg0 + 0xC) * 4,
                1, &item);
    return arg0_;
}
