// main_rel unit .text 0x78728-0x787E0
//
// fn_1_78728 copies the row index from +0x18 to +0x14, evaluates a state
// function at the global object's fields, scales the integer at +0x20 by its
// result to pick a row, and loads the four float tables at that row into
// +0x34..+0x40.
//
// Equivalent, not matching: the int-to-float and float-to-int steps are plain
// C casts (the retail uses the lfd/fsubs/fctiwz sequence, same values).
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define P(p, o) (*(void**)((char*)(p) + (o)))
#define W(p, o) (*(s32*)((char*)(p) + (o)))
#define F(p, o) (*(f32*)((char*)(p) + (o)))

extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_27C0;

extern "C" f32 fn_1_80264(void* a, void* b, void* c);

extern "C" void fn_1_78728(void* self) {
    W(self, 0x14) = W(self, 0x18);
    void* g = lbl_1_bss_27C0;
    f32 f1 = fn_1_80264(lbl_1_bss_1ED2C, P(g, 0x54), P(g, 0x58));
    s32 idx = (s32)(f1 * (f32)W(self, 0x20));
    s32 off = idx * 4;
    F(self, 0x34) = F(P(self, 0x24), off);
    F(self, 0x38) = F(P(self, 0x28), off);
    F(self, 0x3C) = F(P(self, 0x2C), off);
    F(self, 0x40) = F(P(self, 0x30), off);
}
