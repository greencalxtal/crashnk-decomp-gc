// REL unit .text 0x294610..0x294E5C (Havok physics): the per-frame contact
// update of a Havok collision phantom.
//
// The object (a hkCdBody/phantom-like class) holds
//   +0x00 vtable, +0x30 count, +0x34 array of body pointers,
//   +0x40 ring of 2 cells {int, float} (8 bytes each) indexed by +0x68,
//   +0x4C/+0x58/+0x94/+0xA0 rings of 2 entries of 16 bytes, also indexed by
//   +0x68 or by a ping-pong byte, +0x80 a sink object with its own vtable,
//   +0x88 a float step, +0xA4/+0xA5 flags, +0x5C/+0x60 the last cell stored.
// A cell is {int, float}: an integer cell coordinate and the fraction inside
// it; fn_1_294798 wraps the fraction into [0,1) by floor/ceil and carries the
// integer part, and +0x68 alternates between the two cells of the ring.
//
// fn_1_294610 forwards every body to fn_1_293394.
// fn_1_294668 stores the cell, measures its distance from the stored one and
// updates every body (fn_1_292918, then fn_1_292208 when the body's flag
// byte +0x18 has none of 0x10/0x20/0x40/0x80 set, then +0x14 = 1.0f and
// +0x1A0 = distance).
// fn_1_294798 is the main step: if +0xA5 is set it just stores the cell
// through fn_1_294668; otherwise it steps the cell along the path toward the
// target by +0x88 at a time, calling the sink's slot 0x0C for every
// intermediate point, and finally stores the cell and toggles +0x68.
//
// The vtable calls are self slots 0x4C, 0x58, 0x60, 0x64 and sink slot 0x0C.
// Every offset, call argument and constant was read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_294610.s). The
// int-to-float conversions are retail's signed 0x4330/xoris sequence; the
// rodata constants are the shared ones the retail code loads
// (0x1B194 = 0.0f, 0x1B198 = 1.0f, 0x1B1A8 = 1e-6f).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

struct Cell {
    s32 i;  // 0x0 integer coordinate
    f32 f;  // 0x4 fraction
};

extern "C" f32 lbl_1_rodata_1B194;  // 0.0f
extern "C" f32 lbl_1_rodata_1B198;  // 1.0f
extern "C" f32 lbl_1_rodata_1B1A8;  // 1e-6f

extern "C" void fn_1_288B24(void* self, Cell* cell);
extern "C" void fn_1_292208(void* body, f32 distance);
extern "C" void fn_1_292918(void* body);
extern "C" void fn_1_293394(void* body);
extern "C" void fn_1_294668(void* self, Cell* cell, s32 cellIndex);
extern "C" void fn_1_28A67C(void* a, void* b, void* c);
extern "C" double floor(double);
extern "C" double ceil(double);
static inline f32 fabsf(f32 x) { return __fabsf(x); }

typedef void (*FnVoid)(void);
typedef void (*Fn4C)(void* self, Cell* cell);
typedef void (*Fn58)(void* self, void* p, u32* flag);
typedef void (*Fn60)(void* self, void* p);
typedef void (*Fn64)(void* self, void* p);
typedef void (*SinkFn0C)(void* sink, Cell* cell, void* p94, void* pA0,
                         void* sub, void* p94b, u32 flag, f32 distance);

struct Vt {
    FnVoid pad[19];
    Fn4C fn4C;     // 0x4C
    FnVoid pad2[2];  // 0x50, 0x54
    Fn58 fn58;     // 0x58
    FnVoid pad3;   // 0x5C
    Fn60 fn60;     // 0x60
    Fn64 fn64;     // 0x64
};

struct SinkVt {
    FnVoid pad[3];
    SinkFn0C fn0C;  // 0x0C
};

extern "C" void fn_1_294610(void* self) {
    u32* p = (u32*)P(self, 0x34);
    u32* end = (u32*)((u8*)p + 4 * W(self, 0x30));
    while (p != end) {
        fn_1_293394((void*)*p);
        p++;
    }
}

extern "C" void fn_1_294668(void* self_, Cell* cell, s32 cellIndex) {
    u8* self = (u8*)self_;
    Cell* pair = (Cell*)((u8*)P(self, 0x40) + 8 * W(self, 0x68));
    s32 oldI = pair->i;
    f32 oldF = pair->f;
    W(self, 0x5C) = (u32)cell->i;
    F(self, 0x60) = cell->f;
    pair->i = (s32)W(self, 0x5C);
    pair->f = F(self, 0x60);
    f32 one = lbl_1_rodata_1B198;
    f32 distance = (f32)(cell->i - oldI) + (cell->f - oldF);
    u32* p = (u32*)P(self, 0x34);
    u32* end = (u32*)((u8*)p + 4 * W(self, 0x30));
    while (p != end) {
        void* body = (void*)*p;
        fn_1_292918(body);
        if ((B(body, 0x18) & 0xF0) == 0)
            fn_1_292208(body, distance);
        F(body, 0x14) = one;
        p++;
        F(body, 0x1A0) = distance;
    }
}

