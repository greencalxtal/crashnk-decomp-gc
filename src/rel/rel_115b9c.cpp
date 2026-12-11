// REL unit .text 0x115B9C..0x115BF0 (inside auto/tu_1159d4): virtual create
// with size 0xB98, then hand the new object to fn_1_115BF0 with self.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* fn_1_115BF0(void* object, char* self);

void* fn_1_115B9C(char* self);
}

typedef void* (*CreateFn)(char*, int);

void* fn_1_115B9C(char* self) {
    void* object = ((CreateFn)((void**)*(void**)self)[7])(self, 0xB98);
    if (object != 0)
        object = fn_1_115BF0(object, self);
    return object;
}
