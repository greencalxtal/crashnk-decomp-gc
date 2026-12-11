// REL unit .text 0x16CD58..0x16CDCC (inside auto/tu_16cacc): destroy every
// element of the array at +0x30 (count +0x34) through virtual slot 0x24 of the
// owner at +0xC, then clear the count.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef void (*DestroyFn)(char* object, int arg);

extern "C" {
void fn_1_16CD58(char* self);
}

void fn_1_16CD58(char* self) {
    unsigned int i = 0;
    unsigned int off = 0;
    while (i < *(unsigned int*)(self + 0x34)) {
        char* object = *(char**)(self + 0xC);
        int arg = *(int*)(*(char**)(self + 0x30) + off);
        DestroyFn destroy = (DestroyFn)(*(void**)((char*)*(void**)object + 0x24));
        destroy(object, arg);
        i++;
        off += 4;
    }
    *(int*)(self + 0x34) = 0;
}
