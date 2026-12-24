// cri unit .text 0x801CB650-0x801CC54C
// CRI ADX audio track: create, destroy, clock, stream supply callbacks and server.

#include "cri_adxwork.h"

struct Chunk {
    char* data;
    int len;
};

struct Sj;
struct SjVtbl {
    void* unk0[3];
    void (*destroy)(Sj*);                      // 0x0C
    void* unk10[2];
    void (*getChunk)(Sj*, int, int, Chunk*);   // 0x18
    void (*ungetChunk)(Sj*, int, Chunk*);      // 0x1C
    void (*putChunk)(Sj*, int, Chunk*);        // 0x20
};
struct Sj {
    SjVtbl* vt;
};

extern "C" {
extern AdxParams lbl_8027F968;
extern int lbl_8027F960;
extern int lbl_8027F964;
extern void* lbl_80280C3C[];

void ADXT_Destroy(void* adxt);
void ADXT_Stop(void* adxt);
void* ADXT_Create(int maxnch, void* work, int worksize);
void ADXT_StartSj(void* adxt, void* sj);
void ADXT_Pause(void* adxt, int sw);
int ADXT_GetStat(void* adxt);
int ADXT_GetErrCode(void* adxt);
void ADXT_SetSvrFreq(void* adxt, int freq);
int ADXT_GetNumChan(void* adxt);
int ADXT_GetSfreq(void* adxt);
int ADXT_GetNumSmpl(void* adxt);
int fn_801A2A00(void* adxt, int nch, int n);
int fn_801A2B80(const void* data, int size, int* out);
int fn_801A2BB0(const void* data, int size, int* out);
void fn_801A2FFC(void* adxt, int v);
void fn_801A32D0(void* adxt, int* a, int* b);
void fn_801A5E10(void* adxt, int v);
void* fn_801AAE04(void* buf, int size, int xsize);
void fn_801AB328(const Chunk* src, int n, Chunk* a, Chunk* b);
void fn_801B0964(void* dst, const void* src, int n);
int memcmp(const void* a, const void* b, unsigned long n);
extern char lbl_801EBC90[];
int fn_801CD17C(void* self, int idx, int size);
int fn_801CD504(void* self, int idx, int* out);
void* fn_801CF0A8(void* self);
int fn_801CFBFC(void* self, unsigned code);
int fn_801CCEA4(void* self, int idx);
void fn_801CCEB4(void* self, int idx, int v);
int fn_801CCEC4(void* self, int idx);
void fn_801CCED4(void* self, int idx, int v);
int fn_801CE1EC(void* self, int a, int b);
void fn_801CC624();
void fn_801CC6C8();
void fn_801CC6F0();
void fn_801CC718();
void fn_801CC740();
int fn_801D63E8(void);
int fn_801D862C(void* self, int k);
void fn_801D86CC(void* self, int k, int v);
void fn_801D930C(void* self, void* cb, int v);
int fn_801D933C(void* self, int* o1, int* o2);
void fn_801D98D4(void* self, int a, int b);
int fn_801D98E0(void* self, int b, int* out);
int fn_801D995C(void* self, int b);
void fn_801DAD50(void* s, void* a, void* b, void* c);
void fn_801DB8A0(void* self, int v);
void fn_801DB8A8(void* self, int sw);
void fn_801DB8B0(void* self, int v);
void fn_801DB8C0(void* self, const void* src);
void fn_801DB8D4(void* self, const void* src);
void fn_801DB8E8(void* self, const void* src);
void fn_801DB8FC(void* self, const void* src);
void fn_801DB910(void* self, int v);
void fn_801DB918(void* self);
unsigned long long fn_801DE494(void);
unsigned long long fn_801DE4A8(void);
void fn_801DE4F4(int id);

void fn_801CBD04(void* self, char* data, int size, int* consumed);
void fn_801CBE5C(void* self, char* data, int size, int* consumed);
void fn_801CC0C0(void* self, char* data, int size, int* consumed);
}

extern "C" int fn_801CB650(void* self) {
    AdxWork* w = ADXWORK(self);
    void* adxt = w->adxt;
    Sj* sj = (Sj*)w->sj;
    if (adxt == 0) return 0;
    lbl_8027F968 = w->params;
    if (fn_801D63E8() != 1) {
        ADXT_Destroy(adxt);
    } else {
        ADXT_Stop(ADXWORK(self)->adxt);
        lbl_80280C3C[0x200 / 4] = adxt;
    }
    sj->vt->destroy(sj);
    return 0;
}

