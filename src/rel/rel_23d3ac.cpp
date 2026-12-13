// REL unit .text 0x23D3AC..0x23D3E0: stores arg2 as a byte at
// arg1+0x90, then forwards (arg0, arg1, zero-extended arg2) to
// fn_80019768 per the retail registers.

typedef unsigned char u8;

extern "C" {
void fn_1_23D3AC(void* arg0, void* arg1, u8 arg2);
void fn_80019768(void* arg0, void* arg1, int arg2);
}

extern "C" void fn_1_23D3AC(void* arg0, void* arg1_, u8 arg2) {
    *(u8*)((char*)arg1_ + 0x90) = arg2;
    fn_80019768(arg0, arg1_, arg2);
}
