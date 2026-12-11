// REL unit .text 0x6DD8..0x6EE4 (inside auto/tu_006dd8): finds a free
// 0x60-byte slot, fills its header through fn_1_13A2DC and the argument fields,
// and returns 1; 0 when no slot is free or the state is 9.

extern "C" {
extern char lbl_1_data_195C[];
void fn_1_13A2DC(void* dst, int size, const char* fmt, ...);
int fn_1_84E0(char*, int);

int fn_1_6DD8(char* self, int a, int b, int c, int unused, int e, int f, int g,
              unsigned char h) {
    int slot = 0xFA;
    for (int i = 0; i < 0xFA; i++) {
        if (*(int*)(self + i * 0x60 + 0x50) == 9) {
            slot = i;
            break;
        }
    }
    if (slot == 0xFA)
        return 0;
    if (g == 0) {
        g = fn_1_84E0(self, a);
        if (g == 9)
            return 0;
    }
    char* s = self + slot * 0x60 + 8;
    fn_1_13A2DC(s, 0x40, lbl_1_data_195C, a);
    *(int*)(s + 0x40) = b;
    *(int*)(s + 0x44) = c;
    *(int*)(s + 0x4C) = 0;
    *(int*)(s + 0x48) = g;
    *(int*)(s + 0x54) = e;
    *(int*)(s + 0x58) = f;
    *(int*)(s + 0x5C) = (h == 0) ? 0x80 : 0;
    return 1;
}
}