// Clock callback: time / scale of the audio being played, never going backwards.
extern "C" int fn_801CB730(void* self, int* time, int* scale) {
    char* clk = (char*)self + 0xF60;
    AdxWork* w = ADXWORK(self);
    void* adxt = w->adxt;
    if (fn_801D933C(self, time, scale) == 0) return 0;
    if (FI(self, 0x48) == 4) {
        lbl_8027F960 = ADXT_GetStat(adxt);
        int n, rate;
        fn_801A32D0(adxt, &n, &rate);
        long long t[2], u[2], out[2];
        t[0] = n;
        t[1] = rate;
        u[0] = fn_801DE4A8();
        u[1] = fn_801DE494();
        fn_801DAD50(clk, t, u, out);
        if (w->time < (int)out[0]) {
            w->time = (int)out[0];
            w->scale = (int)out[1];
        }
    }
    *time = w->time;
    *scale = w->scale;
    return 0;
}

extern "C" int fn_801CB82C(void* self, AdxWork* w) {
    if (lbl_8027F968.w[2] == 0 || lbl_8027F968.w[6] == 0) {
        return fn_801CFBFC(self, 0xFF000C06);
    }
    w->params = lbl_8027F968;
    w->adxt = 0;
    w->sj = 0;
    w->time = -1;
    w->scale = 1;
    w->paused = 0;
    w->discard = 0;
    w->started = 0;
    w->skip = 0;
    w->supply = fn_801CC0C0;
    w->unk40 = 0;
    w->svrFreq = -1;
    w->total = 0;

    char* clk = (char*)self + 0xF60;
    long long a[2], b[2], c[2], d[2];
    a[0] = fn_801D862C(self, 0x3F);
    a[1] = 1000000;
    b[0] = fn_801D862C(self, 0x40);
    b[1] = 1000000;
    c[0] = fn_801D862C(self, 0x41);
    c[1] = 1000000;
    d[0] = fn_801D862C(self, 0x42);
    d[1] = 1000000;
    fn_801DB918(clk);
    fn_801DB910(clk, fn_801D862C(self, 0x48));
    fn_801DB8FC(clk, a);
    fn_801DB8E8(clk, b);
    fn_801DB8D4(clk, c);
    fn_801DB8C0(clk, d);
    fn_801DB8B0(clk, fn_801D862C(self, 0x3E));
    fn_801DE4F4(fn_801D862C(self, 0x3D));
    return 0;
}

static inline void* createAdxt(AdxWork* w) {
    void* adxt;
    if (fn_801D63E8() != 1) {
        adxt = ADXT_Create(w->params.w[3], (void*)w->params.w[6], w->params.w[5]);
    } else {
        adxt = lbl_80280C3C[0x200 / 4];
    }
    if (adxt == 0) return 0;
    fn_801A2FFC(adxt, 0);
    fn_801A5E10(adxt, 1);
    return adxt;
}

extern "C" int fn_801CBA38(void* self) {
    if (fn_801D862C(self, 6) == 0) return 0;
    AdxWork* w = (AdxWork*)((char*)self + 0x280C);
    ADXWORK(self) = w;
    int err = fn_801CB82C(self, w);
    if (err != 0) return err;
    void* adxt = createAdxt(w);
    if (adxt == 0) return fn_801CFBFC(self, 0xFF000C04);
    void* sj = fn_801AAE04((void*)w->params.w[2], w->params.w[0], w->params.w[1]);
    if (sj == 0) return fn_801CFBFC(self, 0xFF000C05);
    w->adxt = adxt;
    w->sj = sj;
    // Audio method table at self+0x28B8, selected through self+0x1C84.
    void** tbl = (void**)((char*)self + 0x28B8);
    FP(self, 0x1C84) = tbl;
    tbl[0] = FP(adxt, 0xC);
    tbl[1] = (void*)fn_801CC740;
    tbl[2] = (void*)fn_801CC718;
    tbl[3] = (void*)fn_801CC6F0;
    tbl[4] = (void*)fn_801CC6C8;
    tbl[5] = (void*)fn_801CC624;
    ADXT_StartSj(adxt, sj);
    AdxWork* cur = ADXWORK(self);
    cur->paused = 1;
    ADXT_Pause(cur->adxt, 1);
    fn_801DB8A8((char*)self + 0xF60, 1);
    fn_801D930C(self, (void*)fn_801CB730, 2);
    fn_801D86CC(self, 0xF, 2);
    return 0;
}

