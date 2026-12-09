// REL unit .text 0x241C5C..0x241CCC (from tu_241c5c).
//
// When the object is non-null, calls fn_1_236D24 on the object's word at +8
// (if it is non-null), then, when the count (a short) is positive, calls
// fn_1_236F64 with the object and the values 0xC and 0xE. Returns the object.
// The null test repeats in the retail code, so it is kept here.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

extern "C" {
void fn_1_236D24(void* object);
void fn_1_236F64(void* object, s32 a, s32 b);

void* fn_1_241C5C(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                if (arg0 != 0) {
                void* member = *(void**)((char*)arg0 + 8);
                if (member != 0) {
                    fn_1_236D24(member);
                }
                }
            }
        }
        if ((s16)arg1 > 0) {
            fn_1_236F64(arg0, 0xc, 0xe);
        }
    }
    return arg0;
}
}
