// cri unit .text 0x801D85A0-0x801D931C: per-track parameters of the handle
// (+0x9A0 / +0xB30), presentation-time gating against the audio/video clock and
// the timecode-to-time-value converters (table lbl_801EC074).

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FF(p, off) (*(float*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

typedef int (*ProbeFn)(void* self, int* a, int* b);
typedef void (*TimeFn)(int rate, int* tc, int* time, int* unit);

extern char lbl_80280C3C[];
extern int lbl_801EC050[];        // frame rate * 1000, by rate index
extern TimeFn lbl_801EC074[][2];  // converter, by rate index and drop flag

extern "C" {
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
int fn_801DA0A4(void* self, int k);
int fn_801DE1CC(int a, int b, int c, int d);
int fn_801DE390(int a, int b, int c);
int fn_801D959C(void* self, int* a, int* b);
int fn_801D862C(void* self, int k);
void fn_801D8AC4(void* self, int a, int b, int* out, int mult);
}

static inline int allowed(void* self, int k, int v) {
    if (k == 6 && v == 1 && fn_801DA0A4(self, 3) == 0) return 0;
    if (k == 5 && v == 1 && fn_801DA0A4(self, 2) == 0) return 0;
    return 1;
}

// Value pair from the record's slot 0xF probe unless one is stored at +0xF08.
static inline void clock_pair(void* self, int* o1, int* o2) {
    if (FI(self, 0xF08) == -5) {
        int lk;
        fn_801CFAE4(&lk);
        ProbeFn f = (ProbeFn)FP((char*)self + fn_801D862C(self, 0xF) * 4, 0xCC0);
        if (f == 0) f = fn_801D959C;
        f(self, o1, o2);
        fn_801CFAC4(&lk);
    } else {
        *o1 = FI(self, 0xF08);
        *o2 = FI(self, 0xF0C);
    }
}

extern "C" {
int fn_801D85A0(void* self, int idx, int* out) {
    if (fn_801CFB04(self)) return fn_801CFBFC(0, 0xFF000117);
    int* p = (int*)FP((char*)self + idx * 0x44, 0x1AA8);
    if (p == 0) {
        *out = 0;
    } else {
        *out = *p;
    }
    return 0;
}

#pragma dont_inline on
int fn_801D862C(void* self, int k) {
    return FI(self, k * 4 + 0x9A0);
}
#pragma dont_inline reset

int fn_801D863C(void* self, int k, int* out) {
    if (self == 0) {
        *out = ((int*)lbl_80280C3C)[k];
    } else {
        if (fn_801CFB04(self)) return fn_801CFBFC(0, 0xFF000113);
        *out = FI((char*)self + k * 4, 0x9A0);
    }
    return 0;
}

void fn_801D86CC(void* self, int k, int v) {
    if (allowed(self, k, v)) FI((char*)self + k * 4, 0x9A0) = v;
}

int fn_801D8778(void* self, int k, int v) {
    if (self == 0) {
        for (int i = 0; i < 8; i++) {
            void* h = FP(lbl_80280C3C, 0x204 + i * 4);
            if (h != 0) {
                if (allowed(h, k, v)) FI(h, k * 4 + 0x9A0) = v;
            }
        }
        ((int*)lbl_80280C3C)[k] = v;
    } else {
        if (fn_801CFB04(self)) return fn_801CFBFC(0, 0xFF000112);
        if (allowed(self, k, v)) FI((char*)self + k * 4, 0x9A0) = v;
        if (allowed(self, k, v)) FI(self, k * 4 + 0xB30) = v;
    }
    return 0;
}

int fn_801D895C(void* self) {
    if (fn_801CFB04(self)) fn_801CFBFC(0, 0xFF000111);
    return FI(self, 0x48);
}

int fn_801D89A4(void* self) {
    return FI(self, 0xF28);
}

int fn_801D89AC(void* self) {
    int time = FI(self, 0xEF8);
    int frames = FI(self, 0xEFC);
    if (FI(self, 0x94C) == 0) return 1;
    if (time == -5) return 0;
    int now, unit;
    clock_pair(self, &now, &unit);
    time += frames * 2000 / 59940;
    if (fn_801DE1CC(time, frames, now, unit)) return 1;
    return 0;
}

void fn_801D8AC4(void* self, int a, int b, int* out, int mult) {
    int now, unit;
    clock_pair(self, &now, &unit);
    if (unit == 1) {
        if (now == -2) {
            *out = 1;
        } else if (FI(self, 0xF48) < 0) {
            FI(self, 0xF48) = 0;
            *out = 1;
        } else if (fn_801DE1CC(a, b, FI(self, 0xF48), FI(lbl_80280C3C, 0x1B8))) {
            *out = 1;
        } else {
            *out = 0;
        }
        return;
    }
    now += unit * mult / FI(lbl_80280C3C, 0x1B8);
    float due = 10000.0f * (float)a / (float)b;
    float clock = 10000.0f * (float)now / (float)unit;
    if (FI(self, 0x9DC) != 1) {
        float margin = (float)FI(self, 0xA58);
        if (clock + margin < due) {
            *out = 0;
        } else if (clock - margin >= due) {
            *out = 1;
            if (FF(self, 0xF44) != due && FF(self, 0xF3C) != due) {
                FF(self, 0xF3C) = due;
                FI(self, 0xF38)++;
            }
        } else {
            int count = FI(self, 0xF38);
            int slow = 0;
            if (FI(lbl_80280C3C, 0x1B8) == 59940 && FI(self, 0x920) <= 2 &&
                FI(self, 0xF28) == 1000) {
                slow = 1;
            }
            if (count <= (slow != 0)) {
                *out = FI(self, 0xF40);
            } else if (clock < due) {
                *out = 0;
            } else {
                *out = 1;
            }
            FI(self, 0xF38) = 0;
            FI(self, 0xF40) = *out;
            FF(self, 0xF44) = due;
        }
    } else if (due <= clock) {
        *out = 1;
    } else {
        *out = 0;
    }
}

int fn_801D8DA0(void* self, int a, int b) {
    if (FI(self, 0x9D8) != 0) return 1;
    int out;
    fn_801D8AC4(self, a, b, &out, FI(self, 0xA50));
    return out;
}

#pragma dont_inline on
int fn_801D8DE0(void* self, void* frame) {
    if (frame == 0) return 0;
    return fn_801D8DA0(self, FI(frame, 0x14), FI(frame, 0x18));
}

#pragma dont_inline reset

int fn_801D8E18(void* self, int* out) {
    *out = -1;
    if (fn_801CFB04(self)) return fn_801CFBFC(0, 0xFF00011B);
    int i = FI(self, 0x920);
    if (i == 0) return 0;
    *out = lbl_801EC050[i];
    return 0;
}

void fn_801D8EA0(void* self, int* scale, int* rate) {
    int i = FI(self, 0x920);
    if (i == 0) {
        *scale = 0;
        *rate = 29970;
    } else {
        *scale = 1000;
        *rate = lbl_801EC050[i];
    }
}

void fn_801D8EE0(void* self, int k) {
    switch (k) {
    case 2: {
        int scale, rate;
        fn_801D8EA0(self, &scale, &rate);
        int d = fn_801DE390(FI(lbl_80280C3C, 0x1B8), scale, rate);
        FI(self, 0xF24) += d;
        FI(self, 0xF48) += d;
        FI(self, 0xF58) += fn_801DE390(FI(self, 0xF5C), scale, rate);
        break;
    }
    }
}

// Timecode words: [2] hours, [3] minutes, [4] seconds, [5] and [6] frame counts.
void fn_801D8FA0(int rate, int* tc, int* time, int* unit) {
    int m = tc[3];
    *time = (tc[2] * 215892 + m * 3598 + m / 10 * 2 + tc[4] * 60 + tc[6] + tc[5]) * 1000;
    *unit = rate;
}

void fn_801D9018(int rate, int* tc, int* time, int* unit) {
    int m = tc[3];
    *time = (tc[2] * 107892 + m * 1798 + m / 10 * 2 + tc[4] * 30 + tc[6] + tc[5]) * 1000;
    *unit = rate;
}

void fn_801D9090(int rate, int* tc, int* time, int* unit) {
    int m = tc[3];
    *time = (tc[2] * 86292 + m * 1438 + m / 10 * 2 + tc[4] * 24 + tc[6] + tc[5]) * 1000;
    *unit = rate;
}

void fn_801D9108(int rate, int* tc, int* time, int* unit) {
    *time = tc[3] * 3600000 + (tc[2] * 216000000 + tc[4] * 60000 + (tc[5] + tc[6]) * 1000);
    *unit = 60000;
    *unit = rate;
}

void fn_801D9174(int rate, int* tc, int* time, int* unit) {
    *time = tc[3] * 1800000 + (tc[2] * 108000000 + tc[4] * 30000 + (tc[5] + tc[6]) * 1000);
    *unit = 30000;
    *unit = rate;
}

void fn_801D91CC(int rate, int* tc, int* time, int* unit) {
    *time = tc[3] * 1440000 + (tc[2] * 86400000 + tc[4] * 24000 + (tc[5] + tc[6]) * 1000);
    *unit = 24000;
    *unit = rate;
}

void fn_801D9224(int rate, int* tc, int* time, int* unit) {
    *time = rate * (tc[2] * 3600 + tc[3] * 60 + tc[4]) + (tc[5] + tc[6]) * 1000;
    *unit = rate;
}

void fn_801D9264(int* tc, int* time, int* unit) {
    TimeFn f = lbl_801EC074[tc[0]][tc[1]];
    int rate = lbl_801EC050[tc[0]];
    if (f == 0) {
        fn_801CFBFC(0, 0xFF000221);
        *time = 0;
        *unit = 1;
    } else {
        f(rate, tc, time, unit);
    }
}

void fn_801D930C(void* self, void* probe, int k) {
    FP(self, k * 4 + 0xCC0) = probe;
}
}
