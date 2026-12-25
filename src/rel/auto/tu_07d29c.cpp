// main_rel unit .text 0x7D29C-0x7D304
typedef signed int s32;
typedef unsigned char u8;

struct Obj {
    s32 unk0;
    void* vtable; // 0x04
    u8 pad8[0x34];
    void* res; // 0x3C
};

extern "C" char lbl_1_data_EA6C[];
extern "C" void fn_1_4ABF0(void* p);
extern "C" void fn_80006E00(void* p);

extern "C" Obj* fn_1_7D29C(Obj* self, short flag) {
    if (self) {
        self->vtable = lbl_1_data_EA6C;
        if (self->res) {
            fn_1_4ABF0(self->res);
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
