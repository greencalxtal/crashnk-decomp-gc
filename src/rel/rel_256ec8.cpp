// REL unit .text 0x256EC8..0x257008: destructor.
// Frees each element of the arrays at +0x20/+0x14
// (counts +0x1C/+0x10) through fn_1_236F64 with
// (0x14,0x18)/(0x30,0x18), frees the two array buffers
// through fn_1_236D24 under the retail addic address
// tests on arg0+0x18/arg0+0xC, calls fn_1_1DAA48(arg0,0),
// and for s16 arg1 > 0 frees arg0 through
// fn_1_236F64(arg0,0x28,0x18). Returns arg0.

typedef signed short s16;
typedef signed int s32;

extern "C" {
void* fn_1_256EC8(void* arg0, s16 arg1);
void fn_1_236F64(void* p, void* a, int flag);
void fn_1_236D24(void* p);
void fn_1_1DAA48(void* self, int zero);
}

extern "C" void* fn_1_256EC8(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        void** p1 = *(void***)(arg0 + 0x20);
        while (p1 != *(void***)(arg0 + 0x20) + *(s32*)(arg0 + 0x1C)) {
            fn_1_236F64(*p1, (void*)0x14, 0x18);
            p1++;
        }
        void** p2 = *(void***)(arg0 + 0x14);
        while (p2 != *(void***)(arg0 + 0x14) + *(s32*)(arg0 + 0x10)) {
            fn_1_236F64(*p2, (void*)0x30, 0x18);
            p2++;
        }
        if (arg0 + 0x18 != 0) {
            if (arg0 + 0x18 != 0) {
                if (arg0 + 0x18 != 0) {
                    if (arg0 + 0x18 != 0) {
                        if (*(void**)(arg0 + 0x20) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x20));
                        }
                    }
                }
            }
        }
        if (arg0 + 0xC != 0) {
            if (arg0 + 0xC != 0) {
                if (arg0 + 0xC != 0) {
                    if (arg0 + 0xC != 0) {
                        if (*(void**)(arg0 + 0x14) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x14));
                        }
                    }
                }
            }
        }
        if (arg0 != 0) {
            if (arg0 != 0) {
                if (arg0 != 0) {
                    fn_1_1DAA48(arg0_, 0);
                }
            }
        }
    }
    if (arg1 > 0) {
        fn_1_236F64(arg0_, (void*)0x28, 0x18);
    }
    return arg0_;
}
