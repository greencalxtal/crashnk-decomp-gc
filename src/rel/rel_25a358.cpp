// REL unit .text 0x25A358..0x25A380: frees through
// fn_1_236F64(arg0, 0x28, 0xA).

extern "C" {
void fn_1_25A358(void* arg0);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" void fn_1_25A358(void* arg0) {
    fn_1_236F64(arg0, (void*)0x28, 0xA);
}
