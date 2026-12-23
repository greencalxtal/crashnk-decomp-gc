// REL unit .text 0x1C76D4..0x1C7C8C (fn_1_1C76D4, fn_1_1C7978, fn_1_1C7A6C,
// fn_1_1C7ACC, fn_1_1C7B2C, fn_1_1C7BA8). Carved from auto/tu_1c76d4.cpp.
//
// The object (self) is a UI widget: +0x1C resource path source, +0x20 scene
// node (refcounted, its +0x20 is a matrix), +0x24..+0x30 position/scale,
// +0x40 flag, +0x48/+0x4C 64-bit timer, +0x51 active flag.
// The stream (`stream`) is a read cursor at +0xC over a big-endian record.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

extern "C" {
extern void* lbl_1_bss_730;      // game state pointer; +0x58 is the scene root
extern void* lbl_1_bss_4F7C8;    // current selection (pointer variable)

void fn_1_1A03F0(void* self, void* stream);
void fn_1_1A2AF4(f32* x, f32* y);  // scales *x, *y; the callee ignores a third argument
void* fn_1_1BA1BC(void* stream);
void* fn_1_1BAB18(void* base, u32 n);
void* fn_1_1B8E40(u32 size);
void fn_1_1B8EB8(void* p);
void* fn_1_1C7C8C(void* self);
void fn_1_1C7D74(void* self, void* arg);
void fn_1_1C7CC0(void* self, void* arg);
void* fn_1_1C9658(char* path);
void fn_800590E4(void* p);
void* fn_80130168(void* pool);
void* fn_80134B3C(void* pool);
void fn_800A66FC(void* m);
void fn_800A6EE0(void* m, void* t);
void fn_800A7194(void* m, void* v);
void fn_800A7450(void* m, f32 x, f32 y, f32 z);
void fn_80112E94(void* a, void* b);
void* memcpy(void* dst, const void* src, unsigned long n);
char* strcat(char* dst, const char* src);
char* strcpy(char* dst, const char* src);
unsigned long strlen(const char* s);
}

#define RC(o) (*(s32*)((char*)(o) + 4))
#define PTR_AT(p, off) (*(void**)((char*)(p) + (off)))
#define F32_AT(p, off) (*(f32*)((char*)(p) + (off)))
#define VSLOT(o, off) (((void**)*(void**)(o))[(off) / 4])