extern "C" void fn_1_294798(void* self_, Cell* arg1) {
    u8* self = (u8*)self_;
    Vt* vt = *(Vt**)self;
    fn_1_288B24(self, arg1);
    if (B(self, 0xA5) != 0) {
        Cell tmp;
        tmp.i = arg1->i;
        tmp.f = arg1->f;
        fn_1_294668(self, &tmp, arg1->i);
        return;
    }

    u32* b = (u32*)P(self, 0x34);
    u32* bEnd = (u32*)((u8*)b + 4 * W(self, 0x30));
    while (b != bEnd) {
        fn_1_292918((void*)*b);
        b++;
    }

    Cell* pair = (Cell*)((u8*)P(self, 0x40) + 8 * W(self, 0x68));
    f32 distance = (f32)(arg1->i - pair->i) + (arg1->f - pair->f);
    u32 flag = 0;

    if (P(self, 0x80) != 0 && (s32)W(self, 0x30) > 0) {
        f32 step = F(self, 0x88);
        if (step > lbl_1_rodata_1B194 && distance > step) {
            u8 toggle = 0;
            vt->fn60(self, (u8*)P(self, 0x4C) + 16 * W(self, 0x68));
            s32 n = (s32)(distance / step);
            Cell* p2 = (Cell*)((u8*)P(self, 0x40) + 8 * W(self, 0x68));
            Cell pos;
            pos.i = p2->i;
            pos.f = p2->f;
            f32 rest = distance - (f32)n * step;
            for (s32 k = 0; k < n; k++) {
                flag = 0;
                if (pos.i != p2->i || pos.f != p2->f) {
                    Cell t;
                    t.i = pos.i;
                    t.f = pos.f;
                    vt->fn4C(self, &t);
                }
                u8 next = (u8)(toggle ^ 1);
                vt->fn58(self, (u8*)P(self, 0xA0) + 16 * toggle, &flag);
                vt->fn60(self, (u8*)P(self, 0x94) + 16 * toggle);
                void* sub = self_ != 0 ? (u8*)self + 0x14 : 0;
                SinkVt* svt = *(SinkVt**)P(self, 0x80);
                svt->fn0C(P(self, 0x80), &pos,
                          (u8*)P(self, 0x94) + 16 * toggle,
                          (u8*)P(self, 0xA0) + 16 * toggle, sub,
                          (u8*)P(self, 0x94) + 16 * next, flag, F(self, 0x88));
                vt->fn64(self, (u8*)P(self, 0x94) + 16 * next);
                f32 frac = pos.f + F(self, 0x88);
                pos.f = frac;
                if (fabsf(frac) >= lbl_1_rodata_1B198) {
                    f32 whole =
                        lbl_1_rodata_1B198 >= frac ? (f32)ceil(frac) : (f32)floor(frac);
                    pos.f = frac - whole;
                    pos.i += (s32)whole;
                }
                toggle = next;
            }
            if (rest > lbl_1_rodata_1B1A8) {
                flag = 0;
                if (pos.i != p2->i || pos.f != p2->f) {
                    Cell t;
                    t.i = pos.i;
                    t.f = pos.f;
                    vt->fn4C(self, &t);
                }
                void* q4c =
                    (u8*)P(self, 0x4C) + ((W(self, 0x68) == 0) ? 0x10 : 0);
                vt->fn58(self, (u8*)P(self, 0xA0) + 16 * toggle, &flag);
                vt->fn60(self, (u8*)P(self, 0x94) + 16 * toggle);
                void* sub = self_ != 0 ? (u8*)self + 0x14 : 0;
                SinkVt* svt = *(SinkVt**)P(self, 0x80);
                svt->fn0C(P(self, 0x80), &pos,
                          (u8*)P(self, 0x94) + 16 * toggle,
                          (u8*)P(self, 0xA0) + 16 * toggle, sub, q4c, flag,
                          rest);
                vt->fn64(self, q4c);
            } else {
                void* q =
                    (u8*)P(self, 0x4C) + ((W(self, 0x68) == 0) ? 0x10 : 0);
                fn_1_28A67C((u8*)q + 4,
                            (u8*)P(self, 0x94) + 16 * toggle + 4,
                            P(self, 0x4C));
                W(q, 0) = W(q, 0xC);
            }
            W(self, 0x5C) = (u32)arg1->i;
            F(self, 0x60) = arg1->f;
            Cell* q2 =
                (Cell*)((u8*)P(self, 0x40) + ((W(self, 0x68) == 0) ? 8 : 0));
            q2->i = (s32)W(self, 0x5C);
            q2->f = F(self, 0x60);
            W(self, 0x68) = (W(self, 0x68) == 0) ? 1 : 0;
        } else {
            vt->fn60(self, (u8*)P(self, 0x4C) + 16 * W(self, 0x68));
            flag = 0;
            vt->fn58(self, (u8*)P(self, 0x58) + 16 * W(self, 0x68), &flag);
            void* q4c = (u8*)P(self, 0x4C) + ((W(self, 0x68) == 0) ? 0x10 : 0);
            void* sub = self_ != 0 ? (u8*)self + 0x14 : 0;
            Cell t;
            W(&t, 0) = W(pair, 0);
            W(&t, 4) = W(pair, 4);
            f32 d2 = (f32)(arg1->i - pair->i) + (arg1->f - pair->f);
            SinkVt* svt = *(SinkVt**)P(self, 0x80);
            svt->fn0C(P(self, 0x80), &t,
                      (u8*)P(self, 0x4C) + 16 * W(self, 0x68),
                      (u8*)P(self, 0x58) + 16 * W(self, 0x68), sub, q4c,
                      flag, d2);
        }
    } else {
        W(self, 0x5C) = (u32)arg1->i;
        F(self, 0x60) = arg1->f;
        Cell* q = (Cell*)((u8*)P(self, 0x40) + 8 * W(self, 0x68));
        q->i = (s32)W(self, 0x5C);
        q->f = F(self, 0x60);
    }

    u32* p = (u32*)P(self, 0x34);
    while (p != bEnd) {
        void* body = (void*)*p;
        p++;
        F(body, 0x14) = lbl_1_rodata_1B198;
        F(body, 0x1A0) = distance;
    }
}
