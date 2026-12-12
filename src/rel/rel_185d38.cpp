// REL unit .text 0x185D38..0x186050.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame VV effect emitter. It walks self's +0x2C object vector: an entry
// whose +0xCC sub-object (or, without it, the entry itself when +0x60 is set)
// has a 64-bit key equal to lbl_1_bss_49D50 is emitted: fn_800A6EFC reads its
// +0x64 vector into a running position lbl_1_bss_49DB8, the position is
// pushed by the +0x50..+0x58 offset of the sub-object, fn_800FD42C/
// fn_800FD4C4 bracket the fn_1_184BC8 call on the entry (the +0x118 payload
// when the entry has +0x158), and the position is popped again. A +0x3C byte
// set during the walk then flushes the pending list at self's +0x38->+0x20:
// entries are taken from the end, their two signed 16-bit fields index
// arg->+0x34's +0x44 table to get an object, the object's last item is passed
// to its +0x1C callback (when set) with +0x30, fn_800F7BCC releases it and its
// +0x8 count drops. Returns 0.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef unsigned long long u64;
typedef float f32;

struct Vec {
    u8 pad00[0x8];
    s32 count;  // 0x8
    u8 pad0C[0x4];
    void** items;  // 0x10
};

struct Holder {
    u8 pad00[0x20];
    Vec* f20;  // 0x20
};

struct Self {
    u8 pad00[0x2C];
    Vec* f2C;  // 0x2C
    u8 pad30[0x8];
    void* f38;  // 0x38
    u8 f3C;     // 0x3C
    u8 pad3D[0x23];
    u8 f60;  // 0x60
};

struct Obj {
    u8 pad00[0x60];
    u8 f60;  // 0x60
    u8 pad61[0x3];
    u8 f64[0x68];  // 0x64
    void* fCC;     // 0xCC
    u8 padD0[0x10];
    u64 fE0;  // 0xE0
    u8 padE8[0x30];
    u8 f118[0x40];  // 0x118
    u8 f158;        // 0x158
};

struct P {
    u8 pad00[0x8];
    u8 f08[0x28];  // 0x8
    u32 f30;       // 0x30
    u8 pad34[0x14];
    u64 f48;  // 0x48
    f32 f50;  // 0x50
    f32 f54;  // 0x54
    f32 f58;  // 0x58
};

struct C10 {
    u8 pad00[0x10];
    void** f10;  // 0x10
};

struct B34 {
    u8 pad00[0x10];
    C10* f10;      // 0x10
    u8 pad14[0x1C];
    u32 f30;       // 0x30
    u8 pad34[0x10];
    s32* f44;      // 0x44
};

struct Arg {
    u8 pad00[0x34];
    B34* f34;  // 0x34
};

struct Elem {
    u8 pad00[0x8];
    s32 f8;  // 0x8
    u8 pad0C[0x4];
    void** f10;  // 0x10
    u8 pad14[0x8];
    void (*f1C)(void*, u32);  // 0x1C
};

extern "C" {
void fn_800A6EFC(void* a, f32* out);
void fn_800FD42C(void* arg, void* p);
void fn_800FD4C4(void* arg);
void fn_1_184BC8(Self* self, void* arg, void* item);
void fn_800F7BCC(B34* b, Elem* e, s32 idx);
extern f32 lbl_1_bss_49DB8[3];
extern u64 lbl_1_bss_49D50;

s32 fn_1_185D38(Self* self, Arg* arg) {
    Vec* vec = self->f2C;
    s32 count = vec->count;
    self->f3C = 0;
    if (self->f60 == 0) {
        return 0;
    }
    for (s32 i = 0; i < count; i++) {
        Obj* o = (Obj*)vec->items[i];
        P* p = (P*)o->fCC;
        if (p != 0) {
            if (p->f48 != lbl_1_bss_49D50) {
                continue;
            }
        } else {
            if (o->f60 != 0) {
                goto work;
            }
            if (o->fE0 != lbl_1_bss_49D50) {
                continue;
            }
        }
    work: {
        f32 v[3];
        fn_800A6EFC(o->f64, v);
        lbl_1_bss_49DB8[0] += v[0];
        lbl_1_bss_49DB8[1] += v[1];
        lbl_1_bss_49DB8[2] += v[2];
        if (p != 0) {
            f32 a = p->f50;
            f32 b = p->f54;
            f32 c = p->f58;
            lbl_1_bss_49DB8[0] += a;
            lbl_1_bss_49DB8[1] += b;
            lbl_1_bss_49DB8[2] += c;
            fn_800FD42C(arg, p->f08);
            fn_1_184BC8(self, arg, vec->items[i]);
            fn_800FD4C4(arg);
            lbl_1_bss_49DB8[0] -= a;
            lbl_1_bss_49DB8[1] -= b;
            lbl_1_bss_49DB8[2] -= c;
        } else {
            if (o->f158 != 0) {
                fn_800FD42C(arg, o->f118);
            }
            fn_1_184BC8(self, arg, vec->items[i]);
            if (o->f158 != 0) {
                fn_800FD4C4(arg);
            }
        }
        lbl_1_bss_49DB8[0] -= v[0];
        lbl_1_bss_49DB8[1] -= v[1];
        lbl_1_bss_49DB8[2] -= v[2];
    }
    }
    if (self->f3C != 0) {
        self->f3C = 0;
        Vec* v = ((Holder*)self->f38)->f20;
        s32 n = v->count;
        void** items = v->items;
        B34* b = arg->f34;
        if (items + n != 0) {
            void** it = items + n;
            while (it > items) {
                it--;
                Elem* e = (Elem*)*it;
                s16 a = *(s16*)((u8*)e + 0x8);
                s16 c = *(s16*)((u8*)e + 0xA);
                s32 idx = c + b->f44[a];
                Elem* o = (Elem*)b->f10->f10[idx];
                s32 cnt = o->f8;
                void (*cb)(void*, u32) = o->f1C;
                void* last = o->f10[cnt - 1];
                if (cb != 0) {
                    cb(last, b->f30);
                }
                fn_800F7BCC(b, o, idx);
                o->f8 = cnt - 1;
            }
        }
    }
    return 0;
}
}
