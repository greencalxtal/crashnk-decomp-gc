// CRI ADX: decoder step and the ADXT trap setup (.text 0x801A50C8..0x801A5268).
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

// ADXT trap object: handle at +0x4, diff stored at +0x90
struct AdxtObj {
    int pad0;
    void* handle;           // +0x4
    char pad1[0x88];
    int diff;               // +0x90
};

extern "C" {
extern int lbl_80264CB0;    // set when a stereo block decodes to an odd positive result
extern AdxDecoder lbl_80264CB4[16];

int fn_801A6674(const signed char* in, int nblk, short* out, short* hist, short c1, short c2,
                short* key, short mult, short add);
int fn_801A60C0(const signed char* in, int nblk, short* outL, short* histL, short* outR,
                short* histR, short c1, short c2, short* key, short mult, short add);

extern void adxt_trap_entry(AdxtObj* p);
int fn_8019865C(void* h);
int fn_80198628(void* h);
int fn_80198604(void* h);
void fn_801984E4(void* h);
void fn_80198784(void* h, int v);
void fn_8019878C(void* h, int v);
void fn_8019877C(void* h, int v);
void fn_801987A0(void* h, int v);
void fn_80198794(void* h, void (*trap)(AdxtObj*), void* ctx);

// trap setup: caches four values from the handle and arms the trap
void fn_801A50C8(AdxtObj* p) {
    void* h = p->handle;
    int a = fn_8019865C(h);
    int b = fn_80198628(h);
    int c = fn_80198604(h);
    fn_801984E4(h);
    fn_80198784(h, 0);
    p->diff = c - a;
    fn_8019878C(h, p->diff);   // retail leaves the diff in r4 for this call
    fn_8019877C(h, b);
    fn_801987A0(h, a);
    fn_80198794(h, adxt_trap_entry, p);
}

// one decode step for a slot; a stereo block whose result is positive and odd sets a flag
void fn_801A5170(AdxDecoder* p) {
    if (p->state == 1)
        p->state = 2;
    if (p->state == 2) {
        if (p->channels == 1) {
            p->result = fn_801A6674(p->in, p->nblk, p->outL, &p->hist[0], p->c1, p->c2,
                                    &p->key[0], p->key[1], p->key[2]);
        } else {
            p->result = fn_801A60C0(p->in, p->nblk, p->outL, &p->hist[0], p->outR, &p->hist[2],
                                    p->c1, p->c2, &p->key[0], p->key[1], p->key[2]);
            unsigned sign = (unsigned)p->result >> 31;
            int low = p->result & 1;
            int v = (low ^ (int)sign) - (int)sign;
            if (v == 1)
                lbl_80264CB0 = 1;
        }
        p->state = 3;
    }
}
}
