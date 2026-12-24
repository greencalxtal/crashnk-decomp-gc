// REL unit .text 0x870B0..0x87710: fn_1_870B0 (drop the first array entry),
// fn_1_870EC, fn_1_87114 (two fn_1_6DD8 registrations), fn_1_871BC (name ->
// index lookup), fn_1_873B0 (loads a reader table into the object).
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

typedef void (*FnSet)(void*, void*);
typedef s32 (*FnS32)(void*, s32);

extern "C" char lbl_1_data_F238[];
extern "C" char lbl_1_data_F27C[];
extern "C" char lbl_1_data_F29C[];
extern "C" void* lbl_1_bss_E78;
extern "C" f32 lbl_1_rodata_14AA0;

extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" int fn_1_840F4(void* obj);
extern "C" void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern "C" s32 fn_1_1796E8(void* a);
extern "C" s32 fn_1_83F34(s32 obj, void* alloc, s32 count);
extern "C" void* fn_1_7EDF0(void* obj, s32 size);
extern "C" void* fn_1_7EF44(void* a, s32 b);
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" s32 fn_1_179A40(void* reader, s32 row, s32 col);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" u8 fn_1_179CDC(void* reader, s32 row, s32 col, s32 arg);
extern "C" void fn_1_179B38(void* src, s32 line, s32 column, u8* out, s32 size);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);

// Drops the first word of the table at obj+0x20 and shrinks the count at +0x48.
extern "C" void fn_1_870B0(void* self) {
    char* o = (char*)self;
    s32 n = *(s32*)(o + 0x48);
    *(s32*)(o + 0x48) = n - 1;
    for (s32 i = 0; i < *(s32*)(o + 0x48); i++) {
        *(u32*)(o + 0x20 + i * 4) = *(u32*)(o + 0x24 + i * 4);
    }
}

extern "C" void* fn_1_870EC(void* self) {
    return (char*)(u32)fn_1_840F4(*(void**)((char*)self + 0xc)) + 0x28c8;
}

extern "C" void fn_1_87114(void* self, void* arg) {
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_F27C, arg, 0, 0, 0, 0, 0, 0);
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_F29C, arg, 0, 0, 0, 0, 0, 0);
    *((u8*)self + 8) = 1;
}

// Returns the index of the first name that matches (0..14), 0xf for the last
// name, or 0 when nothing matches.
extern "C" s32 fn_1_871BC(void* self) {
    char* F = lbl_1_data_F238;
#define CHK871(off, ret) if (fn_8003D81C(self, F + (off)) == 0) return (ret);
    CHK871(0x84, 0)
    CHK871(0x8c, 1)
    CHK871(0x98, 3)
    CHK871(0xa0, 2)
    CHK871(0xa8, 4)
    CHK871(0xb4, 5)
    CHK871(0xbc, 6)
    CHK871(0xc4, 7)
    CHK871(0xcc, 8)
    CHK871(0xd8, 9)
    CHK871(0xe4, 10)
    CHK871(0xec, 11)
    CHK871(0xf4, 12)
    CHK871(0xfc, 13)
    CHK871(0x100, 14)
#undef CHK871
    return fn_8003D81C(self, F + 0x104) == 0 ? 0xf : 0;
}

extern "C" void fn_1_873B0(void* self) {
    char* s = (char*)self;
    char* F = lbl_1_data_F238;
    void* reader = fn_1_6EE4(lbl_1_bss_E78, F + 0x44);
    s32 cnt = fn_1_1796E8(reader) - 3;
    *(s32*)(s + 0x18) = cnt;
    void* obj = *(void**)s;
    s32 t = VCALL(FnS32, obj, 0x1c)(obj, 0xc);
    s32 tbl = 0;
    if (t != 0) tbl = fn_1_83F34(t, *(void**)s, cnt);
    *(s32*)(s + 0xc) = tbl;
    *(void**)(s + 0x10) = fn_1_7EDF0(*(void**)s, cnt << 5);
    *(s32*)(s + 0x14) = VCALL(FnS32, *(void**)s, 0x1c)(*(void**)s, cnt * 12);

    for (s32 r23 = cnt - 1; r23 >= 0; r23--) {
        s32 r26 = r23 + 3;
        s32 v = fn_1_179A40(reader, r26, 0);
        *(void**)(*(char**)(s + 0x14) + r23 * 12) = fn_1_7EF44(*(void**)(s + 0x10), v);
        *(s32*)(*(char**)(s + 0x14) + r23 * 12 + 4) = fn_1_179780(reader, r26, 1) - 1;
        *(u8*)(*(char**)(s + 0x14) + r23 * 12 + 8) = fn_1_179CDC(reader, r26, 2, 0);
    }
    fn_1_179630(reader, -1);
    void* inner = *(void**)reader;
    VCALL(FnSet, inner, 0x2c)(inner, reader);

    reader = fn_1_6EE4(lbl_1_bss_E78, F + 0x64);
    f32 f31 = lbl_1_rodata_14AA0;
    s32 row = 4;
    for (s32 off = 0; *(s32*)(F + off) != -1; off += 4) {
        char* rb = s + *(s32*)(F + off) * 0x168;
        // group 1: entries at +0x4c (value) and +0x50 (text), float at +0x60
        for (s32 j = 0; j < 5; j++, row++) {
            char* q = rb + j * 0x18;
            *(s32*)(q + 0x4c) = fn_1_871BC((void*)(u32)fn_1_179A40(reader, row, 1));
            fn_1_179B38(reader, row, 0, (u8*)(q + 0x50), 0x10);
            f32 f = f31 * fn_1_1798B0(reader, row, 2);
            *(s32*)(q + 0x60) = (s32)f;
        }
        row++;
        // group 2: +0xc4 / +0xc8 / +0xd8
        for (s32 j = 0; j < 5; j++, row++) {
            char* q = rb + j * 0x18;
            *(s32*)(q + 0xc4) = fn_1_871BC((void*)(u32)fn_1_179A40(reader, row, 1));
            fn_1_179B38(reader, row, 0, (u8*)(q + 0xc8), 0x10);
            f32 f = f31 * fn_1_1798B0(reader, row, 2);
            *(s32*)(q + 0xd8) = (s32)f;
        }
        row++;
        // group 3: +0x13c / +0x140 / +0x150
        for (s32 j = 0; j < 5; j++, row++) {
            char* q = rb + j * 0x18;
            *(s32*)(q + 0x13c) = fn_1_871BC((void*)(u32)fn_1_179A40(reader, row, 1));
            fn_1_179B38(reader, row, 0, (u8*)(q + 0x140), 0x10);
            f32 f = f31 * fn_1_1798B0(reader, row, 2);
            *(s32*)(q + 0x150) = (s32)f;
        }
        row += 3;
    }
    fn_1_179630(reader, -1);
    inner = *(void**)reader;
    VCALL(FnSet, inner, 0x2c)(inner, reader);
    *((u8*)s + 9) = 1;
}
