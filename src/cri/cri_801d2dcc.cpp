// CRI video unit, DOL .text 0x801D2DCC..0x801D3E38: fn_801D2DCC (frame buffer
// setup), fn_801D32C0 (frame count to h:m:s:f), fn_801D3478 (time code of the
// current frame), fn_801D366C (picture header pump).
// self+0x1b30 is the per-stream work block (wk); wk+0x8c is its picture header
// record. Work structures are not recovered: fields are reached at retail offsets.

typedef unsigned int u32;

#define FW(p, o) (*(int*)((char*)(p) + (o)))
#define FH(p, o) (*(short*)((char*)(p) + (o)))
#define FP(p, o) (*(void**)((char*)(p) + (o)))

// h, m, s, f are words 2..5 of the block fn_801D32C0 fills.
struct TimeCode {
    int unk0, unk4;
    int h, m, s, f;
};

extern "C" {
extern int lbl_801EBE50[];  // frames per second, by rate index
extern int lbl_801EC050[];  // frame rate * 1000, by rate index
extern int lbl_801EBE74[];  // drop-frame divisors, 29.97
extern int lbl_801EBE94[];  // drop-frame divisors, 59.94

int fn_801AA6F4(void* sj, int mode, int v);
void fn_801B0964(void* dst, const void* src, int n);
u32 fn_801B524C(u32 p, int count, int limit);
void fn_801B5BAC(void* h, int* a, int* b, int* c);
int fn_801B5C74(void* h, int* out);
int fn_801B5CD4(void* h, void* dst);
int fn_801B743C(void* h, void* sj);
void fn_801B7BD4(void* h, int a, void* b);
void fn_801B7BF8(void* h, int a, int b);
void fn_801CCF94(void* self, int idx, int n);
int fn_801CD0AC(void* self, int idx);
int fn_801CFBFC(void* self, unsigned code);
void* fn_801D5C70(void* self);
void fn_801D7E70(void* self, int idx, u32 at, int* out);
int fn_801D862C(void* self, int k);
void fn_801D86CC(void* self, int k, int v);
void fn_801D9264(int* w, int* lo, int* hi);
void fn_801DE318(void* dst, int val, int words);
int fn_801DE390(int a, int b, int c);
int fn_801DE3EC(int a, int b, int c);
int memcmp(const void* a, const void* b, unsigned long n);
}

static void init_slot(char* slot, int buf) {
    FW(slot, 0x0) = 0;
    FW(slot, 0x4) = buf;
    FW(slot, 0x8) = 0;
    FW(slot, 0xc) = 1;
    FW(slot, 0x10) = 0;
    FW(slot, 0x14) = 0;
    FW(slot, 0x18) = 0;
    FW(slot, 0x1c) = 0;
    FW(slot, 0x20) = 0;
    fn_801DE318(slot + 0x28, -1, 0x14);
}