// Drops one reference; the object is freed when the low 23 bits reach zero.
static void release(void* o) {
    if (o != 0) {
        RC(o) -= 1;
        if ((RC(o) & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

// Stream cursor at +0xC: the record is read with copy-then-advance.
static char* cursor(void* st) { return (char*)PTR_AT(st, 0xC); }
static void advance(void* st, u32 n) { PTR_AT(st, 0xC) = (char*)PTR_AT(st, 0xC) + n; }

extern "C" void fn_1_1C76D4(void* self, void* stream) {
    char* s = (char*)self;

    fn_1_1A03F0(self, stream);
    s32 mode;
    memcpy(&mode, cursor(stream), 4);
    advance(stream, 4);
    *(u8*)(s + 0x40) = (u8)(mode == 1);
    PTR_AT(s, 0x1C) = fn_1_1BA1BC(stream);

    void* old = PTR_AT(s, 0x20);
    void* sub = PTR_AT(lbl_1_bss_730, 0x58);
    release(old);
    PTR_AT(s, 0x20) = fn_80134B3C(sub);
    fn_800A66FC((char*)PTR_AT(s, 0x20) + 0x20);

    // Fields +0x34..+0x30 are read in this order; the first read is not
    // preceded by an advance, the others are.
    memcpy(s + 0x34, cursor(stream), 4);
    advance(stream, 4);
    memcpy(s + 0x38, cursor(stream), 4);
    advance(stream, 4);
    memcpy(s + 0x3C, cursor(stream), 4);
    advance(stream, 4);
    memcpy(s + 0x24, cursor(stream), 4);
    advance(stream, 4);
    memcpy(s + 0x28, cursor(stream), 4);
    advance(stream, 4);
    memcpy(s + 0x2C, cursor(stream), 4);
    advance(stream, 4);
    memcpy(s + 0x30, cursor(stream), 4);
    advance(stream, 4);
    fn_1_1A2AF4((f32*)(s + 0x34), (f32*)(s + 0x38));

    *(f32*)(s + 0x38) = 480.0f - *(f32*)(s + 0x38);
    f32 sp10 = F32_AT(s, 0x24);
    f32 spC = F32_AT(s, 0x24);
    fn_1_1A2AF4(&sp10, &spC);
    fn_800A7450((char*)PTR_AT(s, 0x20) + 0x20, F32_AT(s, 0x28), F32_AT(s, 0x2C), F32_AT(s, 0x30));
    f32 vec[3] = {sp10, spC, F32_AT(s, 0x24)};
    fn_800A7194((char*)PTR_AT(s, 0x20) + 0x20, vec);
    fn_800A6EE0((char*)PTR_AT(s, 0x20) + 0x20, s + 0x34);

    void* obj = fn_80130168(PTR_AT(lbl_1_bss_730, 0x58));
    // Slot 0x90 takes an unused r4 and two ints (r5, r6 = 0 here).
    ((void (*)(void*, s32, s32, s32))VSLOT(obj, 0x90))(obj, 0, 0, 0);
    ((void (*)(void*, f32))VSLOT(obj, 0x88))(obj, 1.0f);
    fn_80112E94(PTR_AT(s, 0x20), obj);
    release(obj);
}

extern "C" void fn_1_1C7978(void* self, void* stream) {
    char* s = (char*)self;

    fn_1_1C76D4(self, stream);
    s32 v;
    memcpy(&v, cursor(stream), 4);
    advance(stream, 4);
    s32 t = v * 1000000;
    *(s32*)(s + 0x4C) = t;
    *(s32*)(s + 0x48) = t >> 31;
    // r4 is not set before the virtual call in the retail code (shortcut: 0).
    void* p = fn_1_1C7C8C(self);
    ((void (*)(void*, s32, s32, s32))VSLOT(p, 0x90))(p, 0, *(s32*)(s + 0x48), *(s32*)(s + 0x4C));

    void* tmp = fn_80134B3C(PTR_AT(lbl_1_bss_730, 0x58));
    fn_80112E94(fn_1_1C7C8C(self), tmp);
    fn_1_1C7D74(self, lbl_1_bss_4F7C8);
    release(tmp);
}

extern "C" void fn_1_1C7BA8(void* self);

extern "C" void fn_1_1C7A6C(void* self) {
    u8* flag = (u8*)self + 0x51;
    if (*flag == 0) {
        *flag = 1;
        void* p = fn_1_1C7C8C(self);
        ((void (*)(void*, f32))VSLOT(p, 0x88))(p, 1.0f);
        fn_1_1C7BA8(self);
    }
}

extern "C" void fn_1_1C7ACC(void* self) {
    u8* flag = (u8*)self + 0x51;
    if (*flag != 0) {
        *flag = 0;
        void* p = fn_1_1C7C8C(self);
        ((void (*)(void*, f32))VSLOT(p, 0x88))(p, 1.0f);
        fn_1_1C7BA8(self);
    }
}

extern "C" void fn_1_1C7B2C(void* self, u8 flag) {
    char* buf = (char*)fn_1_1BAB18(PTR_AT(self, 0x1C), 0x200);
    void* res = fn_1_1C9658(buf);
    fn_1_1B8EB8(buf);
    fn_1_1C7CC0(self, res);
    if (flag != 0)
        fn_800A6EE0((char*)PTR_AT(self, 0x20) + 0x20, (char*)self + 0x34);
}

extern "C" void fn_1_1C7BA8(void* self) {
    char* s = (char*)self;

    if (*(u8*)(s + 0x51) == 0) {
        char* buf = (char*)fn_1_1BAB18(PTR_AT(s, 0x1C), 0x200);
        void* res = fn_1_1C9658(buf);
        fn_1_1B8EB8(buf);
        fn_1_1C7CC0(s, res);
        return;
    }

    char* buf = (char*)fn_1_1BAB18(PTR_AT(s, 0x1C), 0x200);
    u32 n1 = strlen(buf);
    char* joined = (char*)fn_1_1B8E40(n1 + strlen("focus_") + 1);
    strcpy(joined, "focus_");
    strcat(joined, buf);
    void* res = fn_1_1C9658(joined);
    fn_1_1B8EB8(joined);
    fn_1_1B8EB8(buf);
    fn_1_1C7CC0(s, res);
}
