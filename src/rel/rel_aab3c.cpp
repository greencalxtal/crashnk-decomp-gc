// REL unit .text 0xAAB3C..0xAAB9C (inside auto/tu_aa9d4): 0xCC-byte record
// accessor; a live record at +0xA4 with a null field is re-armed first.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Rec {
    unsigned int value;
    char pad[0xA0];
    unsigned char live;
    char pad2[0x27];
};

struct Owner {
    char pad[0xC];
    Rec* recs;
};

extern "C" {
void fn_1_AAF60(Owner* self, int index);

unsigned int fn_1_AAB3C(Owner* self, int index);
}

unsigned int fn_1_AAB3C(Owner* self, int index) {
    if (self->recs[index].value == 0 && self->recs[index].live != 0)
        fn_1_AAF60(self, index);
    return self->recs[index].value;
}
