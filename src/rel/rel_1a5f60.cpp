// REL unit .text 0x1A5F60..0x1A5F98 (GUI factory, from tu_1a4574).
//
// Allocates 124 bytes through fn_1_1B8D58 and constructs the object with
// fn_1_1A5F98; returns null when the allocation fails.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" {
void* fn_1_1B8D58(u32 size);
void* fn_1_1A5F98(void* object);

void* fn_1_1A5F60() {
    void* object = fn_1_1B8D58(124);
    if (object != 0) {
        object = fn_1_1A5F98(object);
    }
    return object;
}
}
