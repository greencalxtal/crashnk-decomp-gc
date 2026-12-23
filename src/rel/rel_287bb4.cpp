// REL unit .text 0x287BB4..0x287D60 (carved from auto/tu_287bb4): constructor
// of a Havok object and two flag/counter helpers. Flag bits live in the byte at
// +0x18: 0x80 (stop), 0x40 (set by 287C34, tested by 287CB8), 0x20 (stop).
// Class names are placeholders: offsets and call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_36454[];
extern float lbl_1_rodata_1ACF8;

void fn_1_2349E8(char* self);
void* fn_1_288638(void* p);
// r3 is the result of fn_1_288638 (no move in retail), then self and arg.
void fn_1_2AB8CC(void* r3, char* self, unsigned char arg);

char* fn_1_287BB4(char* self);
void fn_1_287C34(char* self, unsigned char arg1, unsigned char arg2);
void fn_1_287CB8(char* self, unsigned char arg1);
}

char* fn_1_287BB4(char* self) {
    fn_1_2349E8(self);
    *(char**)(self + 0x00) = lbl_1_data_36454;
    *(float*)(self + 0x14) = lbl_1_rodata_1ACF8;
    unsigned int w = *(unsigned int*)(self + 0x18);
    w = (w & ~0x80000000u) | 0x40000000u;
    w &= ~0x20000000u;
    *(unsigned int*)(self + 0x18) = w;
    *(int*)(self + 0x1C) = 0;
    *(int*)(self + 0x24) = 0;
    *(int*)(self + 0x28) = 0;
    return self;
}

void fn_1_287C34(char* self, unsigned char arg1, unsigned char arg2) {
    unsigned char* flags = (unsigned char*)(self + 0x18);
    if (arg1 != 0 && (*flags & 0x80))
        return;
    *flags = (unsigned char)((*flags & ~0x40) | ((arg1 & 1) << 6));
    void* p = *(void**)(self + 0x24);
    if (p != 0 && arg2 != 0)
        fn_1_2AB8CC(fn_1_288638(p), self, arg1);
}

void fn_1_287CB8(char* self, unsigned char arg1) {
    unsigned char flags = *(unsigned char*)(self + 0x18);
    if (flags & 0x80)
        return;
    if (flags & 0x20)
        return;
    if (arg1 != 0) {
        *(int*)(self + 0x1C) += 1;
        if (!(flags & 0x40)) {
            void** vt = *(void***)self;
            ((void (*)(char*, int, int))vt[7])(self, 1, 1);
        }
    } else {
        int n = *(int*)(self + 0x1C) - 1;
        if (n < 0)
            n = 0;
        *(int*)(self + 0x1C) = n;
    }
}
