// REL unit .text 0x27180..0x27220 (inside auto/tu_026ec8): copies the 0x44-byte
// state block src into self->0x3A8, then overrides one word with the argument
// and marks the state valid.

extern "C" {
void fn_1_27180(char* self, int value, char* src) {
    char* dst = self + 0x3A8;
    *(int*)(dst + 0x00) = *(int*)(src + 0x00);
    *(int*)(dst + 0x04) = *(int*)(src + 0x04);
    *(int*)(dst + 0x08) = *(int*)(src + 0x08);
    *(int*)(dst + 0x0C) = *(int*)(src + 0x0C);
    *(int*)(dst + 0x10) = *(int*)(src + 0x10);
    *(int*)(dst + 0x14) = *(int*)(src + 0x14);
    *(int*)(dst + 0x18) = *(int*)(src + 0x18);
    *(int*)(dst + 0x1C) = *(int*)(src + 0x1C);
    *(int*)(dst + 0x20) = *(int*)(src + 0x20);
    *(int*)(dst + 0x24) = *(int*)(src + 0x24);
    *(int*)(dst + 0x28) = *(int*)(src + 0x28);
    *(int*)(dst + 0x2C) = *(int*)(src + 0x2C);
    *(unsigned char*)(dst + 0x30) = *(unsigned char*)(src + 0x30);
    *(int*)(dst + 0x34) = *(int*)(src + 0x34);
    *(unsigned char*)(dst + 0x38) = *(unsigned char*)(src + 0x38);
    *(unsigned char*)(dst + 0x39) = *(unsigned char*)(src + 0x39);
    *(int*)(dst + 0x3C) = *(int*)(src + 0x3C);
    *(unsigned char*)(dst + 0x40) = *(unsigned char*)(src + 0x40);
    *(int*)(dst + 0x04) = value;
    *(unsigned char*)(dst + 0x44) = 1;
}
}
