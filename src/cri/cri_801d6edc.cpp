// cri unit .text 0x801D6EDC-0x801D7CC4: the stream state machine. `self` is
// the stream/player record: state at +0x48 (1..6), sub-state at +0x4C, the
// slot table at +0x1150 (0x74-byte slots; +0x4 holds the slot object, its
// vtable slot 0x24 returns a count, +0xC the capacity used for an 80 % test),
// flags at +0x95x/+0x96x/+0x9Bx/+0x9Dx/+0xF2C/+0xF48/+0xA54, and the 64-bit
// timer read through fn_801DE4A8 (accumulated into self+0x29B8 by fn_801DAC8C).
// Mode-0 calls to fn_801D5E7C do not read the third argument (retail leaves
// r5 holding a stale value there).

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801D862C(void* self, int k);
int fn_801DA0C0(void* self, int k);
int fn_801DA0E0(void* self, int k);
int fn_801DA0A4(void* self, int k);
int fn_801DA100(void* self, int a, int b, int c, int d);
void fn_801DA154(void* self, int k);
void fn_801D8328(void* self);
int fn_801CCEA4(void* self, int k);
int fn_801CCD74(void* self, int k);
int fn_801CD008(void* self, int idx);
int fn_801CD09C(void* self, int idx);
int fn_801D5E7C(void* self, int mode, int arg);
void fn_801D84C0(void* self, int a, int b);
void fn_801D86CC(void* self, int k, int v);
int fn_801D931C(int a, int b, int c, int d);
void fn_801D9604(void* self, int* a, int* b);
int fn_801D96B8(void* self, int* a, int* b);
int fn_801D99B4(void* self);
int fn_801DE1CC(int a, int b, int c, int d);
int fn_801DE390(int a, int b, int c);
unsigned long long fn_801DE4A8(void);
void fn_801DAC8C(void* p, int r4, int hi, int lo);
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
int fn_801D6EDC(void* self);
int fn_801D7198(void* self);
int fn_801D76E0(void* self);
void fn_801D7A64(void* self);
}

// Slot record at self + 0x1150 + idx * 0x74.
static int slot_count(void* self, int idx) {
    void* obj = FP((char*)self + 0x1150 + idx * 0x74, 4);
    void* vt = *(void**)obj;
    int (*fn)(void*, int) = *(int (**)(void*, int))((char*)vt + 0x24);
    return fn(obj, 1);
}

static int slot_limit(void* self, int idx) {
    return FI((char*)self + 0x1150 + idx * 0x74, 0xC) * 0x50 / 100;
}

// Retail: either mode-5/6 pair set, or one of slots 0..7 reports busy.
static int busy_any(void* self) {
    if (fn_801D862C(self, 5) != 0 && fn_801DA0C0(self, 6) != 0) return 1;
    if (fn_801D862C(self, 6) != 0 && fn_801DA0C0(self, 7) != 0) return 1;
    for (int i = 0; i < 8; i++) {
        if (fn_801CCEA4(self, i) != 0) return 1;
    }
    return 0;
}

// Retail: (0x9B8 == 0 && 0x9B4 == 0) ? 1 : switch (fn_801D862C(0x19)) over the
// DA0C0(6)/DA0C0(7) pair (0 and, 1 = 7, 2 = 6, 3 or, otherwise 0).
static int sel_pair(void* self) {
    if (FI(self, 0x9B8) == 0 && FI(self, 0x9B4) == 0) return 1;
    int v6 = fn_801DA0C0(self, 6);
    int v7 = fn_801DA0C0(self, 7);
    switch (fn_801D862C(self, 0x19)) {
    case 0: return v7 & v6;
    case 1: return v7;
    case 2: return v6;
    case 3: return v7 | v6;
    default: return 0;
    }
}

// Retail 0x7928..0x7A20 (fn_801D76E0) and 0x7B6C..0x7C64 (fn_801D7A64).
static int alt_cond(void* self) {
    if (FI(self, 0x9D8) == 0) return 1;
    if (FI(self, 0x9B4) == 0) return 1;
    if (FI(self, 0xF2C) != 0) return 1;
    if (FI(self, 0xF48) >= FI(self, 0xA54)) return 1;
    return sel_pair(self) != 0;
}

