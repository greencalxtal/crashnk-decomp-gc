// CRI ADX: scrambled ADPCM block decoders and ADXF init/finish
// (.text 0x801A60C0..0x801A6910). Flags: cflags_engine in configure.py (GC/2.7).
//
// An ADX block is a 16-bit scale followed by 16 bytes of 4-bit samples (18
// bytes); stereo data alternates left and right blocks. The scale is XORed
// with a linear congruential key.

extern "C" {
extern int lbl_80261720;       // nonzero: downmix stereo to mono
extern int lbl_801E98A0[16];   // signed value of a low nibble
extern char lbl_801E9910[];    // version string pointer
// ADXF globals
struct AdxfWork {
    int initCount;            // +0x000
    int ptnwPtid;             // +0x004
    int ptnwHn;               // +0x008
    int ptnwResult;           // +0x00C
    int historyNo;            // +0x010
    char historyCount[0x20];  // +0x014
    char history[0x100];      // +0x034
    int ocbi;                 // +0x134
    char partitions[0x400];   // +0x138
    char files[0x440];        // +0x538 16 file handles
};
extern AdxfWork lbl_8026CD28;

void* memset(void* dst, int val, unsigned long n);
void fn_801A6E00(void);
}

// the scale is big-endian in the stream
static inline short adxScale(const signed char* p) {
#ifdef __MWERKS__
    return *(const short*)p;
#else
    return (short)(((unsigned char)p[0] << 8) | (unsigned char)p[1]);
#endif
}

static inline int clip16(int v) {
    if (v > 0x7FFF || v < -0x8000) {
        if (v < -0x8000)
            v = -0x8000;
        else if (v > 0x7FFF)
            v = 0x7FFF;
    }
    return v;
}

// descramble a scale and advance the key
static inline int adxKey(short scale, short* key, short mult, short add) {
    short k = *key;
    short s = (short)(((scale ^ k) & 0x1FFF) + 1);
    *key = (short)(k * mult + add);
    *key &= 0x7FFF;
    return s;
}

