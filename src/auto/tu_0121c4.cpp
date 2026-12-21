// REL unit .text 0x121C4..0x12870 (5 functions, 1708 B): boot/shell rain
// setup. fn_1_121C4/fn_1_121E4 drive the shell rain state, fn_1_123CC drains
// the track-load list and stops the loader, fn_1_1256C parses the track's
// rain CSV into two emitter parameter blocks, fn_1_127EC initialises one
// block.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

// Retail keeps fn_1_123CC/fn_1_1256C as calls from fn_1_121E4; with automatic
// inlining on, GC/2.7 inlines them there (fn_1_121E4 grows past its 0x1E8).
#pragma auto_inline off

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

// Object with a vtable; calls go through the retail vtable slots.
static inline void** vtable(void* o) { return *(void***)o; }
static inline void vcall0(void* o, u32 slot) {
    ((void (*)(void*))vtable(o)[slot / 4])(o);
}
static inline void vcall1(void* o, u32 slot, s32 a) {
    ((void (*)(void*, s32))vtable(o)[slot / 4])(o, a);
}

struct RefCounted {
    u32 pad00;  // 0x00
    u32 count;  // 0x04
};

struct Holder {
    u8 pad00[0x10];
    RefCounted* object;  // 0x10
};

struct RainParams {
    s32 unk00;    // 0x00
    s32 unk04;    // 0x04
    f32 unk08;    // 0x08
    f32 unk0C;    // 0x0C
    f32 unk10;    // 0x10
    f32 unk14;    // 0x14
    f32 unk18;    // 0x18
    s32 unk1C;    // 0x1C
    f32 unk20;    // 0x20
    f32 unk24;    // 0x24
    s32 unk28;    // 0x28
    void* unk2C;  // 0x2C
    f32 unk30;    // 0x30
    f32 unk34;    // 0x34
    f32 unk38;    // 0x38
};

// Overlay used by the rain parser: retail walks the parameter array through a
// pointer 8 bytes before each RainParams element (the block header), so the
// parameter stores sit at +0x28..+0x3C of that base.
struct RainView {
    u8 pad00[0x28];
    f32 unk20;    // 0x28
    f32 unk24;    // 0x2C
    u8 pad30[4];
    void* unk2C;  // 0x34
    f32 unk30;    // 0x38
    f32 unk34;    // 0x3C
};

struct RainHandle {
    u8 active;          // 0x00
    u8 pad01[3];
    RefCounted* res;    // 0x04
};

struct Shell {
    u8 pad00[0x04];
    s32 unk04;  // 0x04
    void* unk08;  // 0x08
    void* unk0C;  // 0x0C
    u8 pad10[0x18];
    s32 unk28;  // 0x28
    u8 unk2C;   // 0x2C
    u8 unk2D;   // 0x2D
    u8 unk2E;   // 0x2E
    u8 pad2F;
    s32 unk30;  // 0x30
};

extern "C" {
// Globals owned by other REL units.
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_4FD8C;
extern void* lbl_1_bss_58EE4;
extern void* lbl_1_bss_C50C;
extern s32 lbl_1_bss_4668;
extern s8 lbl_1_bss_466C;
extern u8 lbl_1_bss_FFB4;
extern u8 lbl_1_bss_FFB5;
extern u8 lbl_1_bss_FFB8;
extern u8 lbl_1_data_20B8[];
extern u8 lbl_1_data_21DC[];
// Retail functions.
extern void fn_1_440C(s32 level, ...);
extern void fn_1_10476C(void* p);
extern void fn_1_12E08();
extern void fn_1_3C1E8(u8* p);
extern u8 fn_1_48B78();
extern void fn_1_ACFD4(void* p);
extern s32 fn_1_AE5EC(s32 a);
extern void fn_1_13A2DC(char* dst, u32 size, const char* fmt, ...);
extern void* fn_1_6EE4(void* a, void* b);
extern f32 fn_1_1798B0(void* a, s32 b, s32 c);
extern void fn_1_179B38(void* a, s32 b, s32 c, char* out, s32 size);
extern void fn_1_179630(void* a, s32 b);
extern void fn_1_105C0(RefCounted** out, Holder* holder);
extern u32 fn_1_1DA1E4();
extern void fn_1_1D8054(s32 i);
extern void fn_1_1D8060();
extern s32 fn_1_1D9604();
extern void fn_1_1F280C(void* a, RainHandle* h);
extern void fn_1_1F28EC(s32 a);
extern void fn_80007024(void* ptr, void (*ctor)(void*, s32), void* dtor, u32 size, u32 count);
extern void fn_800590E4(void* p);
extern u8 fn_8005A5AC(void* o, void* meta);
}

extern "C" void fn_1_123CC(Shell* self);
extern "C" void fn_1_1256C(Shell* self);
extern "C" void fn_1_127EC(RainParams* p);

extern "C" void fn_1_121C4(Shell* self) {
    self->unk30 = A<s32>(lbl_1_bss_28B0, 0x60);
    self->unk2E = 1;
}