// Busy test of the rd964 != 0 branch of fn_801D7198: slot 1 (0x1B38) at 80 %
// of its capacity or past fn_801D862C(0x46), slot 2 (0x1B7C) at capacity,
// then the timer check through fn_801D931C.
static int slot_test(void* self) {
    if (fn_801D862C(self, 5) == 1) {
        int idx = FI(self, 0x1B38);
        int n = slot_count(self, idx);
        if (n >= slot_limit(self, idx) || n >= fn_801D862C(self, 0x46)) return 1;
    }
    if (fn_801D862C(self, 6) == 1) {
        int idx = FI(self, 0x1B7C);
        int n = slot_count(self, idx);
        if (n >= slot_limit(self, idx)) return 1;
    }
    int x8, xc;
    fn_801D9604(self, &x8, &xc);
    int t = FI(self, 0xF00);
    int f04 = FI(self, 0xF04);
    t -= fn_801DE390(fn_801D862C(self, 0x45), f04, 1000000);
    return fn_801D931C(x8, xc, t, f04) != 0;
}

static int gate_ok(void* self) {
    return FI(self, 0x48) == 4 && FI(self, 0x50) != 1 && FI(self, 0x964) != 1;
}

// Retail 0x72E4..0x7300: gate and fn_801D99B4.
static int chk_a(void* self) {
    return gate_ok(self) && fn_801D99B4(self) != 0;
}

// Retail 0x7334..0x7398: gate, fn_801D96B8 result and fn_801D931C.
static int chk_b(void* self) {
    if (!gate_ok(self)) return 0;
    int x10, x14;
    if (fn_801D96B8(self, &x10, &x14) != 0) return 0;
    if (x10 < 0) return 0;
    return fn_801D931C(fn_801D862C(self, 0x36), 0x3E8, x10, x14) != 0;
}

// Retail rd964 != 0 branch of fn_801D7198 (0x7460..0x7684).
static int busy_path(void* self) {
    int go = busy_any(self) ? 1 : slot_test(self);
    if (!go) return 0;
    FI(self, 0x964) = 0;
    return fn_801D5E7C(self, 0, 0);
}

extern "C" int fn_801D6EDC(void* self) {
    if (fn_801D862C(self, 0x43) == 0) return 0;
    if (fn_801D862C(self, 0xF) == 0) return 0;
    if (FI(self, 0x50) != 0) return 0;
    if (FI(self, 0x48) != 4) return 0;
    if (busy_any(self)) return 0;
    if (fn_801D862C(self, 5) == 1 && FI(self, 0x96C) == 0) return 0;
    if (fn_801D862C(self, 6) == 1 && fn_801CCD74(self, 2) > 0) return 0;
    if (fn_801DA0A4(self, 1) != 0 && fn_801CCD74(self, 0) > 0) return 0;
    if (fn_801D862C(self, 5) == 1) {
        int idx = FI(self, 0x1B38);
        int n = slot_count(self, idx);
        if (n >= slot_limit(self, idx) || n >= fn_801D862C(self, 0x46)) return 0;
    }
    int spC, sp8;
    fn_801D9604(self, &spC, &sp8);
    int t = FI(self, 0xF00);
    int f04 = FI(self, 0xF04);
    t -= fn_801DE390(fn_801D862C(self, 0x44), f04, 1000000);
    if (spC <= 0 || t <= 0) return 0;
    return fn_801D931C(spC, sp8, t, f04) == 0;
}

extern "C" int fn_801D7198(void* self) {
    int a = FI(self, 0x9F0);
    int b = FI(self, 0x9F4);
    int ok;
    if (a == -4) {
        ok = 0;
    } else {
        int x18, x1c;
        fn_801D9604(self, &x18, &x1c);
        ok = x18 >= 0 && fn_801DE1CC(x18, x1c, a, b) == 0;
    }
    int enter = ok || sel_pair(self) != 0 || chk_a(self) || chk_b(self);

    int r3 = 0;
    if (enter) {
        if (FI(self, 0x48) == 4) r3 = fn_801DA100(self, 7, 7, 0, 0);
        if (r3 == 0) {
            FI(self, 0x48) = 1;
            FI(self, 0x4C) = 6;
        }
    }
    if (r3 != 0) return FI(self, 0x48);

    int lk;
    fn_801CFAE4(&lk);
    int r31 = 0;
    if (FI(self, 0x964) == 0) {
        if (fn_801D6EDC(self) != 0) {
            FI(self, 0x964) = 1;
            int n = FI(self, 0x968);
            FI(self, 0x968) = n + 1;
            r31 = fn_801D5E7C(self, 1, n);
        }
    } else {
        r31 = busy_path(self);
    }
    fn_801CFAC4(&lk);

    if (r31 != 0) return FI(self, 0x48);
    // Sub-state 6 maps the result to 6; every other value keeps the state.
    if (FI(self, 0x4C) == 6) return 6;
    return FI(self, 0x48);
}

