// REL unit .text 0x23AC64..0x23ACB0: when the word at +4 is
// nonzero, calls fn_1_23A838(arg0), then clears +0 and +4 and
// points +8 at arg0+4 itself.

typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void fn_1_23AC64(void* arg0);
void fn_1_23A838(void* self, void* node);
}

extern "C" void fn_1_23AC64(void* arg0_) {
    char* arg0 = (char*)arg0_;
    if (*(u32*)(arg0 + 4) != 0) {
        fn_1_23A838(arg0_, *(void**)(arg0 + 4));
        *(s32*)(arg0 + 0) = 0;
        *(s32*)(arg0 + 4) = 0;
        *(void**)(arg0 + 8) = arg0 + 4;
    }
}
