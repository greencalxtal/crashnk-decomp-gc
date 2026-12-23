// REL unit .text 0x25A3EC..0x25A414: frees through
// fn_1_236F64(arg0, 0x1C, 0x11).

extern "C" {
void fn_1_25A3EC(void* arg0);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" void fn_1_25A3EC(void* arg0) {
    fn_1_236F64(arg0, (void*)0x1C, 0x11);
}
