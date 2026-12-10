// REL unit .text 0x138C28..0x138C70 (carved from auto/tu_138bfc).
//
// Initialises a small record: owner at +0, the fn_80070574(0) result at +4,
// two zero bytes at +8/+9; returns the record.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* fn_80070574(int);

void* fn_1_138C28(char* self, void* owner) {
    *(void**)self = owner;
    self[8] = 0;
    self[9] = 0;
    *(void**)(self + 4) = fn_80070574(0);
    return self;
}
}
