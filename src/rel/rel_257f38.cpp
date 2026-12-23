// REL unit .text 0x257F38..0x257F60: frees through
// fn_1_236F64(arg0, *(arg0+4), 0).

extern "C" {
void fn_1_257F38(void* arg0);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" void fn_1_257F38(void* arg0) {
    fn_1_236F64(arg0, *(void**)((char*)arg0 + 4), 0);
}
