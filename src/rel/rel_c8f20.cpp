// REL unit .text 0xC8F20..0xC9234 (weapons: item flag write and event).
//
// fn_1_C8F20 runs the fn_1_C2BC0 base write and writes one bit from +0x70 to
// the stream. fn_1_C8FC0, when the flag is clear and the +0x74 timestamp is
// more than 0x2EE0 behind the global time, snapshots the +0x98..+0xD4 block of
// lbl_1_bss_28B0, folds the +0xF0 ids of lbl_1_bss_B834 into a bit mask when
// the +0xAC word is set, and submits it through fn_1_27180, then runs the
// fn_1_C2BB8 base update. fn_1_C9128 allocates a 0xC-byte event object
// through the lbl_1_bss_730 allocator when fn_1_272CC reports the id unused,
// fills its vtable/kind chain and submits it through fn_1_1698D0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c8f20.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef unsigned short u16;
typedef signed long s32;
typedef signed char s8;
typedef float f32;

struct Obj {
    u8 pad0[0xC];
    u8 unkC;       // 0x0C
    u8 padD[0x70 - 0xD];
    u8 b70;        // 0x70
    u8 pad71[0x74 - 0x71];
    s32 unk74;     // 0x74
};

struct StreamW {
    u8 pad0[4];
    u8* data;      // 0x04
    u32 cap;       // 0x08
    u8 padC[4];
    u32 bit;       // 0x10
};

struct Sub2 {
    u8 pad0[4];
    void* p4;      // 0x04
};

struct Sub2b {
    u8 pad0[0xC];
    s32 unkC;      // 0x0C
};

struct World28B0 {
    u8 pad0[0x98];
    s32 unk98;     // 0x98
    s32 unk9C;     // 0x9C
    s32 unkA0;     // 0xA0
    s32 unkA4;     // 0xA4
    s32 unkA8;     // 0xA8
    u32 unkAC;     // 0xAC
    s32 unkB0;     // 0xB0
    s32 unkB4;     // 0xB4
    s32 unkB8;     // 0xB8
    s32 unkBC;     // 0xBC
    s32 unkC0;     // 0xC0
    s32 unkC4;     // 0xC4
    u8 unkC8;      // 0xC8
    u8 padC9[3];
    s32 unkCC;     // 0xCC
    u8 unkD0;      // 0xD0
    u8 padD1[3];
    s32 unkD4;     // 0xD4
};

struct B834 {
    u8 pad0[0xF0];
    u32 f0;        // 0xF0
};

struct Entry {
    u8 pad0[4];
    s32 unk4;      // 0x04
};

struct Alloc2 {
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size);    // 0x1C
};

struct Bss730 {
    u8 pad0[0x54];
    void* p54;     // 0x54
};

struct Event {
    void* p0;      // 0x00
    void* vt4;     // 0x04
    u16 h8;        // 0x08
};

struct Blk {
    s32 a0;        // 0x00
    s32 a4;        // 0x04
    s32 a8;        // 0x08
    s32 aC;        // 0x0C
    s32 b0;        // 0x10
    u32 b4;        // 0x14
    s32 b8;        // 0x18
    s32 bC;        // 0x1C
    s32 c0;        // 0x20
    s32 c4;        // 0x24
    s32 c8;        // 0x28
    s32 cC;        // 0x2C
    u8 d0;         // 0x30
    u8 pad31[3];
    s32 d4;        // 0x34
    u8 d8;         // 0x38
    u8 d9;         // 0x39
    u8 pad3A[2];
    s32 dc;        // 0x3C
    s8 e0;         // 0x40
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_B834;
extern s32 lbl_1_bss_8904;
extern s32 lbl_1_bss_48F78;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_84C0;
extern s32 lbl_1_bss_967C;
extern char lbl_1_data_1D54[];
extern char lbl_1_data_1D70[];
extern char lbl_1_data_372C[];

void fn_1_C2BB8(void* self);
void fn_1_C2BC0(void* self, void* stream);
void fn_1_1698D0(void* mgr, void* obj, void* extra);
void fn_1_27180(s32 a, s32 b, Blk* blk);
s32 fn_1_272CC(s32 a, s32 b);
s32 fn_1_2C618(long, void*);
Entry* fn_1_39360(void* a, u32 i);
void* fn_1_136A10(void* a, s32 b);

void fn_1_C8F20(Obj* self, StreamW* s) {
    fn_1_C2BC0(self, s);
    u32 pos = s->bit;
    if (pos + 1 <= s->cap) {
        s->bit = pos + 1;
        if (self->b70 != 0)
            s->data[pos >> 3] |= 1 << (pos & 7);
        else
            s->data[pos >> 3] &= ~(1 << (pos & 7));
    }
}

void fn_1_C8FC0(Obj* self, void* unused) {
    World28B0* w = (World28B0*)lbl_1_bss_28B0;
    Sub2b* sub = (Sub2b*)((Sub2*)lbl_1_bss_84C0)->p4;
    u32 now = sub->unkC;
    if (self->b70 == 0 && (u32)(now - self->unk74) > 0x2EE0U) {
        Blk blk;
        blk.a0 = w->unk98;
        blk.a4 = w->unk9C;
        blk.a8 = w->unkA0;
        blk.aC = w->unkA4;
        blk.b0 = w->unkA8;
        blk.b4 = w->unkAC;
        blk.b8 = w->unkB0;
        blk.bC = w->unkB4;
        blk.c0 = w->unkB8;
        blk.c4 = w->unkBC;
        blk.c8 = w->unkC0;
        blk.cC = w->unkC4;
        blk.d0 = w->unkC8;
        blk.d4 = w->unkCC;
        blk.d8 = w->unkD0;
        blk.d9 = 0;
        blk.dc = w->unkD4;
        blk.e0 = 0;
        if (blk.b4 != 0) {
            B834* b = (B834*)lbl_1_bss_B834;
            u32 mask = 0;
            for (u32 i = 0; i < b->f0; i++)
                mask |= 1 << fn_1_39360(b, i)->unk4;
            blk.b4 = mask;
        }
        fn_1_27180(lbl_1_bss_8904, blk.a4, &blk);
    }
    fn_1_C2BB8(self);
}

void fn_1_C9128(Obj* self, void* arg1) {
    if (self->b70 != 0) {
        s32 mgr = lbl_1_bss_8904;
        if (fn_1_272CC(mgr, fn_1_2C618(lbl_1_bss_967C, arg1)) == 0) {
            void* holder = fn_1_136A10(((Bss730*)lbl_1_bss_730)->p54, 1);
            Event* e = (Event*)((Alloc2*)holder)->alloc(0xC);
            if (e != 0) {
                e->p0 = holder;
                e->vt4 = lbl_1_data_1D70;
                e->h8 = 0x13;
                e->vt4 = lbl_1_data_1D54;
                e->vt4 = lbl_1_data_372C;
            }
            fn_1_1698D0((void*)lbl_1_bss_48F78, e, &lbl_1_bss_48F78);
            self->unk74 = ((Sub2b*)((Sub2*)lbl_1_bss_84C0)->p4)->unkC;
            self->b70 = 0;
            self->unkC = 1;
        }
    }
}
}