extern "C" int fn_801D2DCC(void* self, int* size) {
    char* wk = (char*)FP(self, 0x1b30);
    int w = (size[0] + 15) / 16 * 16;
    int h = (size[1] + 15) / 16 * 16;
    int dw = (FW(wk, 0xc) + 15) / 16 * 16;
    int dh = (FW(wk, 0x10) + 15) / 16 * 16;
    int want = FW(wk, 0x20);
    int ystride = (w + 31) / 32 * 32;
    int cstride = (w / 2 + 31) / 32 * 32;
    int ysize = h * ystride;
    int csize = h / 2 * cstride;
    int frame = ysize + (csize * 2 + 32);
    int dframe = dh * ((dw + 31) / 32 * 32) + (dh / 2 * ((dw / 2 + 31) / 32 * 32) * 2 + 32);
    if (frame * 2 > dframe * 2) return fn_801CFBFC(self, 0xff000f17);

    int pool = FW(wk, 0x24);
    int n;
    if (pool == 0) {
        n = want;
    } else {
        int total = want * dframe;
        int need = frame;
        for (n = 1; n <= 16; n++) {
            if (need > total) {
                n--;
                break;
            }
            need += frame;
        }
        if (n < want) return fn_801CFBFC(self, 0xff000f17);
        FW(wk, 0x28) = FW(wk, 0x14);
        FW(wk, 0x2c) = FW(wk, 0x14) + frame;
        for (int i = 0; i < n; i++) FW(wk, 0x30 + 4 * i) = pool + i * frame;
    }

    FH(wk, 0x116) = ystride;
    FH(wk, 0x114) = cstride;
    FW(wk, 0x110) = FW(wk, 0x28);
    FW(wk, 0x108) = FW(wk, 0x110) + ysize;
    FW(wk, 0x10c) = FW(wk, 0x108) + csize;
    FH(wk, 0x126) = ystride;
    FH(wk, 0x124) = cstride;
    FW(wk, 0x120) = FW(wk, 0x2c);
    FW(wk, 0x118) = FW(wk, 0x120) + ysize;
    FW(wk, 0x11c) = FW(wk, 0x118) + csize;

    char* slots = wk + 0x138;
    if (FW(self, 0x38) == 3) {
        int count = n < 14 ? n : 14;
        FW(wk, 0x134) = count + 2;
        for (int i = 0; i < 2; i++) init_slot(slots + 0x78 * i, FW(wk, 0x28 + 4 * i));
        for (int k = 0; k < count; k++) init_slot(slots + 0xf0 + 0x78 * k, FW(wk, 0x30 + 4 * k));
        FP(wk, 0x128) = fn_801D5C70(self);
        FP(wk, 0x12c) = fn_801D5C70(self);
    } else {
        int count = n < 16 ? n : 16;
        FW(wk, 0x134) = count;
        for (int i = 0; i < count; i++) init_slot(slots + 0x78 * i, FW(wk, 0x30 + 4 * i));
    }
    return 0;
}

extern "C" void fn_801D32C0(int ticks, int rate, int drop, int offset, TimeCode* out) {
    int milli = lbl_801EC050[rate];
    int fps = lbl_801EBE50[rate];
    int frames = fn_801DE3EC(ticks, milli, 22500000) - offset;
    if (frames < 0) frames = 0;
    int h, m, s, f;
    if (drop != 0 && (milli == 29970 || milli == 59940)) {
        const int* p = milli == 29970 ? lbl_801EBE74 : lbl_801EBE94;
        h = frames / p[0];
        int rem = frames - h * p[0];
        int tens = rem / p[1];
        rem -= tens * p[1];
        if (rem < p[2]) {
            m = 0;
            s = rem / p[5];
            f = rem - s * p[5];
        } else {
            rem -= p[2];
            s = rem / p[3];
            m = s + 1;
            rem -= s * p[3];
            if (rem < p[4]) {
                s = 0;
                f = rem + p[7];
            } else {
                rem -= p[4];
                s = rem / p[5];
                f = rem - s * p[5];
                s += 1;
            }
        }
        m += p[6] * tens;
    } else {
        int secs = frames / fps;
        f = frames - secs * fps;
        s = secs - secs / 60 * 60;
        m = secs / 60 - secs / 60 / 60 * 60;
        h = secs / 60 / 60;
    }
    out->h = h;
    out->m = m;
    out->s = s;
    out->f = f;
}

