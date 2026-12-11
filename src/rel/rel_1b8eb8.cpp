// REL unit .text 0x1B8EB8..0x1B8EF8 (inside auto/tu_1b8e40): pop one 8-byte
// entry of the stack at lbl_1_bss_4CBF8 (+0x500 data, +0x504 total, +0x508
// count) and subtract its first word from the total.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Entry {
    int value;
    int other;
};

struct State {
    char pad[0x500];
    Entry* stack;
    int total;
    unsigned int count;
};

extern "C" {
extern char lbl_1_bss_4CBF8[];

void fn_1_1B8EB8();
}

void fn_1_1B8EB8() {
    State* s = (State*)lbl_1_bss_4CBF8;
    unsigned int n = s->count;
    if (n == 0)
        return;
    if (n > 8)
        return;
    n -= 1;
    s->count = n;
    s->total -= s->stack[n].value;
}
