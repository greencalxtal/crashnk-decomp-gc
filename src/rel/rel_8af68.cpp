// REL unit .text 0x8AF68..0x8AFA0 (from tu_08aef4).
//
// Deletes an object through its virtual deleting destructor: the vtable is at
// 0 and the destructor is the first user slot (+8), called with the delete
// flag 1. rel_a5260.cpp has the same shape with the vtable at +4.
//
// Names are local placeholders: only offsets and vtable slots are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct VObj {
    virtual ~VObj();
};

extern "C" {
void fn_1_8AF68(void* p) {
    delete (VObj*)p;
}
}
