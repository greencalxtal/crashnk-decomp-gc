// cri unit .text 0x801CC768-0x801CC7E0
// ADX header probe.

extern "C" {
extern char lbl_801EBCB8[];
int strncmp(const char* a, const char* b, unsigned long n);
}

extern "C" unsigned int fn_801CC768(const unsigned char* data, int size, int* need) {
    *need = 0x120;
    if (size < 0x120) return 0;
    if (data[0] != 0x80) return 0;
    if (data[1] != 0) return 0;
    return !strncmp((const char*)data + 0x11A, lbl_801EBCB8, 6);
}
