// CRI SFX (ADX audio output over AX): per-channel handle, ARAM streaming
// server and lifecycle (.text 0x801ACE04..0x801AE39C).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
// lbl_80277FBC is 16 channels of 0xE8 bytes. A channel moves data from two
// stream joints (source and ring) through ARAM into AX voices.
#include "dolphin/types.h"

typedef s8 schar;

struct SJCK {
    char* data;
    s32 len;
};

// CRI stream joint; the vtable pointer is the first word.
struct SJ {
    void** vtbl;
};

struct AXPBADDR {
    u16 loopFlag, format;
    u16 loopAddressHi, loopAddressLo;
    u16 endAddressHi, endAddressLo;
    u16 currentAddressHi, currentAddressLo;
};

struct AXPBSRC {
    u16 ratioHi, ratioLo;
    u16 currentAddressFrac;
    u16 last_samples[4];
};

struct ARQRequest {
    void* next;
    u32 owner;
    u32 pad[6];
};

struct Channel {
    schar used;        // 0x00
    u8 flags;          // 0x01: 1 = transfer on, 2 = playing
    schar nch;         // 0x02
    schar nvoice;      // 0x03
    s32 pos;           // 0x04
    void* voice[2];    // 0x08
    void* adx[2];      // 0x10
    s32 addr[2];       // 0x18
    s32 size;          // 0x20
    s32 rate;          // 0x24
    u32 aram[2];       // 0x28
    SJ* sji[2];        // 0x30
    SJ* sjo[2];        // 0x38
    SJCK ckIn[2];      // 0x40
    SJCK ckOut[2];     // 0x50
    s32 busyIn[2];     // 0x60
    s32 sizeIn;        // 0x68
    s32 totalIn;       // 0x6C
    s32 busyOut[2];    // 0x70
    s32 sizeOut;       // 0x78
    s32 totalOut;      // 0x7C
    s32 x80;           // 0x80
    s32 vol;           // 0x84
    s32 pan[2];        // 0x88
    s32 span;          // 0x90
    s32 auxA;          // 0x94
    s32 auxB;          // 0x98
    s32 fader;         // 0x9C
    s16 fmt;           // 0xA0
    s16 srcTypeSet;    // 0xA2
    u32 srcType;       // 0xA4
    ARQRequest arq[2]; // 0xA8
};

extern "C" {
void* AXAcquireVoice(u32 priority, void (*callback)(void*), u32 userContext);
void AXFreeVoice(void* voice);
void AXSetVoiceAddr(void* p, AXPBADDR* addr);
void AXSetVoiceSrc(void* p, AXPBSRC* src);
void AXSetVoiceSrcType(void* p, u32 type);
void AXSetVoiceState(void* p, u16 state);
void DCFlushRange(void* addr, u32 nBytes);
void ARQPostRequest(ARQRequest* req, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                    void (*callback)(ARQRequest*));
void MIXInitChannel(void* axvpb, u32 mode, int input, int auxA, int auxB, int pan, int span, int fader);
void MIXReleaseChannel(void* voice);
void MIXSetInput(void* p, int dB);
void MIXSetPan(void* p, int pan);

SJ* fn_801AAE04(void* buf, int size, int xsize);
void fn_801AB328(SJCK* src, int n, SJCK* dst, SJCK* rest);
void fn_801ACD38(const char* msg);
void fn_801ACDA4(void);
void fn_801ACDC4(void);
void* fn_801AE648(void);
void* fn_801AE604(char* p);
s32 fn_801AE61C(void* p);
void fn_801AE634(void** p);
void fn_801AE39C(void* voice);

void fn_801AD46C(ARQRequest* req);
void fn_801AD538(ARQRequest* req);
void fn_801AD614(Channel* h);
void fn_801AD840(Channel* h, int sw);
void fn_801AD9E0(Channel* h, int sw);

extern Channel lbl_80277FBC[16];
extern char lbl_801EB2C8[]; // error strings
extern char lbl_801EB308[];
extern s32 lbl_8022D748; // default SRC type
extern s32 lbl_8022D74C[31]; // pan table, index pan + 15
extern void* lbl_80276EEC; // silence buffer
extern s32 lbl_80276EF0;   // default output format
extern s32 lbl_80276EF8;   // position history index
extern s32 lbl_80276EFC[32];
}

