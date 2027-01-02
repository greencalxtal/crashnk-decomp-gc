// main_rel unit .text 0x7894C-0x78A68
//
// fn_1_7894C sets the object's tuning fields from the reader rows 2, 3, 5 and
// 6, calls the reader's slot 0x2C and derives +0x20 from +0x1C.
//
// Equivalent, not matching: fields by retail offset, the same calls in order.
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define P(p, o) (*(void**)((char*)(p) + (o)))
#define W(p, o) (*(s32*)((char*)(p) + (o)))
#define U(p, o) (*(u32*)((char*)(p) + (o)))
#define F(p, o) (*(f32*)((char*)(p) + (o)))
#define B(p, o) (*(u8*)((char*)(p) + (o)))

extern void* lbl_1_bss_E78;
extern f32 lbl_1_rodata_14948;
extern f32 lbl_1_rodata_1494C;

extern "C" void* fn_1_78CB8(void* self);
extern "C" void* fn_1_6EE4(void* g, void* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" u32 __cvt_fp2unsigned(double);

// Vtable view: 9 dummy slots, so slot 9 sits at vtable offset 0x2C.
struct VtView9 {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void slot(void* a);
};

// Slot 0x2C of the reader's object, the reader as the argument.
static void reader_vcall_2C(void* reader) {
    void* obj = P(reader, 0);
    ((VtView9*)obj)->slot(reader);
}

extern "C" void fn_1_7894C(void* self) {
    void* x = fn_1_78CB8(self);
    void* r30 = fn_1_6EE4(lbl_1_bss_E78, x);
    U(self, 0x14) = __cvt_fp2unsigned(lbl_1_rodata_14948 * fn_1_1798B0(r30, 2, 0));
    W(self, 0x18) = W(self, 0x14);
    U(self, 0x1C) = __cvt_fp2unsigned(lbl_1_rodata_14948 * fn_1_1798B0(r30, 3, 0));
    F(self, 0x24) = fn_1_1798B0(r30, 5, 0);
    F(self, 0x28) = fn_1_1798B0(r30, 6, 0);
    fn_1_179630(r30, -1);
    reader_vcall_2C(r30);
    F(self, 0x20) = lbl_1_rodata_1494C * (f32)U(self, 0x1C);
    B(self, 0x10) = 1;
}
