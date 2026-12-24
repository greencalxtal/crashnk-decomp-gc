// CRI ADX: decoder slot state changes (.text 0x801A5270..0x801A5348).
// Flags: cflags_engine in configure.py (GC/2.7).

#pragma optimize_for_size off

// ADX decoder slot (lbl_80264CB4[16], 0x3C bytes each, see cri_801a5350.cpp)
struct AdxDecoder {
    int inUse;              // +0x00
    int index;              // +0x04
    int zero8;              // +0x08
    int state;              // +0x0C: 1 armed, 2 decode, 3 done, 0 free
    int result;             // +0x10
    int channels;           // +0x14: 1 mono, 2 stereo
    const signed char* in;  // +0x18
    int nblk;               // +0x1C
    short* outL;            // +0x20
    short* outR;            // +0x24
    short hist[4];          // +0x28: histL[2] then histR[2]
    short c1;               // +0x30
    short c2;               // +0x32
    short key[3];           // +0x34: key, mult (+0x36), add (+0x38)
};

extern "C" {
void* memset(void*, int, unsigned long);

// done -> free
void fn_801A5270(AdxDecoder* p) {
    if (p->state != 3)
        return;
    p->state = 0;
}

// free slot: reset state and history
void fn_801A5288(AdxDecoder* p) {
    p->state = 0;
    memset(p->hist, 0, 8);
}

// idle -> armed with a zero result
void fn_801A52BC(AdxDecoder* p) {
    if (p->state != 0)
        return;
    p->result = 0;
    p->state = 1;
}

// stereo job setup; returns 1 when the slot was free
int fn_801A52DC(AdxDecoder* p, const signed char* in, int nblk, short* outL, short* outR) {
    if (p->state == 0) {
        p->channels = 2;
        p->in = in;
        p->nblk = nblk;
        p->outL = outL;
        p->outR = outR;
        return 1;
    }
    return 0;
}

// mono job setup; returns 1 when the slot was free
int fn_801A5310(AdxDecoder* p, const signed char* in, int nblk, short* outL) {
    if (p->state == 0) {
        p->channels = 1;
        p->in = in;
        p->nblk = nblk;
        p->outL = outL;
        p->outR = 0;
        return 1;
    }
    return 0;
}
}
