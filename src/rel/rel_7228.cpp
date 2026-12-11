// REL unit .text 0x7228..0x72B4 (inside auto/tu_6bd4): scan the 0xFA 0x60-byte
// slots at +8; a slot of type 2 in state 2 is notified and set to state 3.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_7B6C(char* self, char* slot);

void fn_1_7228(char* self);
}

void fn_1_7228(char* self) {
    int off = 0;
    for (int i = 0; i < 0xFA; i++) {
        char* p = self + off + 8;
        int type = *(int*)(p + 0x48);
        if (type != 9 && *(int*)(p + 0x4C) == 2) {
            if (type == 2)
                fn_1_7B6C(self, p);
            *(int*)(p + 0x4C) = 3;
        }
        off += 0x60;
    }
}
