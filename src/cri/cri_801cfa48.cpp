// cri unit .text 0x801CFA48-0x801CFA78
// Clears the leading state words of a CRI object (+0x0, +0x4, +0x8, +0xC) and +0x90.

#define FI(p, off) (*(int*)((char*)(p) + (off)))

extern "C" void fn_801CFA48(void* self) {
    FI(self, 0x0) = 0;
    FI(self, 0xC) = 0;
    FI(self, 0x90) = 0;
}

extern "C" void fn_801CFA5C(void* self) {
    FI(self, 0x0) = 0;
    FI(self, 0x4) = 0;
    FI(self, 0x8) = 0;
    FI(self, 0xC) = 0;
    FI(self, 0x90) = 0;
}
