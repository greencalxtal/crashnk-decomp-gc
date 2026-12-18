// REL unit .text 0x6C468..0x6C4B4: bit-1 flag getter for the handle's
// object (the setter is fn_1_6C43C), and a check that the object's two
// 64-bit counters at +0xD8 and +0xE0 still sum to the handle's saved word
// at +0x44 (fn_1_6C0D8 caches the low word of that sum there).
//
// fn_1_6C478 is EQUIVALENT, not matching: the instruction sequence is the
// retail one, but MWCC rotates the saved-word/counter-high registers
// (r4/r5/r6) relative to retail. Note the low-word add is `addc`, so it
// consumes the entry carry-out flag exactly as retail does; writing the
// plain 64-bit add preserves that behaviour under this compiler.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" unsigned char fn_1_6C468(char* self) {
    char* object = *(char**)self;
    return (*(unsigned*)(object + 0x24) >> 1) & 1;
}

extern "C" bool fn_1_6C478(char* self) {
    char* object = *(char**)self;
    unsigned long long saved = *(unsigned*)(self + 0x44);
    unsigned long long a = *(unsigned long long*)(object + 0xD8);
    unsigned long long b = *(unsigned long long*)(object + 0xE0);
    return b + a != saved;
}
