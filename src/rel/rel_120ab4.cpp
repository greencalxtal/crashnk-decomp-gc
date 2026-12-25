// REL unit .text 0x120AB4..0x120B18: calls virtual slot 7 of the object with
// 0x5C; when the result is non-null, passes it to fn_1_120B18 with the object
// and the argument, and returns that result. Variant of fn_1_C4A0C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

struct VirtObj {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void* slot7(s32 arg);
};

extern "C" {
void* fn_1_120B18(void* result, void* object, float* dims);

void* fn_1_120AB4(void* arg0, float* arg1) {
    void* result = ((VirtObj*)arg0)->slot7(0x5C);
    if (result != 0) {
        result = fn_1_120B18(result, arg0, arg1);
    }
    return result;
}
}
