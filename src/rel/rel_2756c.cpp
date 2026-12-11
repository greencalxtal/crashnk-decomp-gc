// REL unit .text 0x2756C..0x275A0 (inside auto/tu_0272a8): element accessor of
// a 0x70-byte record array, each record with a live flag at +0x20 and
// 0x18-byte slots at +0x24.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Slot {
    int w[6];
};

struct Block {
    char pad[0x20];
    unsigned int alive;
    Slot slots[3];
    int tail;
};

struct Obj {
    Block blocks[4];
};

extern "C" {
void* fn_1_2756C(Obj* self, int a, int b);
}

void* fn_1_2756C(Obj* self, int a, int b) {
    if (self->blocks[a].alive != 0)
        return &self->blocks[a].slots[b];
    return 0;
}