static inline void sjReset(SJ* sj) {
    ((void (*)(SJ*))sj->vtbl[5])(sj);
}
static inline void sjGetChunk(SJ* sj, int line, int max, SJCK* ck) {
    ((void (*)(SJ*, int, int, SJCK*))sj->vtbl[6])(sj, line, max, ck);
}
static inline void sjUngetChunk(SJ* sj, int line, SJCK* ck) {
    ((void (*)(SJ*, int, SJCK*))sj->vtbl[7])(sj, line, ck);
}
static inline void sjPutChunk(SJ* sj, int line, SJCK* ck) {
    ((void (*)(SJ*, int, SJCK*))sj->vtbl[8])(sj, line, ck);
}
static inline int sjGetNumData(SJ* sj, int line) {
    return ((int (*)(SJ*, int))sj->vtbl[9])(sj, line);
}

static inline int getPlaySw(Channel* h) {
    if (h == 0) {
        return -1;
    }
    return (h->flags >> 1) & 1;
}
static inline int getTransSw(Channel* h) {
    if (h == 0) {
        return -1;
    }
    return h->flags & 1;
}

static inline void setNumBits(Channel* h, int v) {
    if (h != 0) {
        h->x80 = v;
    }
}

static inline void setSrcType(Channel* h, u32 type) {
    if (h != 0) {
        h->srcType = type;
        h->srcTypeSet = 1;
    }
}

static inline void setPan(Channel* h, int ch, int pan) {
    if (h != 0 && ch < h->nch) {
        int v = pan < 15 ? pan : 15;
        v = v > -15 ? v : -15;
        if (v != h->pan[ch]) {
            h->pan[ch] = v;
            fn_801ACDC4();
            if (h->voice[ch] != 0) {
                MIXSetPan(h->voice[ch], lbl_8022D74C[v + 15]);
            }
            fn_801ACDA4();
        }
    }
}

static inline void setRate(Channel* h, int rate) {
    if (h == 0) {
        return;
    }
    int adj = (rate + 1) * 1124 / 1125;
    h->rate = rate;
    u16 hi = rate / 32000;
    u16 lo = (rate << 8) / 125;
    for (int i = 0; i < h->nch; i++) {
        fn_801ACDC4();
        if (h->voice[i] != 0) {
            AXPBSRC src;
            if (h->fmt == 1) {
                if (rate == 32000 && h->srcTypeSet == 0) {
                    setSrcType(h, 0);
                }
                src.ratioHi = (u32)adj / 32000;
                src.ratioLo = ((u32)adj << 8) / 125;
            } else {
                src.ratioHi = hi;
                src.ratioLo = lo;
            }
            src.currentAddressFrac = 0;
            src.last_samples[0] = 0;
            src.last_samples[1] = 0;
            src.last_samples[2] = 0;
            src.last_samples[3] = 0;
            AXSetVoiceSrcType(h->voice[i], h->srcType);
            AXSetVoiceSrc(h->voice[i], &src);
        }
        fn_801ACDA4();
    }
}

static inline void destroy(Channel* h) {
    if (h == 0) {
        return;
    }
    fn_801AD840(h, 0);
    fn_801AD9E0(h, 0);
    for (int i = 0; i < h->nch; i++) {
        SJ* sj = h->sjo[i];
        if (sj != 0) {
            ((void (*)(SJ*))sj->vtbl[3])(sj);
        }
        if (h->adx[i] != 0) {
            fn_801AE634((void**)h->adx[i]);
        }
        fn_801ACDC4();
        if (h->voice[i] != 0) {
            MIXReleaseChannel(h->voice[i]);
            AXFreeVoice(h->voice[i]);
        }
        fn_801ACDA4();
    }
    memset(h, 0, sizeof(Channel));
}