// Supply state 1: skip the leading silent frames (all equal to lbl_801EBC90).
extern "C" void fn_801CBBF0(void* self, char* data, int size, int* consumed) {
    *consumed = 0;
    AdxWork* w = ADXWORK(self);
    if ((int)fn_801CF0A8(self) >= 0x6C) {
        w->supply = fn_801CBD04;
        return;
    }
    int n;
    for (n = 0; n < size - 0x12; n += 0x12) {
        if (memcmp(data, lbl_801EBC90, 0x12) != 0) {
            w->supply = fn_801CBD04;
            break;
        }
        data += 0x12;
    }
    *consumed = n;
    AdxInfo* info = adxInfo(self);
    if (info != 0) {
        w->skip += (n / (info->nch * 0x12)) << 5;
    }
}

// Supply state 2: find the frame alignment of the ADX data.
extern "C" void fn_801CBD04(void* self, char* data, int size, int* consumed) {
    *consumed = 0;
    AdxWork* w = ADXWORK(self);
    if (size < 0x120) return;
    int n;
    int ofs;
    if (fn_801A2BB0(data, size, &ofs) != 0) {
        n = ofs;
    } else if ((int)fn_801CF0A8(self) >= 0x6C) {
        n = 0;
    } else {
        int found = 0;
        char* p;
        char* last = 0;
        char* best = 0;
        char* end = data + size;
        for (p = data; p < data + 0x24; p += 2) {
            found = 0;
            for (char* q = p; q < end; q += 0x12) {
                if (*(signed char*)q < 0) {
                    int tmp;
                    found = 1;
                    if (fn_801A2B80(q, 0x12, &tmp) != 0 && last < q) {
                        last = q;
                        best = p;
                    }
                    break;
                }
            }
            if (found == 0) break;
        }
        if (found != 0) {
            if (best == 0) {
                fn_801CFBFC(self, 0xFF000C0A);
                p = data;
            } else {
                p = best;
            }
        }
        n = p - data;
    }
    w->supply = fn_801CBE5C;
    *consumed = n;
}

// Supply state 3: sync the audio to the video position, skipping or padding.
extern "C" void fn_801CBE5C(void* self, char* data, int size, int* consumed) {
    char* ring = (char*)self + 0xCC0;
    *consumed = 0;
    AdxWork* w = ADXWORK(self);
    AdxInfo* info = adxInfo(self);
    if (info == 0) {
        w->supply = fn_801CC0C0;
        return;
    }
    int nch = info->nch;
    int sfreq = info->sfreq;
    int pos = fn_801D995C(ring, sfreq);
    if (pos < 0) return;
    if (fn_801D862C(self, 5) == 0) {
        fn_801D98D4(ring, pos, sfreq);
        w->supply = fn_801CC0C0;
        return;
    }
    int flag;
    int next = fn_801D98E0(ring, sfreq, &flag);
    if (next < 0) return;
    fn_801D98D4(ring, next, sfreq);
    int used = 0;
    int rest = next - pos - w->skip;
    if (rest >= 0) {
        int err = 0;
        int bytes = (rest / 32) * nch * 0x12;
        if (bytes > 0) {
            int block = nch * 0x12;
            int lim = bytes;
            int avail = (size / block) * nch * 0x12;
            if (avail < bytes) lim = avail;
            char* p = data;
            int n;
            for (n = 0; n < lim; n += 0x12) {
                int tmp;
                if (fn_801A2B80(p, 0x12, &tmp) != 0) {
                    err = 1;
                    break;
                }
                p += 0x12;
            }
            w->skip += (n / block) << 5;
            used = n;
            bytes -= lim;
        }
        if (bytes <= 0 && flag != 0) {
            int tmp;
            w->supply = fn_801CC0C0;
            err = fn_801A2B80(data, size, &tmp);
        }
        if (err != 0) fn_801D86CC(self, 6, 0);
    } else if (flag != 0) {
        int s = (-rest / 32) << 5;
        if (s > 0) {
            int r = fn_801A2A00(ADXWORK(self)->adxt, nch, s);
            s -= r;
            w->skip -= r;
        }
        if (s <= 0) w->supply = fn_801CC0C0;
    }
    *consumed = used;
}