extern "C" void fn_801D3478(void* self, void* desc, int ticks, int flag) {
    char* last = (char*)self + 0xd08;
    int rate = FW(desc, 0x10);
    int drop = FW(desc, 0x1c);
    int offset = FW(desc, 0x14);
    TimeCode t;
    if (flag != 0 && ticks >= 0) {
        fn_801D32C0(ticks, rate, drop, offset, &t);
    } else if (FW(self, 0xd04) == 0) {
        if (FW(self, 0x2908) == 0) {
            FW(desc, 0x1c) = 0;
            FW(desc, 0x20) = 0;
            FW(desc, 0x24) = 0;
            FW(desc, 0x28) = 0;
            FW(desc, 0x2c) = 0;
        }
        return;
    } else if (flag != 0) {
        int fps = lbl_801EBE50[rate];
        int frames = FW(last, 0x14) + (FW(last, 0x18) + 1);
        int secs = FW(last, 0x10) + frames / fps;
        int mins = FW(last, 0xc) + secs / 60;
        t.h = FW(last, 0x8) + mins / 60;
        t.f = frames - frames / fps * fps;
        t.s = secs - secs / 60 * 60;
        t.m = mins - mins / 60 * 60;
        // Drop-frame: frame numbers 0 and 1 do not exist on most minute starts.
        if (drop != 0 && t.s == 0 && t.m % 10 != 0 && (t.f == 0 || t.f == 1)) t.f = 2;
    } else {
        t.h = FW(last, 0x8);
        t.m = FW(last, 0xc);
        t.s = FW(last, 0x10);
        t.f = FW(last, 0x14);
    }
    FW(desc, 0x20) = t.h;
    FW(desc, 0x24) = t.m;
    FW(desc, 0x28) = t.s;
    FW(desc, 0x2c) = t.f;
}

struct Words3 {
    int w[3];
};
struct Words7 {
    int w[7];
};
struct Words10 {
    int w[10];
};

static void time_words(Words7* w, const char* desc) {
    w->w[0] = FW(desc, 0x10);
    for (int i = 1; i < 6; i++) w->w[i] = FW(desc, 0x18 + 4 * i);
    w->w[6] = FW(desc, 0x14);
}

