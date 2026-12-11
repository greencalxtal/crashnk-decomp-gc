// REL unit .text 0x209B8..0x20A68 (inside auto/tu_0207e4): tear down the
// registered helper and release every node of the +0x738 list.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_251A4(void* manager);
void fn_1_20604(void* out, void* list);
void fn_1_205F8(void* out, void* list);
}

extern "C" void fn_1_209B8(char* self) {
    if (*(unsigned char*)(self + 0x71F0) != 0) {
        fn_1_251A4(*(void**)(self + 0x71F4));
        char* holder = self + 0x4;
        ((void (*)(void*))(*(void***)holder)[0xC / 4])(holder);
        char* it;
        char* end;
        fn_1_20604(&it, self + 0x738);
        while (true) {
            fn_1_205F8(&end, self + 0x738);
            if (it == end) {
                break;
            }
            char* node = *(char**)(it + 0x8);
            ((void (*)(void*))(*(void***)node)[0xC / 4])(node);
            it = *(char**)it;
        }
    }
}
