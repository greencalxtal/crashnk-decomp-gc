// REL unit .text 0x14934..0x14A64 (inside auto/tu_014934): loads the four
// float attributes at +8..+0x14 of the object from a named CSV row.
//
// The reader comes from fn_1_6EE4(lbl_1_bss_E78, name). Row 0 is selected
// through fn_1_179780, then columns 1..4 are read: when fn_1_179E94 reports
// the column absent the float from fn_1_1798B0 is stored. Finally the reader
// is released with fn_1_179630(reader, -1) and the handler at reader+0 gets
// a virtual teardown call (slot 0x2C) with the reader as argument; the ready
// byte at +0x18 is set.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct Handler {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(void* reader);
};

struct Reader {
    Handler* handler;  // 0x00
};

struct Self {
    u8 pad0[8];
    f32 f8;   // 0x08
    f32 fC;   // 0x0C
    f32 f10;  // 0x10
    f32 f14;  // 0x14
    u8 b18;   // 0x18
};

extern "C" void* lbl_1_bss_E78;
extern "C" void* fn_1_6EE4(void* g, void* name);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" u8 fn_1_179E94(void* reader, s32 row, s32 col);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);

extern "C" void fn_1_14934(Self* self, void* name) {
    Reader* reader = (Reader*)fn_1_6EE4(lbl_1_bss_E78, name);
    if (reader == 0) {
        return;
    }
    fn_1_179780(reader, 0, 0);
    if (!fn_1_179E94(reader, 1, 0)) {
        self->f8 = fn_1_1798B0(reader, 1, 0);
    }
    if (!fn_1_179E94(reader, 2, 0)) {
        self->fC = fn_1_1798B0(reader, 2, 0);
    }
    if (!fn_1_179E94(reader, 3, 0)) {
        self->f10 = fn_1_1798B0(reader, 3, 0);
    }
    if (!fn_1_179E94(reader, 4, 0)) {
        self->f14 = fn_1_1798B0(reader, 4, 0);
    }
    fn_1_179630(reader, -1);
    reader->handler->v2C(reader);
    self->b18 = 1;
}
