// REL unit .text 0x26A124..0x26A1A0 (inside auto/tu_269e30): order two entries
// by +0x14 then +0x50 and hand their combined key to fn_1_275BE4.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_275BE4(int* out, char* table, long long* key);

void fn_1_26A124(char* self, char* a, char* b);
}

void fn_1_26A124(char* self, char* a, char* b) {
    char* p = a;
    char* q = b;
    if (*(int*)(a + 0x14) < *(int*)(b + 0x14) ||
        (*(int*)(a + 0x14) == *(int*)(b + 0x14) &&
         *(unsigned int*)(a + 0x50) < *(unsigned int*)(b + 0x50))) {
        p = b;
        q = a;
    }
    long long key = ((long long)(int)p << 32) | (unsigned int)q;
    int out[2];
    fn_1_275BE4(out, self + 0x50, &key);
}
