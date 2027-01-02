// REL unit .text 0x75954..0x75A58 (auto/tu_075954, AI difficulty).
//
// fn_1_75954 loads the reader for the name fn_1_75A5C(self) from the global at
// lbl_1_bss_E78 (fn_1_6EE4), stores six reader values into the object (+8 and
// +C scaled by the constant lbl_1_rodata_148F0, +10..+1C plain), closes the
// reader with fn_1_179630(reader, -1) and then calls its virtual slot 0x2C
// (object at *reader, reader as the second argument).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

typedef signed int s32;
typedef float f32;

struct AiObj75954 {
    s32 key;        // 0x00
    void* vt;       // 0x04
    f32 f08;        // 0x08: K * reader(1, 0)
    f32 f0c;        // 0x0C: K * reader(2, 0)
    f32 f10;        // 0x10: reader(3, 0)
    f32 f14;        // 0x14: reader(4, 0)
    f32 f18;        // 0x18: reader(5, 0)
    f32 f1c;        // 0x1C: reader(6, 0)
};

extern "C" {
extern void* lbl_1_bss_E78;
extern const f32 lbl_1_rodata_148F0;
void* fn_1_75A5C(void* object);
void* fn_1_6EE4(void* g, char* name);
f32 fn_1_1798B0(void* reader, s32 row, s32 col);
void fn_1_179630(void* reader, s32 flags);

void fn_1_75954(void* self) {
    AiObj75954* o = (AiObj75954*)self;
    void* name = fn_1_75A5C(self);
    void* reader = fn_1_6EE4(lbl_1_bss_E78, (char*)name);

    o->f08 = lbl_1_rodata_148F0 * fn_1_1798B0(reader, 1, 0);
    o->f0c = lbl_1_rodata_148F0 * fn_1_1798B0(reader, 2, 0);
    o->f10 = fn_1_1798B0(reader, 3, 0);
    o->f14 = fn_1_1798B0(reader, 4, 0);
    o->f18 = fn_1_1798B0(reader, 5, 0);
    o->f1c = fn_1_1798B0(reader, 6, 0);

    fn_1_179630(reader, -1);
    struct VCall {
    IG_MWCC_VT_HEADER();
        virtual void d08(); virtual void d0c(); virtual void d10(); virtual void d14();
        virtual void d18(); virtual void d1c(); virtual void d20(); virtual void d24();
        virtual void d28(); virtual void call(void* r);  // slot 0x2C
    };
    ((VCall*)*(void**)reader)->call(reader);
}
}