extern "C" int fn_801D366C(void* self, int* range, void* sj, int flag) {
    char* wk = (char*)FP(self, 0x1b30);
    void* h = FP(wk, 0);
    char* desc = wk + 0x8c;
    fn_801B7BF8(h, FW(wk, 0x8c4), FW(wk, 0x8c0));

    int before = fn_801AA6F4(sj, 0, 1);
    int r = fn_801B743C(h, sj);
    int used = fn_801AA6F4(sj, 0, 1) - before;
    // Codes -2 and -3 are only errors when nothing was consumed.
    if (r == 0) {
        r = 0;
    } else if (r == -2 || r == -3) {
        r = used > 0 ? 0 : fn_801CFBFC(self, (unsigned)r);
    } else {
        r = fn_801CFBFC(self, 0xff000f04);
    }
    fn_801CCF94(self, FW(self, 0x1b38), used);
    if (r != 0) return r;

    fn_801B7BD4(h, 0, wk + 0x8c8);
    if (fn_801B5CD4(h, desc) != 0) return fn_801CFBFC(self, 0xff000f05);
    if (FW(wk, 0xdc) != FW(desc, 0x30)) {
        FW(wk, 0xdc) = FW(desc, 0x30);
        FW(wk, 0xe0) = 1;
    } else {
        FW(wk, 0xe0) = 0;
    }

    int ticks = -1;
    {
        int changed = FW(wk, 0xe0);
        char* st = (char*)FP(self, 0x1b30);
        int idx = FW(self, 0x1b38);
        u32 at = fn_801B524C((u32)range[0], range[1], 4);
        Words3 pos;
        if (at != 0) {
            fn_801D7E70(self, idx, at, pos.w);
            if (pos.w[0] >= 0) {
                int milli = lbl_801EC050[FW(desc, 0x10)];
                int num = FW(desc, 0x14);
                if (FW(self, 0xdd4) < 0) {
                    int base = pos.w[0] - fn_801DE390(num, 22500000, milli);
                    FW(self, 0xdd4) = base > 0 ? base : 0;
                }
                ticks = pos.w[0] - FW(self, 0xdd4);
                if (ticks < 0) ticks = 0;
                if (memcmp(st + 0xf4, pos.w, 4) != 0) {
                    *(Words3*)(st + 0xf4) = pos;
                    FW(st, 0xec) = 0;
                    FW(st, 0xe8) = num;
                    FW(st, 0xf0) = FW(desc, 0x18) == 3 ? 1 : 0;
                } else {
                    if (changed != 0) {
                        FW(st, 0xec) = FW(st, 0xf0) + FW(st, 0xec) + 1;
                        FW(st, 0xf0) = 0;
                        FW(st, 0xe8) = 0;
                    }
                    int rel = num - FW(st, 0xe8);
                    FW(st, 0xf0) = FW(st, 0xf0) > rel ? FW(st, 0xf0) : rel;
                    ticks += fn_801DE390(FW(st, 0xec) + rel, 22500000, milli);
                    if (ticks < 0) ticks = 0;
                }
            }
        }
    }
    if (flag == 0) return 0;

    int changed = FW(wk, 0xe0);
    int sync = fn_801D862C(self, 0x34);
    if (sync == 0) {
        int reset = ticks >= 0;
        if (!reset && changed != 0 && FW(self, 0xd04) != 0) {
            Words7 cur;
            int now, prev, step;
            time_words(&cur, desc);
            fn_801D9264(cur.w, &now, &step);
            fn_801D9264((int*)((char*)self + 0xd08), &prev, &step);
            int span = step * fn_801D862C(self, 0x35);
            reset = now <= prev || now >= prev + span;
        }
        if (reset) {
            fn_801D86CC(self, 0x34, 1);
            sync = 1;
        }
    }
    if (sync == 1) fn_801D3478(self, desc, ticks, changed);

    if (FW(self, 0xcdc) == 0) {
        Words7 first;
        int lo, hi;
        time_words(&first, desc);
        first.w[6] = 0;
        fn_801D9264(first.w, &lo, &hi);
        *(Words7*)((char*)self + 0xce0) = first;
        FW(self, 0xcfc) = lo;
        FW(self, 0xd00) = hi;
        FW(self, 0xcdc) = 1;
    }
    {
        Words10* best = (Words10*)((char*)self + 0xd04);
        char* cur = (char*)self + 0xd54;
        Words7 w;
        int lo, hi;
        time_words(&w, desc);
        fn_801D9264(w.w, &lo, &hi);
        *(Words7*)(cur + 4) = w;
        FW(cur, 0x20) = lo - FW(self, 0xcfc);
        FW(cur, 0x24) = hi;
        FW(cur, 0) = 1;
        if (best->w[8] <= FW(cur, 0x20)) *best = *(Words10*)cur;
    }

    char* info = (char*)self + 0x90c;
    char* st = (char*)FP(self, 0x1b30);
    if (FW(self, 0x91c) != 0) return 0;
    int a, b, c, d;
    if (fn_801B5C74(h, &a) != 0) return fn_801CFBFC(self, 0xff000f16);
    fn_801B5BAC(h, &b, &c, &d);
    if (fn_801D862C(self, 0x3c) == 0) {
        FW(st, 0xe4) = 0;
    } else {
        int max = fn_801CD0AC(self, 1);
        if (d == -1) d = b;
        FW(st, 0xe4) = d < max ? d : max;
    }

    char* owner = (char*)FP(self, 0x2908);
    char* st2 = (char*)FP(self, 0x1b30);
    char* q = (owner == 0 || FW(st2, 0x88) > 0) ? 0 : owner + 0xac4;
    if (q != 0 && FW(q, 0) == 0) {
        char* copy = q + 0x34;
        int len = range[1] < 0x200 ? range[1] : 0x200;
        FW(copy, 0x200) = len;
        fn_801B0964(copy, (const void*)(u32)range[0], FW(copy, 0x200));
        if (a == 0x3ffff) {
            FW(q, 4) = 0;
            FW(q, 8) = 0;
        } else {
            FW(q, 4) = a * 50;
            FW(q, 8) = 1;
        }
        *(Words10*)(q + 0xc) = *(Words10*)((char*)self + 0xcdc);
        FW(q, 0) = 1;
    }

    for (int i = 0; i < 4; i++) FW(info, 4 * i) = FW(desc, 4 * i);
    FW(info, 0x14) = FW(desc, 0x10);
    FW(info, 0x10) = a;
    FW(info, 0x20) = b;
    return fn_801D2DCC(self, (int*)info);
}
