// main_rel unit .text 0x78E30-0x7900C
//
// fn_1_78E30 reads the reader's tuning rows into the object: rows 2..10 at
// fixed fields, then two runs of 64 rows (+0x30.. and +0x134..), one row at
// +0x234 scaled to an integer, a reader flush and the vtable slot 0x2C call.
// Ends with the four constant fields and the summed total at +0x248.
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
extern f32 lbl_1_rodata_14970;
extern f32 lbl_1_rodata_14974;

extern "C" void* fn_1_795B4(void* self);
extern "C" void* fn_1_6EE4(void* g, void* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" u32 __cvt_fp2unsigned(double);

// Slot 0x2C of the reader's object, the reader as the argument.
static void reader_vcall_2C(void* reader) {
    void* obj = P(reader, 0);
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[0x2C / 4])(obj, reader);
}

extern "C" void fn_1_78E30(void* self) {
    void* x = fn_1_795B4(self);
    void* r28 = fn_1_6EE4(lbl_1_bss_E78, x);
    U(self, 0x14) = __cvt_fp2unsigned(lbl_1_rodata_14970 * fn_1_1798B0(r28, 2, 0));
    W(self, 0x18) = W(self, 0x14);
    U(self, 0x1C) = __cvt_fp2unsigned(lbl_1_rodata_14970 * fn_1_1798B0(r28, 3, 0));
    F(self, 0x24) = fn_1_1798B0(r28, 5, 0);
    F(self, 0x2C) = fn_1_1798B0(r28, 6, 0);
    F(self, 0x23C) = fn_1_1798B0(r28, 8, 0);
    F(self, 0x240) = fn_1_1798B0(r28, 9, 0);
    F(self, 0x244) = fn_1_1798B0(r28, 0xA, 0);
    for (s32 i = 63; i >= 0; --i) F(self, 0x30 + 4 * i) = fn_1_1798B0(r28, i + 0x15, 5);
    W(self, 0x234) = (s32)(lbl_1_rodata_14970 * fn_1_1798B0(r28, 0x62, 0));
    for (s32 i = 63; i >= 0; --i) F(self, 0x134 + 4 * i) = fn_1_1798B0(r28, i + 0x65, 5);
    fn_1_179630(r28, -1);
    reader_vcall_2C(r28);
    F(self, 0x20) = lbl_1_rodata_14974;
    F(self, 0x28) = lbl_1_rodata_14974;
    F(self, 0x130) = lbl_1_rodata_14974;
    F(self, 0x238) = lbl_1_rodata_14974;
    F(self, 0x248) = F(self, 0x244) + (F(self, 0x23C) + F(self, 0x240));
    B(self, 0x10) = 1;
}
