// CRI MPEG-PS demux header parsers and the packet loop (.text 0x801B0984..0x801B1878):
// fn_801B0984 = PES packet header, fn_801B1114 = system header (0x1BB),
// fn_801B146C = pack header (0x1BA), fn_801B16C0 = dispatch loop over the buffer.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// The retail code keeps a 64-bit window in registers; here the same fields are
// read with a plain MSB-first bit reader over the byte stream, which gives the
// same values. Bit 0 of each reader is the byte after the start code (or the
// stream id for the PES parser).

extern "C" {
int fn_801B1880(const unsigned char* p);
int fn_801B1DEC(void* ctx);
int fn_801B1ED0(void* ctx, int code);
}

struct Bits {
    const unsigned char* p;
    unsigned pos;
};

static unsigned getBits(Bits* b, int n) {
    unsigned v = 0;
    while (n--) {
        v = (v << 1) | ((b->p[b->pos >> 3] >> (7 - (b->pos & 7))) & 1);
        b->pos++;
    }
    return v;
}

static unsigned peekBits(const Bits* b, int n) {
    Bits t = *b;
    return getBits(&t, n);
}

// 33-bit timestamp as stored: top 3 bits, marker, 15, marker, 15, marker.
// Packed to the 32-bit form (top3 << 28 | mid15 << 13 | low15 >> 2).
static int readTs(Bits* b) {
    unsigned hi = getBits(b, 3);
    getBits(b, 1);
    unsigned mid = getBits(b, 15);
    getBits(b, 1);
    unsigned lo = getBits(b, 15);
    getBits(b, 1);
    return (int)((hi << 28) | (mid << 13) | (lo >> 2));
}

extern "C" {

// PES packet header. p points at the start code; the stream id is at p+3.
// out: [0] id, [1] class, [2] number, [3] length (mode 2) or 32 bits, [4] STD size,
// [5] PTS, [6] DTS (-1 if absent), [7] remaining payload.
void fn_801B0984(int* out, const unsigned char* p, int* outlen, int mode) {
    Bits b = {p + 3, 0};
    unsigned id = getBits(&b, 8);
    int type, num;
    if (id >= 0xE0 && id <= 0xEF) {
        type = 1;
        num = id - 0xE0;
    } else if (id >= 0xC0 && id <= 0xDF) {
        type = 0;
        num = id - 0xC0;
    } else if (id == 0xBD) {
        type = 2;
        num = 1;
    } else if (id == 0xBF) {
        type = 2;
        num = 2;
    } else if (id == 0xBE) {
        type = 3;
        num = 0;
    } else {
        type = 4;
        num = 0;
    }
    out[0] = (int)id;
    out[1] = type;
    out[2] = num;

    int hdr;
    if (mode == 2) {
        out[3] = (int)getBits(&b, 16);
        hdr = 6;
    } else {
        out[3] = (int)getBits(&b, 32);
        hdr = 8;
    }

    if (id != 0xBF && id != 0xBE) {
        while (peekBits(&b, 8) == 0xFF) {
            getBits(&b, 8);
        }
        if (peekBits(&b, 2) == 1) {
            getBits(&b, 2);
            unsigned scale = getBits(&b, 1);
            unsigned size = getBits(&b, 13);
            out[4] = (int)(scale ? size << 10 : size << 7);
        }
        unsigned f4 = peekBits(&b, 4);
        if (f4 == 2) {
            getBits(&b, 4);
            out[5] = readTs(&b);
            out[6] = -1;
        } else if (f4 == 3) {
            getBits(&b, 4);
            out[5] = readTs(&b);
            getBits(&b, 4);
            out[6] = readTs(&b);
        } else {
            getBits(&b, 8);
            out[5] = -1;
            out[6] = -1;
        }
    }

    *outlen = 3 + (int)((b.pos + 7) / 8);
    out[7] = out[3] + hdr - *outlen;
}

// System header (0x1BB). p points at the start code.
void fn_801B1114(int* out, const unsigned char* p, int* outlen) {
    Bits b = {p + 4, 0};
    out[0] = (int)getBits(&b, 16);
    getBits(&b, 1);
    out[1] = (int)getBits(&b, 22);
    getBits(&b, 1);
    out[2] = (int)getBits(&b, 6);
    out[4] = (int)getBits(&b, 1);
    out[5] = (int)getBits(&b, 1);
    out[6] = (int)getBits(&b, 1);
    out[7] = (int)getBits(&b, 1);
    getBits(&b, 1);
    out[3] = (int)getBits(&b, 5);
    getBits(&b, 8);
    while (peekBits(&b, 1) == 1) {
        getBits(&b, 24);
    }
    *outlen = 4 + (int)((b.pos + 7) / 8);
    // a zero byte before a PES start code is padding: count it too
    if (fn_801B1880(p + *outlen) == 0 && fn_801B1880(p + *outlen + 1) == 0x40000) {
        (*outlen)++;
    }
}

// Pack header (0x1BA), always 12 bytes. out[0] = 1 when the first two bits are 00.
void fn_801B146C(int* out, const unsigned char* p, int* outlen) {
    Bits b = {p + 4, 0};
    out[0] = peekBits(&b, 2) == 0;
    getBits(&b, 4);
    out[1] = (int)readTs(&b);
    getBits(&b, 1);
    out[2] = (int)getBits(&b, 22);
    *outlen = 12;
}

// Walks the buffer at p (remaining bytes) over consecutive packets.
// consumedOut accumulates the bytes parsed, flagsOut the class bits seen.
int fn_801B16C0(char* ctx, const unsigned char* p, int remaining, int* consumedOut, int* flagsOut) {
    int* w = (int*)ctx;
    *consumedOut = 0;
    *flagsOut = 0;
    if (fn_801B1DEC(ctx)) {
        return fn_801B1ED0(0, (int)0xFF020301);
    }
    while (remaining >= 4) {
        int local = 0;
        int keepGoing = 0;
        int cls = fn_801B1880(p);
        if (cls == 0x40000) {
            fn_801B0984((int*)(ctx + 0xA0), p, &local, w[4]);
        } else if (cls == 0x20000) {
            fn_801B1114((int*)(ctx + 0x20), p, &local);
            keepGoing = 1;
        } else if (cls == 0x10000) {
            fn_801B146C((int*)(ctx + 0x14), p, &local);
            keepGoing = 1;
        }
        *flagsOut |= cls;
        *consumedOut += local;
        p += local;
        remaining -= local;
        if (!keepGoing) {
            break;
        }
    }
    if (*flagsOut & 0x20000) {
        int idx = w[10] ? 0 : (w[11] ? 1 : 2);
        int* dst = (int*)(ctx + 0x40 + idx * 32);
        const int* src = w + 8;
        for (int k = 0; k < 8; k++) {
            dst[k] = src[k];
        }
    }
    return 0;
}

}
