// REL unit .text 0x94B0..0x9550 (inside auto/tu_0094b0): run the destroy then
// the release virtual on every queued object and empty the queue.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_94B0(char* self) {
    for (int i = 0; i < *(int*)(self + 0x40); i++) {
        char* object = ((char**)self)[i];
        ((void (*)(void*))(*(void***)object)[0xC / 4])(object);
    }
    for (int i = 0; i < *(int*)(self + 0x40); i++) {
        char* object = ((char**)self)[i];
        ((void (*)(void*))(*(void***)object)[0x10 / 4])(object);
    }
    *(int*)(self + 0x40) = 0;
}
