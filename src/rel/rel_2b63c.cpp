// REL unit .text 0x2B63C..0x2B6F4 (inside auto/tu_02b4ac): scan a list for
// the first node whose flag mask and type pass, with a range end check.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_2B494(void* out, void* list);
void fn_1_2B4A0(void* out, void* list);
}

extern "C" void fn_1_2B63C(char* self, char* list, unsigned mask, unsigned char type) {
    *(void**)self = *(void**)(list + 0x4);
    *(void**)(self + 0x4) = 0;
    *(unsigned*)(self + 0x8) = mask;
    *(unsigned char*)(self + 0xC) = type;
    void* start;
    fn_1_2B494(&start, *(void**)self);
    *(void**)(self + 0x4) = start;
    while (true) {
        char* end;
        fn_1_2B4A0(&end, *(void**)self);
        char* node = *(char**)(self + 0x4);
        if (node == end) {
            break;
        }
        char* record = *(char**)(node + 0x8);
        if (*(unsigned*)(self + 0x8) == 0xFFFFFFFFu) {
            break;
        }
        if ((*(unsigned*)(self + 0x8) & *(unsigned*)(record + 0x38)) != 0) {
            break;
        }
        if (*(unsigned char*)(self + 0xC) != *(unsigned char*)(record + 0x8)) {
            break;
        }
        *(void**)(self + 0x4) = *(void**)node;
    }
}