extern "C" {

void fn_801ACE04(Channel* h, int v) {
    setNumBits(h, v);
}

void fn_801ACE14(Channel* h, int ch, int pan) {
    setPan(h, ch, pan);
}

void fn_801ACEC8(Channel* h, int vol) {
    if (h != 0) {
        int v = vol < 0 ? vol : 0;
        v = v > -999 ? v : -999;
        if (v != h->vol) {
            h->vol = v;
            for (int i = 0; i < h->nch; i++) {
                fn_801ACDC4();
                if (h->voice[i] != 0) {
                    MIXSetInput(h->voice[i], v);
                }
                fn_801ACDA4();
            }
        }
    }
}

void fn_801ACF74(Channel* h, int rate) {
    setRate(h, rate);
}

void fn_801AD0C8(Channel* h, int n) {
    if (h != 0) {
        h->nvoice = n;
    }
}

// Server: run every channel in use.
void fn_801AD134(Channel* h);
void fn_801AD0D8(void) {
    for (u32 i = 0; i < 16; i++) {
        if (lbl_80277FBC[i].used == 1) {
            fn_801AD134(&lbl_80277FBC[i]);
        }
    }
}

void fn_801AD134(Channel* h) {
    if (h == 0) {
        return;
    }
    if (getPlaySw(h) == 1) {
        fn_801AD614(h);
    }
    if (getTransSw(h) == 1) {
        for (int i = 0; i < h->nvoice; i++) {
            if (h->voice[i] != 0 && h->busyIn[i] == 0) {
                SJCK ckOut;
                SJCK ckIn;
                SJCK restOut;
                SJCK restIn;
                sjGetChunk(h->sjo[i], 0, 0x2000, &ckOut);
                sjGetChunk(h->sji[i], 1, ckOut.len, &ckIn);
                int n = (ckIn.len < ckOut.len ? ckIn.len : ckOut.len) / 32 * 32;
                fn_801AB328(&ckOut, n, &ckOut, &restOut);
                sjUngetChunk(h->sjo[i], 0, &restOut);
                fn_801AB328(&ckIn, n, &ckIn, &restIn);
                sjUngetChunk(h->sji[i], 1, &restIn);
                if (n == 0) {
                    return;
                }
                while (ckIn.len != ckOut.len) {
                }
                h->ckIn[i] = ckIn;
                h->ckOut[i] = ckOut;
                h->sizeIn = (u32)n >> 1;
                DCFlushRange(h->ckIn[i].data, h->ckIn[i].len);
                h->busyIn[i] = 1;
                ARQPostRequest(&h->arq[i], h->aram[i], 0, 1, (u32)ckIn.data, (u32)ckOut.data, n, fn_801AD538);
            }
        }
    } else if (getPlaySw(h) == 1 && h->totalOut < h->size) {
        // Source stopped: feed silence until the ring is covered.
        for (int i = 0; i < h->nvoice; i++) {
            if (h->busyOut[i] == 0) {
                SJCK ck;
                SJCK rest;
                sjGetChunk(h->sjo[i], 0, 0x2000, &ck);
                int n = ck.len / 32 * 32;
                fn_801AB328(&ck, n, &ck, &rest);
                sjUngetChunk(h->sjo[i], 0, &rest);
                if (n == 0) {
                    return;
                }
                h->ckOut[i] = ck;
                h->sizeOut = (u32)n >> 1;
                DCFlushRange(lbl_80276EEC, 0x1000);
                h->busyOut[i] = 1;
                ARQPostRequest(&h->arq[i], h->aram[i], 0, 1, (u32)lbl_80276EEC, (u32)ck.data, n, fn_801AD46C);
            }
        }
    }
}

// ARQ completion for a silence transfer. The owner is 0x80000000 | (handle * 2 + voice).
void fn_801AD46C(ARQRequest* req) {
    int x = req->owner & 0x7FFFFFFF;
    Channel* h = &lbl_80277FBC[x / 2];
    int k = x % 2;
    if (h->busyOut[k] == 1) {
        sjPutChunk(h->sjo[k], 1, &h->ckOut[k]);
        h->busyOut[k] = 0;
        if (k == h->nvoice - 1) {
            h->totalOut += h->sizeOut;
        }
    }
}

// ARQ completion for a data transfer.
void fn_801AD538(ARQRequest* req) {
    int x = req->owner & 0x7FFFFFFF;
    Channel* h = &lbl_80277FBC[x / 2];
    int k = x % 2;
    if (h->busyIn[k] == 1) {
        sjPutChunk(h->sji[k], 0, &h->ckIn[k]);
        sjPutChunk(h->sjo[k], 1, &h->ckOut[k]);
        h->busyIn[k] = 0;
        if (k == h->nvoice - 1) {
            h->totalIn += h->sizeIn;
        }
    }
}

// Release the ring space the voices have already played.
void fn_801AD614(Channel* h) {
    s32 last = h->pos;
    char* voice = (char*)h->voice[h->nvoice - 1];
    if (voice == 0) {
        return;
    }
    // AXVPB pb.addr.currentAddressHi/Lo
    u16* cur = (u16*)(voice + 0x1B2);
    s32 pos = (s32)(((u32)cur[0] << 16) | cur[1]) - h->addr[h->nvoice - 1];
    lbl_80276EFC[lbl_80276EF8] = pos;
    if (++lbl_80276EF8 == 32) {
        lbl_80276EF8 = 0;
    }
    while (pos < 0 || pos > h->size) {
    }
    s32 n; // retail leaves r31 as is only on paths that set it below
    if (last == -1) {
        if (pos == 0) {
            n = 0;
        } else {
            h->pos = 0;
            last = 0;
        }
    }
    if (last != -1) {
        if (pos > last) {
            n = pos - last;
        } else {
            n = 0x1000 - (last - pos);
        }
    }
    n = n / 2048 * 2048;
    if (n > 0) {
        for (int i = 0; i < h->nvoice; i++) {
            SJCK ck;
            sjGetChunk(h->sjo[i], 1, n << 1, &ck);
            sjPutChunk(h->sjo[i], 0, &ck);
        }
        h->pos += n;
        if (h->pos >= 0x1000) {
            h->pos -= 0x1000;
        }
    }
}

int fn_801AD78C(Channel* h) {
    if (h == 0) {
        return -1;
    }
    return (u32)sjGetNumData(h->sjo[h->nvoice - 1], 0) >> 1;
}

int fn_801AD7E4(Channel* h) {
    if (h == 0) {
        return -1;
    }
    return 0x1000 - ((u32)sjGetNumData(h->sjo[h->nvoice - 1], 0) >> 1);
}

// Start or stop the voices.
void fn_801AD840(Channel* h, int sw) {
    if (h == 0 || sw == getPlaySw(h)) {
        return;
    }
    fn_801ACDC4();
    if (sw == 1) {
        h->pos = -1;
        for (int i = 0; i < h->nvoice; i++) {
            if (h->voice[i] != 0) {
                AXPBADDR a;
                s32 start = h->addr[i];
                s32 end = start + h->size - 1;
                a.loopFlag = 1;
                a.format = 0xA;
                a.loopAddressHi = start >> 16;
                a.loopAddressLo = start;
                a.endAddressHi = end >> 16;
                a.endAddressLo = end;
                a.currentAddressHi = start >> 16;
                a.currentAddressLo = start;
                AXSetVoiceAddr(h->voice[i], &a);
                AXSetVoiceState(h->voice[i], 1);
            }
        }
        h->flags |= 2;
    } else if (sw == 0) {
        for (int i = 0; i < h->nvoice; i++) {
            if (h->voice[i] != 0) {
                AXSetVoiceState(h->voice[i], 0);
            }
        }
        for (int j = 0; j < h->nch; j++) {
            sjReset(h->sjo[j]);
        }
        h->flags &= 1;
    } else {
        fn_801ACD38(lbl_801EB308);
    }
    fn_801ACDA4();
}

// Start or stop the data transfer.
void fn_801AD9E0(Channel* h, int sw) {
    if (h == 0 || sw == getTransSw(h)) {
        return;
    }
    if (sw == 1) {
        fn_801ACDC4();
        for (int i = 0; i < h->nvoice; i++) {
            sjReset(h->sjo[i]);
            memset(&h->ckIn[i], 0, sizeof(SJCK));
            memset(&h->ckOut[i], 0, sizeof(SJCK));
            memset(&h->arq[i], 0, sizeof(ARQRequest));
            h->busyIn[i] = 0;
        }
        h->sizeIn = 0;
        h->totalIn = 0;
        h->sizeOut = 0;
        h->totalOut = 0;
        h->pos = -1;
        h->flags |= 1;
        fn_801ACDA4();
    } else if (sw == 0) {
        // Wait for the pending ARQ transfers, cleared by the callbacks.
        for (int i = 0; i < h->nvoice; i++) {
            int t;
            for (t = 0; t < 200; t++) {
                if (*(volatile s32*)&h->busyIn[i] == 0) {
                    break;
                }
                for (int d = 0; d < 100000; d++) {
                }
            }
            if (t == 200) {
                fn_801ACD38(lbl_801EB2C8 + 0x64);
                return;
            }
            for (t = 0; t < 200; t++) {
                if (*(volatile s32*)&h->busyOut[i] == 0) {
                    break;
                }
                for (int d = 0; d < 100000; d++) {
                }
            }
            if (t == 200) {
                fn_801ACD38(lbl_801EB2C8 + 0x9C);
                return;
            }
        }
        h->flags &= 2;
    } else {
        fn_801ACD38(lbl_801EB2C8 + 0xD4);
    }
}

void fn_801ADBE0(Channel* h) {
    destroy(h);
}

// Create a channel playing the nch stream joints in sji.
Channel* fn_801ADCB0(SJ** sji, int nch) {
    if (nch <= 0) {
        fn_801ACD38(lbl_801EB2C8 + 0xF8);
        return 0;
    }
    if (sji == 0) {
        fn_801ACD38(lbl_801EB2C8 + 0x120);
        return 0;
    }
    for (u32 n = 0; n < (u32)nch; n++) {
        if (sji[n] == 0) {
            fn_801ACD38(lbl_801EB2C8 + 0x148);
            return 0;
        }
    }
    u32 id;
    for (id = 0; id < 16; id++) {
        if (!lbl_80277FBC[id].used) {
            break;
        }
    }
    if (id == 16) {
        fn_801ACD38(lbl_801EB2C8 + 0x170);
        return 0;
    }
    Channel* h = &lbl_80277FBC[id];
    h->nvoice = nch;
    h->nch = nch;
    for (u32 k = 0; k < (u32)h->nch; k++) {
        h->sji[k] = sji[k];
    }
    h->vol = 0;
    h->span = 0x7F;
    h->auxA = -999;
    h->auxB = -999;
    h->fader = 0;
    for (u32 j = 0; j < (u32)h->nch; j++) {
        h->aram[j] = (id * 2 + j) | 0x80000000;
        h->adx[j] = fn_801AE648();
        if (h->adx[j] == 0) {
            fn_801ACD38(lbl_801EB2C8 + 0x194);
            destroy(h);
            return 0;
        }
        h->addr[j] = fn_801AE61C(h->adx[j]);
        h->size = (s32)fn_801AE604((char*)h->adx[j]);
        h->sjo[j] = fn_801AAE04((void*)(h->addr[j] << 1), h->size << 1, 0);
        if (h->sjo[j] == 0) {
            fn_801ACD38(lbl_801EB2C8 + 0x1B4);
            destroy(h);
            return 0;
        }
        h->voice[j] = AXAcquireVoice(0x1F, fn_801AE39C, 0);
        if (h->voice[j] == 0) {
            fn_801ACD38(lbl_801EB2C8 + 0x1D0);
            destroy(h);
            return 0;
        }
        fn_801ACDC4();
        if (h->voice[j] != 0) {
            MIXInitChannel(h->voice[j], 3, h->vol, h->auxA, h->auxB, 0x40, h->span, h->fader);
        }
        fn_801ACDA4();
    }
    s32 fmt = lbl_80276EF0;
    if (h != 0) {
        h->fmt = fmt;
    }
    setSrcType(h, lbl_8022D748);
    h->srcTypeSet = 0;
    setRate(h, 48000);
    setNumBits(h, 16);
    if (h->nch == 2) {
        setPan(h, 0, -15);
        setPan(h, 1, 15);
    } else {
        setPan(h, 0, 0);
    }
    h->flags = 0;
    h->used = 1;
    return h;
}

}
