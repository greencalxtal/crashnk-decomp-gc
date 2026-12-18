// REL unit .text 0x20EEC..0x20F14 (carved from auto/tu_020eec).
//
// fn_1_20EEC: returns the word at +4 of element `index` in an array of 84-byte
// elements at `self` (mulli 84, add, lwz 4(r3)).
// fn_1_20EFC: clears bytes +4 and +5 of the object and sets byte +6 to 1
// (li/li, three stb).
//
// Struct and field names are local placeholders: only offsets, the 84-byte
// stride and the stored values are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Elem84 {
    int pad;
    int value;
    char rest[76];
};

extern "C" int fn_1_20EEC(Elem84* self, int index) {
    return self[index].value;
}

extern "C" void fn_1_20EFC(char* self) {
    *(unsigned char*)(self + 4) = 0;
    *(unsigned char*)(self + 5) = 0;
    *(unsigned char*)(self + 6) = 1;
}
