// cri unit .text 0x8019DB70-0x8019DDC8
// ADX header field readers. Negative result: data too short or not an ADX header.

#pragma optimize_for_size off

extern "C" {
int fn_8019DC40(unsigned char* data, int len, unsigned char* version, unsigned char* flags);
}

static inline int checkAdx(unsigned char* data, int len, int need, int hdr) {
    if (len < need) {
        return -1;
    }
    if (*(unsigned short*)data != 0x8000) {
        return -2;
    }
    if (*(short*)(data + 2) < hdr) {
        return -1;
    }
    return 0;
}

static inline int readVersion(unsigned char* data, int len, unsigned char* version) {
    int r = checkAdx(data, len, 0x14, 0x10);
    if (r == 0) {
        *version = data[0x12];
    }
    return r;
}

extern "C" {
int fn_8019DB70(unsigned char* data, int len, short* a, short* b) {
    unsigned char version;
    if (readVersion(data, len, &version) != 0) {
        return -1;
    }
    if (version >= 4) {
        int r = checkAdx(data, len, 0x20, 0x1C);
        if (r != 0) {
            return r;
        }
        a[0] = *(short*)(data + 0x18);
        b[0] = *(short*)(data + 0x1A);
        a[1] = *(short*)(data + 0x1C);
        b[1] = *(short*)(data + 0x1E);
    } else {
        a[0] = b[0] = a[1] = b[1] = 0;
    }
    return 0;
}

int fn_8019DC40(unsigned char* data, int len, unsigned char* version, unsigned char* flags) {
    if (len < 0x14) {
        return -1;
    }
    if (*(unsigned short*)data != 0x8000) {
        return -2;
    }
    if (*(short*)(data + 2) < 0x10) {
        return -1;
    }
    *version = data[0x12];
    *flags = data[0x13];
    return 0;
}

int fn_8019DC90(unsigned char* data, int len, short* out) {
    if (len < 0x12) {
        return -1;
    }
    if (*(unsigned short*)data != 0x8000) {
        return -2;
    }
    if (*(short*)(data + 2) < 0xE) {
        return -1;
    }
    *out = *(unsigned short*)(data + 0x10);
    return 0;
}

int fn_8019DCD8(unsigned char* data, int len, short* hdrSize, signed char* type, signed char* bits,
                signed char* blk, signed char* ch, int* rate, int* total, int* spb) {
    if (len < 0x10) {
        return -1;
    }
    if ((unsigned short)(data[0] << 8 | data[1]) != 0x8000) {
        return -2;
    }
    *hdrSize = (data[2] << 8 | data[3]) + 4;
    *type = data[4];
    *blk = data[5];
    *bits = data[6];
    *ch = data[7];
    *rate = data[8] << 24 | data[9] << 16 | data[10] << 8 | data[11];
    *total = data[12] << 24 | data[13] << 16 | data[14] << 8 | data[15];
    if (*bits == 0) {
        *spb = 0;
    } else {
        *spb = (*blk - 2) * 8 / *bits;
    }
    return 0;
}
}
