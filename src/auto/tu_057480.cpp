// REL unit .text 0x57480..0x574A4 (inside auto/tu_057480): two accessors on
// the object's child pointer at +0x7C.
//
// fn_1_57480 reads the word at +0x2C of the child (two-level getter).
// fn_1_5748C detaches the child: clears the child's +0x04 word, clears the
// object's +0x7C pointer and returns the child.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* fn_1_57480(char* self);
void* fn_1_5748C(char* self);
}

void* fn_1_57480(char* self) {
    return *(void**)(*(char**)(self + 0x7C) + 0x2C);
}

void* fn_1_5748C(char* self) {
    char* child = *(char**)(self + 0x7C);
    *(int*)(child + 0x04) = 0;
    *(void**)(self + 0x7C) = 0;
    return child;
}
