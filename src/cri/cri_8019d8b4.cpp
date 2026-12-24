// cri unit .text 0x8019D8B4-0x8019DB70: header checks for the CRI stream chunks.
// The magic is compared byte by byte, so the code does not depend on host byte order.

extern "C" {
int fn_8019D8B4(unsigned char* arg0, int arg1, short* arg2) {
    if (arg1 < 0x10) {
        return -1;
    }
    if (arg0[0] != 0x80 || arg0[1] != 0x01) {
        return -2;
    }
    *arg2 = (short)(*(short*)(arg0 + 2) + 4);
    return 0;
}
}

// shared header checks for the two block readers below
extern "C" {
void* memcpy(void*, const void*, unsigned long);
}

static int magicIs(const unsigned char* b, unsigned char hi, unsigned char lo) {
    return b[0] == hi && b[1] == lo;
}

static unsigned int readTag(const unsigned char* b) {
    return (unsigned int)b[0] << 24 | (unsigned int)b[1] << 16 | (unsigned int)b[2] << 8 | b[3];
}

extern "C" {
int fn_8019D8EC(unsigned char* arg0, int arg1, int* arg2, void* arg3, short* arg4, short* arg5) {
    int r = 0;
    unsigned int mode = 0;
    *arg2 = 0;
    if (arg1 < 0x14) {
        r = -1;
    } else if (!magicIs(arg0, 0x80, 0x00)) {
        r = -2;
    } else if (*(short*)(arg0 + 2) < 0x10) {
        r = -1;
    } else {
        mode = arg0[0x12];
    }
    if (r != 0) {
        return r;
    }
    int need = (mode == 4) ? 0x48 : 0x3C;
    if (arg1 < need) {
        return -1;
    }
    if (!magicIs(arg0, 0x80, 0x00)) {
        return -2;
    }
    if (*(short*)(arg0 + 2) < need - 4) {
        return -1;
    }
    unsigned char* b = arg0 + ((mode == 4) ? 0x20 : 0x14);
    if (readTag(b + 4) != 0x41494E46) {
        return -2;
    }
    *arg2 = *(int*)(b + 8);
    memcpy(arg3, b + 0xC, 0x10);
    *arg4 = *(short*)(b + 0x1C);
    arg5[0] = *(short*)(b + 0x20);
    arg5[1] = *(short*)(b + 0x22);
    return 0;
}

int fn_8019DA54(unsigned char* arg0, int arg1, int* arg2, short* arg3, short* arg4, int* arg5, int* arg6, int* arg7, int* arg8) {
    int r = 0;
    unsigned int mode = 0;
    *arg3 = 0;
    if (arg1 < 0x14) {
        r = -1;
    } else if (!magicIs(arg0, 0x80, 0x00)) {
        r = -2;
    } else if (*(short*)(arg0 + 2) < 0x10) {
        r = -1;
    } else {
        mode = arg0[0x12];
    }
    if (r != 0) {
        return r;
    }
    int need = (mode == 4) ? 0x3C : 0x30;
    if (arg1 < need) {
        return -1;
    }
    if (!magicIs(arg0, 0x80, 0x00)) {
        return -2;
    }
    if (*(short*)(arg0 + 2) < need - 4) {
        return -1;
    }
    int off = (mode == 4) ? 0x20 : 0x14;
    unsigned char* b = arg0 + off;
    *arg2 = *(short*)(arg0 + off);
    *arg3 = *(short*)(b + 2);
    if (*arg3 != 1) {
        return -2;
    }
    *arg4 = *(short*)(b + 6);
    *arg5 = *(int*)(b + 8);
    *arg6 = *(int*)(b + 0xC);
    *arg7 = *(int*)(b + 0x10);
    *arg8 = *(int*)(b + 0x14);
    return 0;
}
}
