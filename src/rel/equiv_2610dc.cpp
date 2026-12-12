// REL unit .text 0x2610DC..0x261484 (Havok physics): a Havok grid/cell
// helper, its destructor and the per-frame query that walks it.
//
// The object: +0x00 vtable, +0x1C/+0x20 float limits, +0x24/+0x28 and
// +0x2C/+0x30 the two stored cells {int, float}, +0x34 a ready byte.
// fn_1_2610DC(self, a, b) constructs it: stores vtable lbl_1_data_35F0C, calls
// fn_1_239B08(self, a, b), keeps 1/a and 1/b at +0x1C/+0x20, and for each axis
// the ceil and the 1.0f - ceil remainder split into the integer and fraction
// parts of a cell (+0x24/+0x28, +0x2C/+0x30), then sets +0x34.
// The 1.0f and the double passed to ceil are the shared statics
// lbl_1_rodata_1A3C0, lbl_1_rodata_1A3C8 and lbl_1_rodata_1A3D0.
// fn_1_2611C8(self, s16 arg) runs the base-destructor chain (vtable stores
// 35F0C, 341F0, 33EE0, 33EC4, 33E84, fn_1_2A6B1C(self,1), the +8 member
// release fn_1_2321F8(self+8,0), then 3CF0) and frees through
// fn_1_236F64(self, self->4, 0x11) when arg > 0.
// fn_1_2612A8(self, table, cell) compares the cell against both stored cells;
// when either is past, it walks the table (fn_1_2AA8D8 count, fn_1_2AA8E0
// entries), and for every entry of kind 1 whose bodies have flag bits 0x40 or
// 0x20 set tests fn_1_2929A4(body, &cell, pastX, pastZ, 0) and calls the
// body's vtable slot 0x1C with (0, 1) on a hit; then it stores the cell into
// each stored cell that was passed.
// Read from build/GCNE7D/main_rel/asm/auto/tu_2610dc.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))

struct Cell {
    s32 i;  // 0x0
    f32 f;  // 0x4
};

extern "C" u8 lbl_1_data_35F0C[];
extern "C" u8 lbl_1_data_341F0[];
extern "C" u8 lbl_1_data_33EE0[];
extern "C" u8 lbl_1_data_33EC4[];
extern "C" u8 lbl_1_data_33E84[];
extern "C" u8 lbl_1_data_3CF0[];
extern "C" f32 lbl_1_rodata_1A3C0;
extern "C" f64 lbl_1_rodata_1A3C8;
extern "C" f32 lbl_1_rodata_1A3D0;

extern "C" void fn_1_239B08(void* self, f32 a, f32 b);
extern "C" double ceil(double);
extern "C" void fn_1_2A6B1C(void* self, s32 a);
extern "C" void fn_1_2321F8(void* self, s32 a);
extern "C" void fn_1_236F64(void* self, u32 a, s32 b);
extern "C" s32 fn_1_2AA8D8(void* table);
extern "C" void* fn_1_2AA8E0(void* table, s32 i);
extern "C" u8 fn_1_2929A4(void* body, Cell* cell, u8 a, u8 b, s32 c);

extern "C" void fn_1_2610DC(void* self_, f32 a, f32 b) {
    u8* self = (u8*)self_;
    fn_1_239B08(self, a, b);
    W(self, 0) = (u32)lbl_1_data_35F0C;
    F(self, 0x1C) = lbl_1_rodata_1A3C0 / a;
    F(self, 0x20) = lbl_1_rodata_1A3C0 / b;
    f64 ca = ceil(lbl_1_rodata_1A3C8);
    W(self, 0x24) = (s32)ca;
    F(self, 0x28) = lbl_1_rodata_1A3D0 - (f32)ca;
    f64 cb = ceil(lbl_1_rodata_1A3D0);
    W(self, 0x2C) = (s32)cb;
    F(self, 0x30) = lbl_1_rodata_1A3D0 - (f32)cb;
    B(self, 0x34) = 1;
}

extern "C" void* fn_1_2611C8(void* self_, s16 arg) {
    u8* self = (u8*)self_;
    if (self == 0)
        return self;
    W(self, 0) = (u32)lbl_1_data_35F0C;
    if (self == 0)
        goto tail;
    W(self, 0) = (u32)lbl_1_data_341F0;
    if (self == 0)
        goto tail;
    W(self, 0) = (u32)lbl_1_data_33EE0;
    if (self == 0)
        goto tail;
    W(self, 0) = (u32)lbl_1_data_33EC4;
    if (self == 0)
        goto tail;
    W(self, 0) = (u32)lbl_1_data_33E84;
    fn_1_2A6B1C(self, 1);
    if (self + 8 != 0)
        fn_1_2321F8(self + 8, 0);
    if (self != 0)
        W(self, 0) = (u32)lbl_1_data_3CF0;
tail:
    if (arg > 0)
        fn_1_236F64(self, W(self, 4), 0x11);
    return self;
}

extern "C" void fn_1_2612A8(void* self_, void* table, Cell* cell) {
    u8* self = (u8*)self_;
    if (B(self, 0x34) == 0)
        return;
    f32 d1 = (f32)(cell->i - W(self, 0x24)) + (cell->f - F(self, 0x28));
    u8 pastX = d1 > F(self, 0x1C);
    f32 d2 = (f32)(cell->i - W(self, 0x2C)) + (cell->f - F(self, 0x30));
    u8 pastZ = d2 > F(self, 0x20);
    if (pastX || pastZ) {
        s32 count = fn_1_2AA8D8(table);
        for (s32 i = 0; i < count; i++) {
            u8* e = (u8*)fn_1_2AA8E0(table, i);
            if (W(e, 0x1C) != 1)
                continue;
            s32 n = W(e, 0x24);
            u32* arr = (u32*)W(e, 0x28);
            for (s32 j = 0; j < n; j++) {
                u8* body = (u8*)arr[j];
                u8 hit = 0;
                if ((B(body, 0x18) & 0x60) != 0) {
                    Cell tmp;
                    W(&tmp, 0) = W(cell, 0);
                    W(&tmp, 4) = W(cell, 4);
                    if (fn_1_2929A4(body, &tmp, pastX, pastZ, 0))
                        hit = 1;
                }
                if (hit != 0) {
                    void** vt = *(void***)body;
                    ((void (*)(void*, s32, s32))vt[7])(body, 0, 1);
                }
            }
        }
    }
    if (pastX) {
        W(self, 0x24) = (u32)cell->i;
        F(self, 0x28) = cell->f;
    }
    if (pastZ) {
        W(self, 0x2C) = (u32)cell->i;
        F(self, 0x30) = cell->f;
    }
}
