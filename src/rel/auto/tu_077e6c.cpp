// main_rel unit .text 0x77E6C-0x780A0
//
// fn_1_77E6C reads the tuning rows of the reader (rows 2..5 and 8), copies a
// 4-entry table of float blocks from the object's vtable slot 0x20, fills the
// 9-row blocks at +0x24..+0x30 and finishes through the state table at +0xC.
//
// Equivalent, not matching: fields by retail offset, the same call order.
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
extern f32 lbl_1_rodata_14938;

extern "C" void* fn_1_787E0(void* self);
extern "C" void* fn_1_6EE4(void* g, void* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" u32 __cvt_fp2unsigned(double);

// Virtual call of obj at slot off with two int args.
static void* vcall_ii(void* obj, u32 off, s32 a, s32 b) {
    void** vt = *(void***)obj;
    return ((void* (*)(void*, s32, s32))vt[off / 4])(obj, a, b);
}

// Slot 0x2C of the reader's object, the reader as the argument.
static void reader_vcall_2C(void* reader) {
    void* obj = P(reader, 0);
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[0x2C / 4])(obj, reader);
}

extern "C" void fn_1_77E6C(void* self) {
    void* name = fn_1_787E0(self);
    void* r31 = fn_1_6EE4(lbl_1_bss_E78, name);
    U(self, 0x18) = __cvt_fp2unsigned(lbl_1_rodata_14938 * fn_1_1798B0(r31, 2, 0));
    U(self, 0x1C) = __cvt_fp2unsigned(lbl_1_rodata_14938 * fn_1_1798B0(r31, 3, 0));
    F(self, 0x44) = fn_1_1798B0(r31, 4, 0);
    F(self, 0x48) = fn_1_1798B0(r31, 5, 0);
    W(self, 0x20) = fn_1_179780(r31, 8, 0);
    s32 n4 = (s32)((u32)W(self, 0x20) << 2);
    P(self, 0x24) = vcall_ii(P(self, 0), 0x20, n4, 4);
    P(self, 0x28) = vcall_ii(P(self, 0), 0x20, n4, 4);
    P(self, 0x2C) = vcall_ii(P(self, 0), 0x20, n4, 4);
    P(self, 0x30) = vcall_ii(P(self, 0), 0x20, n4, 4);

    s32 off = 0;
    s32 base = 0;
    for (u32 i = 0; i < (u32)W(self, 0x20); ++i, base += 2, off += 4) {
        s32 r26 = base + 0xB;
        s32 r27 = r26;
        F(P(self, 0x24), off) = fn_1_1798B0(r31, r26, 2);
        r26 += 1;
        F(P(self, 0x28), off) = fn_1_1798B0(r31, r26, 2);
        F(P(self, 0x2C), off) = fn_1_1798B0(r31, r27, 7);
        F(P(self, 0x30), off) = fn_1_1798B0(r31, r26, 7);
    }
    fn_1_179630(r31, -1);
    reader_vcall_2C(r31);
    B(self, 0x10) = 1;
    void** tbl = (void**)P(self, 0xC);
    ((void (*)(void*, s32))tbl[0x18 / 4])(self, 0);
}
