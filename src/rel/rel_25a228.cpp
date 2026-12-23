// REL unit .text 0x25A228..0x25A330: constructor. Calls
// fn_1_25A4E4(self), stamps lbl_1_data_35884, allocates
// a 0x1C sub-object (fn_1_25AFB4 init at +8 with two
// stack locals, 0x28 object via fn_1_2A06E8 with the
// lbl_1_rodata_19E18 float pair at +0, 0x60 object via
// fn_1_25B154 at +4 primed by fn_1_25B340 with
// lbl_1_rodata_19E1C, byte +0x18 zeroed), stores it at
// self+0x1C and zeroes +0x20/+0x24/+0x28. Returns self.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_35884[];
extern float lbl_1_rodata_19E18;
extern float lbl_1_rodata_19E1C;

extern "C" {
void* fn_1_25A228(void* self);
void fn_1_25A4E4(void* self);
void* fn_1_236D64(int size, int align);
void fn_1_25AFB4(void* self, void* a, void* b);
void fn_1_2A06E8(void* self, int zero, void* floats);
void fn_1_25B154(void* self);
void fn_1_25B340(void* self, f32 val);
}

extern "C" void* fn_1_25A228(void* self_) {
    char* self = (char*)self_;
    fn_1_25A4E4(self_);
    *(void**)(self + 0) = lbl_1_data_35884;
    char* made = (char*)fn_1_236D64(0x1C, 0x11);
    if (made != 0) {
        void* sp8;
        void* spC;
        fn_1_25AFB4(made + 8, &sp8, &spC);
        f32 pair[2];
        pair[0] = lbl_1_rodata_19E18;
        pair[1] = lbl_1_rodata_19E18;
        char* made2 = (char*)fn_1_236D64(0x28, 0xA);
        void* var2 = made2;
        if (var2 != 0) {
            fn_1_2A06E8(made2, 0, pair);
        }
        *(void**)(made + 0) = var2;
        char* made3 = (char*)fn_1_236D64(0x60, 0x11);
        *(s32*)(made3 + 4) = 0x60;
        void* var3 = made3;
        if (var3 != 0) {
            fn_1_25B154(var3);
        }
        *(void**)(made + 4) = var3;
        fn_1_25B340(*(void**)(made + 4), lbl_1_rodata_19E1C);
        *(u8*)(made + 0x18) = 0;
    }
    *(void**)(self + 0x1C) = made;
    *(void**)(self + 0x20) = 0;
    *(void**)(self + 0x24) = 0;
    *(void**)(self + 0x28) = 0;
    return self_;
}
