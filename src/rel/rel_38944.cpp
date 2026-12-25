// REL unit .text 0x38944..0x389E8 (inside auto/tu_038944): iterate the
// container at +0x164 and release every node through vtable slot 0x14.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Iter {
    char* current;
    char* end;
    char* extra;
    unsigned char flag;
};

extern "C" {
void fn_1_26B3C(Iter* out, void* container, int a, int b);
void fn_1_269A0(char** out, char* list);
void fn_1_269AC(void* container, Iter* iter);
}

extern "C" void fn_1_38944(char* self) {
    Iter iter;
    fn_1_26B3C(&iter, *(void**)(self + 0x164), -1, 0xFF);
    Iter copy = iter;
    char* last;
    while (fn_1_269A0(&last, copy.current), last != copy.end) {
        char* node = *(char**)(copy.end + 0x8);
        ((void (*)(void*))(*(void***)(node + 4))[0x14 / 4])(node);
        fn_1_269AC(*(void**)(self + 0x164), &copy);
    }
}
