// main_rel unit .text 0x389E8-0x38ABC
// Front end: forwards to the menu object in lbl_1_bss_48F78.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct Node {
    u8 pad0[0xC];
    void* value;    // 0x0C
};

struct Menu {
    u8 pad0[4];
    Node* f4;       // 0x04
    u8 pad8[4];
    Node* fC;       // 0x0C
};

extern "C" {
extern void* lbl_1_bss_48F78;
extern Menu* lbl_1_bss_84C0;
void fn_1_169930(void* obj, void* a, void* b);
void fn_1_16996C(void* obj, void* p, void* a, void* b);
void fn_1_1699A8(void* obj, s32 mode);
}

extern "C" void fn_1_389E8(void) {
    Menu* m = lbl_1_bss_84C0;
    fn_1_169930(lbl_1_bss_48F78, m->fC->value, m->f4->value);
}

// r4 is passed through to fn_1_16996C.
extern "C" void fn_1_38A2C(void* unused, void* p) {
    Menu* m = lbl_1_bss_84C0;
    fn_1_16996C(lbl_1_bss_48F78, p, m->fC->value, m->f4->value);
}

extern "C" void fn_1_38A70(u8* self) {
    fn_1_1699A8(lbl_1_bss_48F78, 3);
    *(s32*)(self + 0x154) = 0;
    *(s32*)(self + 0xF0) = 0;
    self[0x158] = 0;
}
