// REL unit .text 0x236370..0x2363E4 (from tu_236124).
//
// When the object is non-null, sets its word at +0 to one of three data labels
// (each store follows the same null test), then, when the count (a short) is
// positive, calls fn_1_236F64 with the object, its word at +4 and flag 0xB.
// Returns the object. Same shape as rel/rel_240904.cpp, which passes 0x1A.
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
extern char lbl_1_data_3405C;
extern char lbl_1_data_34068;
extern char lbl_1_data_3CF0;
void fn_1_236F64(void* object, void* field, s32 flags);

void* fn_1_236370(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &lbl_1_data_3405C;
        if (arg0 != 0) {
            *(void**)arg0 = &lbl_1_data_34068;
            if (arg0 != 0) {
                *(void**)arg0 = &lbl_1_data_3CF0;
            }
        }
        if ((s16)arg1 > 0) {
            fn_1_236F64(arg0, *(void**)((char*)arg0 + 4), 0xb);
        }
    }
    return arg0;
}
}
