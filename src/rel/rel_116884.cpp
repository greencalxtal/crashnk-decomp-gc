// REL unit .text 0x116884..0x1168CC (inside auto/tu_116884): detach with -1
// then call vtable +0x2C on the owned object with self as argument.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_1168CC(void* self, int arg);

void fn_1_116884(char* self);
}

void fn_1_116884(char* self) {
    fn_1_1168CC(self, -1);
    void* obj = *(void**)self;
    ((void (*)(void*, void*))(*(void***)obj)[11])(obj, self);
}
