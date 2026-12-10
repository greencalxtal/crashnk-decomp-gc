// REL unit .text 0x1699CC..0x169A00 (from tu_1699cc).
//
// Three accessors through the object at +8: a null-guarded getter of its +4
// word, a getter of its +8 word, and a setter of its +0x1C word.
//
// Names are local placeholders: only offsets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Inner {
    char pad00[4];
    void* field04;     // 0x04
    void* field08;     // 0x08
    char pad0C[0x1C - 0x0C];
    int field1C;       // 0x1C
};

struct Outer {
    char pad00[8];
    Inner* inner;      // 0x08
};

extern "C" {
void* fn_1_1699CC(Outer* self) {
    if (self->inner == 0)
        return 0;
    return self->inner->field04;
}

void* fn_1_1699E8(Outer* self) {
    return self->inner->field08;
}

void fn_1_1699F4(Outer* self, int value) {
    self->inner->field1C = value;
}
} // extern "C"