extern "C" s32 fn_1_121E4(Shell* self, u8 arg1) {
    s32 v = 0;
    if (lbl_1_bss_28B0 != 0) {
        v = A<s32>(lbl_1_bss_28B0, 0x60);
    }
    if (self->unk2E != 0 && (v == self->unk30 || v == 9 || v == 8) &&
        A<u8>(self->unk08, 0x20) == 0) {
        return 1;
    }
    self->unk2E = 0;
    if (self->unk28 > 0) {
        self->unk28--;
        if (self->unk28 == 0) {
            fn_1_123CC(self);
            fn_1_1256C(self);
        }
    }
    if (self->unk04 != 0 && arg1 != 0) {
        if (self->unk04 > 0) {
            self->unk04--;
        }
        return 1;
    }
    if (self->unk2C != 0 && self->unk2D != 0) {
        u8 ready = 0;
        if (lbl_1_bss_FFB5 == 0 && lbl_1_bss_FFB4 == 0 && fn_1_48B78() != 0 &&
            lbl_1_bss_FFB8 == 0 && A<s32>(lbl_1_bss_4FD8C, 4) == 0) {
            ready = 1;
        }
        if (ready != 0) {
            fn_1_10476C(lbl_1_bss_43CDC);
            fn_1_3C1E8((u8*)lbl_1_bss_C50C);
            self->unk2C = 0;
            fn_1_12E08();
        }
    }
    if (lbl_1_bss_466C == 0) {
        lbl_1_bss_466C = 1;
        lbl_1_bss_4668 = 0;
    }
    fn_1_440C(1);
    fn_1_ACFD4(self->unk08);
    fn_1_440C(2);
    return 1;
}

extern "C" void fn_1_123CC(Shell* self) {
    fn_1_440C(0xD, lbl_1_data_21DC);
    while (((u8 (*)(void*))vtable(self->unk0C)[0x2A4 / 4])(self->unk0C) == 0) {
    }
    for (u32 i = 0; i < A<u32>(A<void*>(A<void*>(*(void**)self->unk08, 0x1C), 0x08), 0x08); i++) {
        void* o = ((void**)A<void*>(A<void*>(A<void*>(*(void**)self->unk08, 0x1C), 0x08), 0x10))[i];
        if (o == 0 || fn_8005A5AC(o, lbl_1_bss_58EE4) == 0) {
            o = 0;
        }
        if (o != 0) {
            vcall0(o, 0x60);
            if (fn_1_1DA1E4() == 0) {
                vcall0(o, 0x5C);
            } else {
                for (s32 j = 0; j < fn_1_1D9604(); j++) {
                    fn_1_1D8054(j);
                    vcall0(o, 0x5C);
                    fn_1_1D8060();
                }
            }
            vcall0(o, 0x64);
        }
    }
    vcall1(self->unk0C, 0x2B0, 3);
    vcall0(self->unk0C, 0x2A8);
    fn_1_440C(0xE, lbl_1_data_21DC);
    self->unk2D = 1;
}

extern "C" void fn_1_127EC(RainParams* p) {
    p->unk00 = 2;
    p->unk04 = 2;
    p->unk08 = 5.0f;
    p->unk0C = 10.0f;
    p->unk10 = 5.0f;
    p->unk14 = 5.0f;
    p->unk18 = 20.0f;
    p->unk1C = 0xFFFFFF;
    p->unk20 = 1.0f;
    p->unk24 = 1.0f;
    p->unk28 = 0;
    p->unk2C = 0;
    p->unk30 = 0.0f;
    p->unk34 = 1.0f;
    p->unk38 = 0.0f;
}

extern "C" void fn_1_1256C(Shell* self) {
    char path[0x100];
    char buf[2][0x100];
    RainParams params[2];
    RainHandle handle;

    fn_1_13A2DC(path, 0x100, (const char*)lbl_1_data_20B8 + 0x130,
                fn_1_AE5EC(A<s32>(lbl_1_bss_28B0, 0x17C)));
    void* table = fn_1_6EE4(lbl_1_bss_E78, path);
    fn_80007024(params, (void (*)(void*, s32))fn_1_127EC, 0, sizeof(RainParams), 2);
    handle.active = 0;
    handle.res = 0;
    if (table != 0) {
        handle.active = 1;
        RefCounted* tmp;
        fn_1_105C0(&tmp, (Holder*)self);
        handle.res = tmp;
        if (tmp != 0) {
            tmp->count--;
            if ((tmp->count & 0x7FFFFF) == 0) {
                fn_800590E4(tmp);
            }
        }
        s32 index = 2;
        for (s32 i = 0; i < 2; i++) {
            RainView* view = (RainView*)((u8*)params + i * 0x3C - 8);
            fn_1_179B38(table, index, 0, buf[i], 0x100);
            index++;
            view->unk2C = buf[i];
            view->unk20 = fn_1_1798B0(table, index, 0);
            view->unk24 = fn_1_1798B0(table, index, 1);
            index++;
            view->unk30 = fn_1_1798B0(table, index, 0);
            view->unk34 = fn_1_1798B0(table, index, 1);
            index += 2;
        }
        fn_1_179630(table, -1);
        void* o = *(void**)table;
        ((void (*)(void*, void*))vtable(o)[0x2C / 4])(o, table);
    } else {
        handle.active = 0;
    }
    fn_1_1F280C(A<void*>(lbl_1_bss_730, 0x60), &handle);
    fn_1_1F28EC(1);
}
