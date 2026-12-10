// REL unit .text 0x25FD00..0x25FD60: destructor helper. Constructs two
// 0x40-byte elements at the object through fn_80006FAC (element destructor
// fn_1_25FD64), then frees the object through fn_80006E00 when the count (a
// short) is positive. Returns the object. Near variant of fn_1_25924, which
// stores a vtable word and calls the base destructor instead. 1 identical
// copy elsewhere in the REL.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" void fn_1_25FD64(void*);
extern "C" void fn_80006FAC(void*, void (*)(void*), unsigned long, unsigned long);
extern "C" void fn_80006E00(void*);

#pragma force_active on

extern "C" void* fn_1_25FD00(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        fn_80006FAC(arg0, fn_1_25FD64, 0x40, 2);
        if ((short)arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
