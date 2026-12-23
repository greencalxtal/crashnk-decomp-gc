// REL unit .text 0x242534..0x242590: frees the +8 word,
// then the +0 word of arg1 through fn_1_236D24 (arg0 unused).

extern "C" {
void fn_1_242534(void* arg0, void* arg1);
void fn_1_236D24(void* p);
}

extern "C" void fn_1_242534(void* arg0, void* arg1_) {
    (void)arg0;
    char* arg1 = (char*)arg1_;
    if (arg1_ != 0) {
        if ((arg1 + 8) != 0 && *(void**)(arg1 + 8) != 0) {
            fn_1_236D24(*(void**)(arg1 + 8));
        }
        if (arg1_ != 0 && *(void**)(arg1 + 0) != 0) {
            fn_1_236D24(*(void**)(arg1 + 0));
        }
    }
}
