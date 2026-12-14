// REL unit .text 0x27AF40..0x27AFB8: ctor helper:
// fn_1_2349E8(arg0), stamp lbl_1_data_36344 at +0,
// allocate 0x290 via fn_1_236D64(0x290,0x13), store
// size at made+4 (unconditionally, as retail), call
// fn_1_26893C(made, farg0) when made is non-null,
// store made at arg0+0x14, return arg0.

typedef float f32;

extern char lbl_1_data_36344[];

extern "C" {
void* fn_1_27AF40(void* arg0, f32 farg0);
void fn_1_2349E8(void* self);
void* fn_1_236D64(int size, int align);
void* fn_1_26893C(void* self, f32 farg0);
}

extern "C" void* fn_1_27AF40(void* arg0_, f32 farg0) {
    char* arg0 = (char*)arg0_;
    fn_1_2349E8(arg0_);
    *(void**)arg0 = lbl_1_data_36344;
    char* made = (char*)fn_1_236D64(0x290, 0x13);
    *(int*)(made + 4) = 0x290;
    if (made != 0) {
        fn_1_26893C(made, farg0);
    }
    *(void**)(arg0 + 0x14) = made;
    return arg0_;
}
