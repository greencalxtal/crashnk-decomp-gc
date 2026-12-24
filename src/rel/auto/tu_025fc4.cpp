// main_rel unit .text 0x25FC4-0x26078: destructor of an input object, the
// same shape as fn_1_51C94 (rel_51b40.cpp) with the vtable pointer at +4.

typedef signed short s16;
typedef unsigned char u8;

struct InputState {
    int x00;      // 0x00
    void* vtbl;   // 0x04
    u8 pad08[8];
    u8 registered;  // 0x10
};

struct Session {
    int x00;
    u8 alive;  // 0x04
};

extern "C" {
extern char lbl_1_data_3300[];
extern char lbl_1_data_1D54[];
extern char lbl_1_data_1D70[];
extern Session* lbl_1_bss_950;
extern void* lbl_1_bss_48F78;

void fn_1_169A24(void* net, InputState* state);
void fn_80006E00(void* p);

InputState* fn_1_25FC4(InputState* self, s16 flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_3300;
        if (self->registered && lbl_1_bss_950->alive) {
            fn_1_169A24(lbl_1_bss_48F78, self);
        }
        if (self != 0) {
            self->vtbl = lbl_1_data_1D54;
            if (self != 0) {
                self->vtbl = lbl_1_data_1D70;
            }
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
}
