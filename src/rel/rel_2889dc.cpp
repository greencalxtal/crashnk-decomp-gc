// REL unit .text 0x2889DC..0x288BF4 (carved from auto/tu_2889dc): two
// per-object refresh passes over the two 16-byte tables at +0x4C and +0x58
// (0x2889DC sums a virtual query over +0x24 entries, 0x288A9C resets them),
// a rebuild of the +0x2C vector from entries with flag 0x40 (0x288B24), and a
// copy of a 8-byte record into the table at +0x40 (0x288BC0). Class names are
// placeholders: only offsets, vtable slots and call targets are verified from
// retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#define VSLOT(p, off) ((*(void***)(p))[(off) / 4])

extern "C" {
extern char lbl_1_data_36488[];

void fn_1_2574E0(char* self, int n, void* fill);
void fn_1_23A1C8(void* vec, void* slot, int n, void* value);

void fn_1_2889DC(char* self);
void fn_1_288A9C(char* self);
void fn_1_288B24(char* self);
void fn_1_288BC0(char* self, char* src);
}

void fn_1_2889DC(char* self) {
    for (int i = 0; i < 2; i++) {
        int sum = 0;
        int n = *(int*)(self + 0x24);
        for (int j = 0; j < n; j++)
            sum += ((int (*)(char*, int))VSLOT(self, 0x54))(self, j);

        char* a = *(char**)(self + 0x4C) + i * 0x10;
        fn_1_2574E0(a + 4, sum, lbl_1_data_36488);
        *(unsigned int*)a = *(unsigned int*)(a + 0xC);

        char* b = *(char**)(self + 0x58) + i * 0x10;
        fn_1_2574E0(b + 4, sum, lbl_1_data_36488);
        *(unsigned int*)b = *(unsigned int*)(b + 0xC);
    }
}

void fn_1_288A9C(char* self) {
    for (int i = 0; i < 2; i++) {
        char* a = *(char**)(self + 0x4C) + i * 0x10;
        fn_1_2574E0(a + 4, 0, lbl_1_data_36488);
        *(unsigned int*)a = *(unsigned int*)(a + 0xC);

        char* b = *(char**)(self + 0x58) + i * 0x10;
        fn_1_2574E0(b + 4, 0, lbl_1_data_36488);
        *(unsigned int*)b = *(unsigned int*)(b + 0xC);
    }
}

// Rebuild the vector at +0x2C from the entries of the +0x28 list whose
// class flag 0x40 is set; the vector at +0x2C is cleared first.
void fn_1_288B24(char* self) {
    *(unsigned int*)(self + 0x30) = 0;
    char** p = *(char***)(self + 0x28);
    char** end = p + *(unsigned int*)(self + 0x24);
    for (; p != end; p++) {
        if (((unsigned char*)*p)[0x18] & 0x40)
            fn_1_23A1C8(self + 0x2C, *(char**)(self + 0x34) + *(unsigned int*)(self + 0x30) * 4, 1, p);
    }
}

// Copy the 8-byte record at src into +0x5C / +0x60, then into the table at
// +0x40 at index +0x68.
void fn_1_288BC0(char* self, char* src) {
    *(unsigned int*)(self + 0x5C) = *(unsigned int*)src;
    *(float*)(self + 0x60) = *(float*)(src + 4);
    char* elem = *(char**)(self + 0x40) + *(unsigned int*)(self + 0x68) * 8;
    *(unsigned int*)elem = *(unsigned int*)(self + 0x5C);
    *(float*)(elem + 4) = *(float*)(self + 0x60);
}
