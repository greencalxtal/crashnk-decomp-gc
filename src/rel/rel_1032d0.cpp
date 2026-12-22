// REL unit .text 0x1032D0..0x103348 (inside auto/tu_103174): two dispatchers
// that unpack a pair of 16-bit indices from one argument word and call
// through the table at +0x2AC.
//
// fn_1_1032D0 always calls fn_1_106C6C(table[hi], lo); fn_1_103308 skips the
// call when hi is negative and calls fn_1_106DEC(table[hi], lo).
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_103174.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed short s16;

extern "C" {
void fn_1_106C6C(void* obj, s16 index, void*, int, float, float);
void fn_1_106DEC(void* obj, s16 index);

void fn_1_1032D0(char* self, int arg, void* pos, int a, float scale, float alpha);
void fn_1_103308(char* self, int arg);
}

void fn_1_1032D0(char* self, int arg, void* pos, int a, float scale, float alpha) {
    s16 hi = (s16)(arg >> 16);
    s16 lo = (s16)arg;
    void** table = *(void***)(self + 0x2AC);
    fn_1_106C6C(table[hi], lo, pos, a, scale, alpha);
}

void fn_1_103308(char* self, int arg) {
    s16 hi = (s16)(arg >> 16);
    if (hi >= 0) {
        s16 lo = (s16)arg;
        void** table = *(void***)(self + 0x2AC);
        fn_1_106DEC(table[hi], lo);
    }
}