// Supply state 4: copy the data into the ADXT input stream joint.
extern "C" void fn_801CC0C0(void* self, char* data, int size, int* consumed) {
    AdxWork* w = ADXWORK(self);
    Sj* sj = (Sj*)w->sj;
    Chunk ck, rest;
    sj->vt->getChunk(sj, 0, w->params.w[0], &ck);
    int n = ck.len;
    if (size < n) n = size;
    if (n >= 0x19000) n = 0x19000;
    fn_801B0964(ck.data, data, n);
    if (n == 0) {
        sj->vt->ungetChunk(sj, 0, &ck);
    } else {
        fn_801AB328(&ck, n, &ck, &rest);
        sj->vt->putChunk(sj, 1, &ck);
        sj->vt->ungetChunk(sj, 0, &rest);
    }
    w->total += n;
    *consumed = n;
}

// Server step of the audio track.
extern "C" int fn_801CC1D0(void* self) {
    if (fn_801D862C(self, 6) == 0) return 0;
    if (fn_801CCEA4(self, FI(self, 0x1B80)) == 1) return 0;

    AdxWork* w = ADXWORK(self);
    int size = 0;
    int ck[2];
    int ret = fn_801CD504(self, FI(self, 0x1B7C), ck);
    if (ret == 0) {
        size = ck[1];
        int n;
        w->supply(self, (char*)ck[0], ck[1], &n);
        ret = fn_801CD17C(self, FI(self, 0x1B7C), n);
    }

    int out = FI(self, 0x1B80);
    int in = FI(self, 0x1B7C);
    if (fn_801CCEC4(self, out) != 1 && fn_801CCEC4(self, in) == 1 && ADXT_GetStat(ADXWORK(self)->adxt) == 3) {
        fn_801CCED4(self, out, 1);
    }

    AdxWork* cur = ADXWORK(self);
    void* adxt = cur->adxt;
    int stat = ADXT_GetStat(adxt);
    int err = ADXT_GetErrCode(adxt);
    if (err != 0) lbl_8027F964 = err;
    if (fn_801D862C(self, 0x1A) == 0) err = 0;
    switch (err) {
    case 0:
        break;
    case -1:
        fn_801CFBFC(self, 0xFF000C08);
        break;
    case -2:
        fn_801CFBFC(self, 0xFF000C09);
        break;
    default:
        fn_801CFBFC(self, 0xFF000C07);
        break;
    }
    if (stat == 4 || stat == 5) fn_801DB8A0((char*)self + 0xF60, 0);
    if (stat == 5 || err != 0) fn_801CCEB4(self, FI(self, 0x1B80), 1);
    if (fn_801CCEA4(self, FI(self, 0x1B7C)) == 1 && size == 0 && cur->total == 0) {
        fn_801CCEB4(self, FI(self, 0x1B80), 1);
    }

    AdxInfo* info = adxInfo(self);
    if (info != 0 && info->valid == 0) {
        void* a = ADXWORK(self)->adxt;
        int s = ADXT_GetStat(a);
        if (s != 0 && s != 1) {
            info->sfreq = ADXT_GetSfreq(a);
            info->nsmpl = ADXT_GetNumSmpl(a);
            info->nch = ADXT_GetNumChan(a);
            info->byteRate = info->sfreq * info->nch * 9 / 16;
            info->ready = 1;
            info->valid = 1;
        }
    }

    AdxWork* w2 = ADXWORK(self);
    void* a2 = w2->adxt;
    int freq = fn_801D862C(self, 0x1B);
    if (w2->svrFreq != freq) {
        w2->svrFreq = freq;
        ADXT_SetSvrFreq(a2, freq);
    }

    if (FI(self, 0xE70) == FI(self, 0xE74)) {
        void* a = ADXWORK(self)->adxt;
        int nsmpl = ADXT_GetNumSmpl(a);
        int sfreq = ADXT_GetSfreq(a);
        if (nsmpl > 0 && sfreq > 0) fn_801CE1EC(self, nsmpl, sfreq);
    }
    return ret;
}
