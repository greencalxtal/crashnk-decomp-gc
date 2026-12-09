// REL unit .text 0x198E6C..0x198F08: destructor of a reference-counted holder
// (pointer at +0, releases it and deletes self when flags > 0) and the
// registration of the next GUI aspect's meta object factory. Names are
// placeholders: only offsets, symbols and callees are verified from the
// retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;

struct TwinRefObj {
    u32 vtable;   // 0x00
    s32 refs;     // 0x04
};

extern "C" void fn_800590E4(TwinRefObj* o);
extern "C" void fn_80006E00(void* p);
extern "C" void fn_80057158(void* factory);
extern "C" void fn_1_198F08();

extern "C" void* fn_1_198E6C(void* self, short flags) {
    if (self != 0) {
        TwinRefObj* o = *(TwinRefObj**)self;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_198EE0() {
    fn_80057158((void*)fn_1_198F08);
}
