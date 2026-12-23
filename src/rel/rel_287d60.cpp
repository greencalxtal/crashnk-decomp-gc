// REL unit .text 0x287D60..0x287E90 (carved from auto/tu_287bb4): two Havok
// object members (a flag setter, a constructor) and a flag-bit setter.
// Class names are placeholders: only offsets, vtable slots and call targets
// are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#define VSLOT(p, off) ((*(void***)(p))[(off) / 4])

extern "C" {
extern char lbl_1_data_36454[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_3CF0[];

void fn_1_2A6B1C(char* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* object, void* field, int flags);

void fn_1_287D60(char* self, int flag);
char* fn_1_287DAC(char* self, int flag);
void fn_1_287E6C(char* self);
}

// Bit 0x20 of +0x18 takes bit 0 of flag; virtual slot 0x1C gets (flag == 0, 1).
void fn_1_287D60(char* self, int flag) {
    unsigned char* f = (unsigned char*)(self + 0x18);
    *f = (unsigned char)((*f & ~0x20) | ((flag & 1) << 5));
    ((void (*)(char*, int, int))VSLOT(self, 0x1C))(self, (flag & 0xFF) == 0, 1);
}

char* fn_1_287DAC(char* self, int flag) {
    if (self == 0)
        return 0;
    *(void**)self = lbl_1_data_36454;
    *(void**)self = lbl_1_data_33EC4;
    *(void**)self = lbl_1_data_33E84;
    fn_1_2A6B1C(self, 1);
    fn_1_2321F8(self + 8, 0);
    *(void**)self = lbl_1_data_3CF0;
    if ((short)flag > 0)
        fn_1_236F64(self, *(void**)(self + 4), 7);
    return self;
}

void fn_1_287E6C(char* self) {
    unsigned char* f = (unsigned char*)(self + 0x18);
    *f = (unsigned char)(*f | 0x80);
    *f = (unsigned char)(*f & ~0x40);
}
