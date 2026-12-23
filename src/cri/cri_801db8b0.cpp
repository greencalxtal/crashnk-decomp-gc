// cri unit .text 0x801DB8B0-0x801DB910: small setters on the cri record.

#define CRI_AT(T, p, off) (*(T*)((unsigned char*)(p) + (off)))

extern "C" {

void fn_801DB8B0(void* self, int v) {
    if (v > 0) CRI_AT(int, self, 0x10) = v;
}

// 8-byte copies (lfd/stfd) of the two doubles of the argument block
void fn_801DB8C0(void* self, const void* src) {
    CRI_AT(double, self, 0x168) = CRI_AT(const double, src, 0);
    CRI_AT(double, self, 0x170) = CRI_AT(const double, src, 8);
}

void fn_801DB8D4(void* self, const void* src) {
    CRI_AT(double, self, 0x158) = CRI_AT(const double, src, 0);
    CRI_AT(double, self, 0x160) = CRI_AT(const double, src, 8);
}

void fn_801DB8E8(void* self, const void* src) {
    CRI_AT(double, self, 0x148) = CRI_AT(const double, src, 0);
    CRI_AT(double, self, 0x150) = CRI_AT(const double, src, 8);
}

void fn_801DB8FC(void* self, const void* src) {
    CRI_AT(double, self, 0x138) = CRI_AT(const double, src, 0);
    CRI_AT(double, self, 0x140) = CRI_AT(const double, src, 8);
}

}