extern "C" {

// returns the number of blocks decoded (stops at the end marker)
int fn_801A6124(const signed char* in, int nblk, short* outL, short* histL, short* outR,
                short* histR, short c1, short c2, short* key, short mult, short add) {
    int h1l = histL[0];
    int h2l = histL[1];
    int h1r = histR[0];
    int h2r = histR[1];
    for (int i = 0; i < nblk / 2; i++) {
        short raw = adxScale(in);
        if (raw & 0x8000) return i * 2;
        int scaleL = adxKey(raw, key, mult, add);
        raw = adxScale(in + 18);
        if (raw & 0x8000) return i * 2;
        int scaleR = adxKey(raw, key, mult, add);
        in += 2;
        for (int j = 0; j < 16; j++) {
            int bl = in[0];
            int br = in[18];
            in++;
            h2l = clip16((bl >> 4) * scaleL + ((c1 * h1l + c2 * h2l) >> 12));
            int sr = clip16((br >> 4) * scaleR + ((c1 * h1r + c2 * h2r) >> 12));
            outL[0] = h2l;
            outR[0] = sr;
            h1l = clip16(lbl_801E98A0[bl & 0xF] * scaleL + ((c1 * h2l + c2 * h1l) >> 12));
            h1r = clip16(lbl_801E98A0[br & 0xF] * scaleR + ((c1 * sr + c2 * h1r) >> 12));
            outL[1] = h1l;
            h2r = sr;
            outL += 2;
            outR[1] = h1r;
            outR += 2;
        }
        in += 18;
    }
    histL[0] = h1l;
    histL[1] = h2l;
    histR[0] = h1r;
    histR[1] = h2r;
    return nblk;
}

// same, both channels mixed to (L + R) * 0.7
int fn_801A6384(const signed char* in, int nblk, short* outL, short* histL, short* outR,
                short* histR, short c1, short c2, short* key, short mult, short add) {
    int h1l = histL[0];
    int h2l = histL[1];
    int h1r = histR[0];
    int h2r = histR[1];
    for (int i = 0; i < nblk / 2; i++) {
        short raw = adxScale(in);
        if (raw & 0x8000) return i * 2;
        int scaleL = adxKey(raw, key, mult, add);
        raw = adxScale(in + 18);
        if (raw & 0x8000) return i * 2;
        int scaleR = adxKey(raw, key, mult, add);
        in += 2;
        for (int j = 0; j < 16; j++) {
            int bl = in[0];
            int br = in[18];
            in++;
            h2l = clip16((bl >> 4) * scaleL + ((c1 * h1l + c2 * h2l) >> 12));
            int sr = clip16((br >> 4) * scaleR + ((c1 * h1r + c2 * h2r) >> 12));
            h2r = sr;
            int mix = clip16((h2l + sr) * 7 / 10);
            outR[0] = mix;
            outL[0] = mix;
            h1l = clip16(lbl_801E98A0[bl & 0xF] * scaleL + ((c1 * h2l + c2 * h1l) >> 12));
            h1r = clip16(lbl_801E98A0[br & 0xF] * scaleR + ((c1 * h2r + c2 * h1r) >> 12));
            mix = clip16((h1l + h1r) * 7 / 10);
            outR[1] = mix;
            outR += 2;
            outL[1] = mix;
            outL += 2;
        }
        in += 18;
    }
    histL[0] = h1l;
    histL[1] = h2l;
    histR[0] = h1r;
    histR[1] = h2r;
    return nblk;
}

int fn_801A60C0(const signed char* in, int nblk, short* outL, short* histL, short* outR,
                short* histR, short c1, short c2, short* key, short mult, short add) {
    if (lbl_80261720 == 0)
        return fn_801A6124(in, nblk, outL, histL, outR, histR, c1, c2, key, mult, add);
    return fn_801A6384(in, nblk, outL, histL, outR, histR, c1, c2, key, mult, add);
}

// mono
int fn_801A6674(const signed char* in, int nblk, short* out, short* hist, short c1, short c2,
                short* key, short mult, short add) {
    int h1 = hist[0];
    int h2 = hist[1];
    for (int i = 0; i < nblk; i++) {
        short raw = adxScale(in);
        if (raw & 0x8000) return i;
        int scale = adxKey(raw, key, mult, add);
        in += 2;
        for (int j = 0; j < 16; j++) {
            int b = *in++;
            h2 = clip16((b >> 4) * scale + ((c1 * h1 + c2 * h2) >> 12));
            out[0] = h2;
            h1 = clip16(lbl_801E98A0[b & 0xF] * scale + ((c1 * h2 + c2 * h1) >> 12));
            out[1] = h1;
            out += 2;
        }
    }
    hist[0] = h1;
    hist[1] = h2;
    return nblk;
}

void fn_801A67C8(void) {
    AdxfWork* w = &lbl_8026CD28;
    if (--w->initCount == 0) {
        fn_801A6E00();
        w->ptnwPtid = -1;
        w->ptnwHn = 0;
        w->ptnwResult = 0;
        w->ocbi = 0;
        w->historyNo = 0;
        memset(w->historyCount, 0, sizeof(w->historyCount));
        memset(w->history, 0xFF, sizeof(w->history));
        memset(w->partitions, 0, sizeof(w->partitions));
        memset(w->files, 0, sizeof(w->files));
    }
}

void fn_801A6864(void) {
    AdxfWork* w = &lbl_8026CD28;
    *(volatile int*)lbl_801E9910;  // keeps the version string linked
    if (w->initCount == 0) {
        memset(w->files, 0, sizeof(w->files));
        memset(w->partitions, 0, sizeof(w->partitions));
        memset(w->history, 0xFF, sizeof(w->history));
        memset(w->historyCount, 0, sizeof(w->historyCount));
        w->historyNo = 0;
        w->ocbi = 0;
        w->ptnwResult = 0;
        w->ptnwHn = 0;
        w->ptnwPtid = -1;
    }
    w->initCount++;
}
}
