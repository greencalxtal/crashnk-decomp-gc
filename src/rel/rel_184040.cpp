// REL unit .text 0x184040..0x184068 (inside auto/tu_18356c): nested table
// lookup: element [arg2] of the array at ((self+0x20)->0x10), then
// ((element+0x20)->0x10)[arg1->0x54].
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_184040(char* self, char* arg1, int arg2);

int fn_1_184040(char* self, char* arg1, int arg2) {
    char* list = *(char**)(*(char**)(self + 0x20) + 0x10);
    char* element = *(char**)(list + arg2 * 4);
    int* inner = *(int**)(*(char**)(element + 0x20) + 0x10);
    return inner[*(int*)(arg1 + 0x54)];
}
