// REL unit .text 0x172D70..0x172DF4 (inside auto/tu_172b5c): remove the first
// matching word from the array at +0x40 (count +0x44) and shift the rest.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* memmove(void* dst, const void* src, unsigned int size);

void fn_1_172D70(char* self, unsigned int key);
}

void fn_1_172D70(char* self, unsigned int key) {
    unsigned int n = *(unsigned int*)(self + 0x44);
    for (unsigned int i = 0; i < n; i++) {
        char* p = *(char**)(self + 0x40) + i * 4;
        if (*(unsigned int*)p == key) {
            memmove(p, p + 4, (n - i - 1) * 4);
            (*(int*)(self + 0x44))--;
            break;
        }
    }
}
