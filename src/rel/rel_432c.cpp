// REL unit .text 0x432C..0x440C (from tu_00432c).
//
// fn_1_432C tears a manager down: for each of the 11 handles at +0x58 it
// releases the object through vtable +0x7C, calls fn_1_4A48 and clears the
// slot; then it releases the 4 objects of the allocator at +0x54 through
// fn_1_136A10 and finishes with fn_1_1367F4(alloc, 1).
// It calls the empty varargs hook fn_1_440C (rel/rel_440c.cpp) first.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Manager {
    u8 pad00[0x54];
    void* field54;      // 0x54
    void* handles[11];  // 0x58
};

typedef void (*VFnRet)(void*, void*, int);  // hidden return buffer, this, arg
typedef void (*VFn1)(void*, int);           // this, arg

extern "C" {
void fn_1_440C(int, ...);
void fn_1_4BD0(Manager*, int);
void fn_1_4A48(Manager*, int, int);
void* fn_1_136A10(void*, int);
void fn_1_1367F4(void*, int);

void fn_1_432C(Manager* self) {
    fn_1_440C(0);
    for (int i = 0; i < 11; i++) {
        void* o = self->handles[i];
        if (o != 0) {
            fn_1_4BD0(self, i);
            u8 ret[0x20];
            (*(VFnRet*)(*(u8**)o + 0x7C))(ret, o, 0);
            fn_1_4A48(self, i, 1);
            self->handles[i] = 0;
        }
    }
    for (int j = 0; j < 4; j++) {
        void* p = fn_1_136A10(self->field54, j);
        (*(VFn1*)(*(u8**)p + 0x7C))(p, 1);
    }
    fn_1_1367F4(self->field54, 1);
}
} // extern "C"
