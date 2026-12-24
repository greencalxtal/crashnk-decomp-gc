// main_rel unit .text 0x77CAC-0x77E04
//
// fn_1_77CAC forwards to fn_1_77C70 with the base minus 4. fn_1_77CB4
// initialises the object (word at +0, sub-object at +4, state table at +0xC).
// fn_1_77D18 releases the four sub-objects through their vtable slot 0x2C and
// frees the object when flag > 0.
//
// Equivalent, not matching: fields are accessed by the retail offsets, vtable
// calls are made the way the asm makes them.
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

#define P(p, o) (*(void**)((char*)(p) + (o)))
#define W(p, o) (*(s32*)((char*)(p) + (o)))
#define B(p, o) (*(u8*)((char*)(p) + (o)))

extern char lbl_1_data_E800[];
extern "C" void fn_1_77C70(void* s);
extern "C" void fn_1_AE7C0(void* p);
extern "C" void fn_1_AE80C(void* p, s32 flag);
extern "C" void fn_80006E00(void* p);

// Virtual call of obj through vtable slot at byte offset off, this only.
static void vcall0(void* obj, u32 off) {
    void** vt = *(void***)obj;
    ((void (*)(void*))vt[off / 4])(obj);
}

extern "C" void fn_1_77CAC(void* p) {
    fn_1_77C70((char*)p - 4);
}

extern "C" void* fn_1_77CB4(void* self, s32 arg) {
    W(self, 0) = arg;
    fn_1_AE7C0((char*)self + 4);
    P(self, 0xC) = lbl_1_data_E800;
    P(self, 4) = lbl_1_data_E800 + 8;
    B(self, 0x10) = 0;
    W(self, 0x24) = 0;
    W(self, 0x28) = 0;
    W(self, 0x2C) = 0;
    W(self, 0x30) = 0;
    return self;
}

extern "C" void* fn_1_77D18(void* self, s16 flag) {
    if (self != 0) {
        P(self, 0xC) = lbl_1_data_E800;
        P(self, 4) = lbl_1_data_E800 + 8;
        if (P(self, 0x24) != 0) vcall0(P(self, 0), 0x2C);
        if (P(self, 0x28) != 0) vcall0(P(self, 0), 0x2C);
        if (P(self, 0x2C) != 0) vcall0(P(self, 0), 0x2C);
        if (P(self, 0x30) != 0) vcall0(P(self, 0), 0x2C);
        fn_1_AE80C((char*)self + 4, 0);
        if (flag > 0) fn_80006E00(self);
    }
    return self;
}