extern "C" int fn_801D76E0(void* self) {
    int r30 = FI(self, 0x48);
    int r31 = FI(self, 0x4C);
    int r27, r0;
    if (fn_801D862C(self, 5) == 0) {
        r27 = 1;
    } else {
        int p = fn_801DA0E0(self, 6);
        int q = fn_801DA0C0(self, 6);
        r27 = p | q;
    }
    if (fn_801D862C(self, 6) == 0) {
        r0 = 1;
    } else {
        int p = fn_801DA0E0(self, 7);
        int q = fn_801DA0C0(self, 7);
        r0 = p | q;
    }
    if (r27 == 0 || r0 == 0) return r30;

    if (FI(self, 0x9B4) == 1 && fn_801CD008(self, 1) == 0 && fn_801CD09C(self, 1) == 0) {
        FI(self, 0x9B4) = 0;
    }
    if (FI(self, 0x9B8) == 1 && fn_801CD008(self, 2) == 0 && fn_801CD09C(self, 2) == 0) {
        FI(self, 0x9B8) = 0;
    }
    fn_801D84C0(self, FI(self, 0x9B4), FI(self, 0x9B8));
    if (FI(self, 0x9B8) == 0 && FI(self, 0x9DC) == 2) fn_801D86CC(self, 0xF, 1);
    if (FI(self, 0x9B4) == 0 && FI(self, 0x9DC) == 1) fn_801D86CC(self, 0xF, 2);

    int sel = 0;
    if (FI(self, 0x9B8) == 1) sel |= 1;
    if (FI(self, 0x9B4) == 1) sel |= 2;
    int v5;
    switch (sel) {
    case 1: v5 = 1; break;
    case 2: v5 = 2; break;
    case 3: v5 = fn_801D862C(self, 0x19); break;
    default: v5 = 3; break;
    }
    fn_801D86CC(self, 0x19, v5);

    if (r31 == 2) {
        r30 = 2;
    } else if (r31 == 3) {
        r30 = 3;
    } else if (r31 == 4 || r31 == 6) {
        if (alt_cond(self)) {
            fn_801DA100(self, 7, 6, 0, 0);
            r30 = 4;
        } else {
            r30 = 3;
        }
    }
    return r30;
}

extern "C" void fn_801D7A64(void* self) {
    int s25 = FI(self, 0x48);
    if ((unsigned)(s25 - 1) > 3u || FI(self, 0x44) == 0) return;
    FI(self, 0x44) = 0;

    unsigned long long t0 = fn_801DE4A8();
    if ((unsigned)(s25 - 2) <= 1u || s25 == 4) {
        fn_801DA154(self, 2);
        fn_801D8328(self);
    }

    int st = FI(self, 0x48);
    if ((unsigned)st <= 6u) {
        switch (st) {
        case 1: {
            int c = FI(self, 0x4C);
            if (c == 2 || c == 3 || c == 4 || c == 6) st = 2;
            break;
        }
        case 2:
            st = fn_801D76E0(self);
            break;
        case 3: {
            int c = FI(self, 0x4C);
            int r28 = 3;
            if (c == 2) {
                r28 = 2;
            } else if (c == 3) {
                r28 = 3;
            } else if (c == 4 || c == 6) {
                if (alt_cond(self)) {
                    fn_801DA100(self, 7, 6, 0, 0);
                    r28 = 4;
                }
            }
            st = r28;
            break;
        }
        case 4:
            st = fn_801D7198(self);
            break;
        default:
            break;
        }
    }
    FI(self, 0x48) = st;

    // Retail passes the second read's low word still in r4 (unset by the call).
    unsigned long long t1 = fn_801DE4A8();
    unsigned long long d = t1 - t0;
    fn_801DAC8C((char*)self + 0x29B8, (int)t1, (int)(d >> 32), (int)d);
}
