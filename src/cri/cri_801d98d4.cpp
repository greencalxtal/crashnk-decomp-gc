// cri unit .text 0x801D98D4-0x801DA08C: stream record setters, the per-stream
// update loop and the record constructor. `self` is the stream/player record:
// callback table at +0xCC0 (4 bytes each), slot records 0x44 bytes at +0x1AA0,
// flags at +0xF08..+0xF58. lbl_80280C3C is the 0x224-byte state block.
// Reads of r4/r5 that retail leaves stale are passed through unchanged.

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

typedef void (*cb_fn)(void*, int*, int*);

extern "C" {
int fn_801DE390(int a, int b, int c);
int fn_801D862C(void* self, int k);
int fn_801CFBFC(void* self, unsigned code);
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
void fn_801D959C(void* self, int* a, int* b);
void fn_801D952C(void* self, int* a, int* b);
void fn_801D94D4(void* self, int* a, int* b);
void fn_801D9380(void* self, int* a, int* b);
extern int lbl_8029470C;
extern int lbl_80294708;
extern int lbl_80294714;
extern int lbl_80294710;
extern char lbl_80280C3C[];
extern const float lbl_801EC0CC;
}

extern "C" {

// Store v into the words from..to (inclusive, step 4) of r.
static void setw(char* r, int from, int to, int v) {
    for (int off = from; off <= to; off += 4) FI(r, off) = v;
}

void fn_801D98D4(void* self, int a, int b) {
    FI(self, 0x10c) = a;
    FI(self, 0x110) = b;
}

int fn_801D98E0(void* self, int b, int* out) {
    *out = FI(self, 0xe4);
    int r31, r5;
    if (*out == 0) {
        int dc = FI(self, 0xdc);
        if (dc < 0) return -1;
        r5 = FI(self, 0xe0);
        r31 = dc;
    } else {
        r31 = FI(self, 0x104);
        r5 = FI(self, 0x108);
    }
    int r = fn_801DE390(r31, b, r5);
    lbl_8029470C = r31;
    lbl_80294708 = r;
    return r;
}

int fn_801D995C(void* self, int b) {
    int v = FI(self, 0x118);
    if (v < 0) return -1;
    int r = fn_801DE390(v, b, 0x57e4);
    lbl_80294714 = FI(self, 0x118);
    lbl_80294710 = r;
    return r;
}

// Returns 1 when the stream's pending delta over its window exceeds the
// threshold in r30 (retail: divw result compared signed against the timer).
int fn_801D99B4(void* self) {
    if (fn_801D862C(self, 6) == 0) return 0;
    int r30 = fn_801D862C(self, 0x33);
    if (r30 == 0) return 0;
    char* base = lbl_80280C3C;
    int diff, div;
    if (fn_801D862C(self, 0x47) == 1) {
        diff = FI(self, 0xf24) - FI(self, 0xf4c);
        div = FI(base, 0x1b8);
    } else {
        diff = FI(self, 0xf58) - FI(self, 0xf4c);
        div = FI(self, 0xf5c);
    }
    if (diff / div > r30) {
        fn_801CFBFC(self, 0xff000222u);
        return 1;
    }
    return 0;
}

// Per-frame pass over the 8 slot records at base+0x204: accumulates the
// running counters, then samples the slot's callback into f08/f0C.
void fn_801D9A9C(void) {
    char* base = lbl_80280C3C;
    FI(base, 0x1b0) += 1;
    for (int i = 0; i < 8; i++) {
        void* o = FP(base, 0x204 + i * 4);
        if (!o) continue;
        int a = 0;
        if (FI(o, 0x48) == 4 && FI(o, 0x50) == 0 && FI(o, 0x964) == 0) a = 1;
        if (a) FI(o, 0xf24) += FI(o, 0xf28);
        int b = 0;
        if (FI(o, 0xf48) != -1) b = (FI(o, 0x4c) == 4);
        if (b) FI(o, 0xf48) += FI(o, 0xf28);
        if (fn_801D862C(o, 0x47) != 1) continue;
        int lk = 0;
        fn_801CFAE4(&lk);
        int idx = fn_801D862C(o, 0xf);
        cb_fn fp = *(cb_fn*)((char*)o + idx * 4 + 0xcc0);
        if (!fp) fp = fn_801D959C;
        int r1c = 0, r10 = 0;
        fp(o, &r1c, &r10);
        fn_801CFAC4(&lk);
        if (FI(o, 0xf08) != r1c || FI(o, 0xf0c) != r10) {
            if (fn_801D862C(o, 0x47) == 1) FI(o, 0xf4c) = FI(o, 0xf24);
            else FI(o, 0xf4c) = FI(o, 0xf58);
            FI(o, 0xf08) = r1c;
            FI(o, 0xf0c) = r10;
        }
        FI(o, 0x44) = 1;
    }
}

// Returns the window-relative position of the timer value arg (retail
// clamps against the two bounds at +0x250 and +0x258, else 0x7FFFFFFF).
int fn_801D9C64(void* self, int x) {
    int r6 = FI(self, 0x250);
    int r5 = FI(self, 0x254);
    int r0 = FI(self, 0x258);
    int lo = r6 + r5;
    int hi = r6 + r0;
    if (x < lo) return lo;
    if (x >= hi) return 0x7fffffff;
    return hi;
}

// Updates the timing record: the last value goes to +0x250, the window
// bounds and the adaptive step at +0x254/+0x258/+0x25C follow it.
void fn_801D9C9C(void* self, int v) {
    int r0 = FI(self, 0x250);
    if (r0 == -5) {
        FI(self, 0x250) = v;
        return;
    }
    int r5 = v - r0;
    if (r5 == 0) return;
    FI(self, 0x250) = v;
    FI(self, 0x258) = FI(self, 0x258) > r5 ? FI(self, 0x258) : r5;
    FI(self, 0x25c) = FI(self, 0x25c) < r5 ? FI(self, 0x25c) : r5;
    int f254 = FI(self, 0x254);
    if (f254 == 0x7fffffff || f254 <= r5) {
        FI(self, 0x254) = r5;
        return;
    }
    int d = (f254 - r5) >> 3;
    FI(self, 0x254) = d == 0 ? r5 : f254 - d;
}

void fn_801D9D38(void* self, int v) {
    FI(self, 0x0) = 0;
    FI(self, 0x4) = 0;
    FI(self, 0x8) = 0;
    FI(self, 0xc) = 0;
    FI(self, 0x10) = 0;
    FI(self, 0x14) = 0;
    FI(self, 0x18) = 0;
    FI(self, 0x1c) = 0;
    FI(self, 0x20) = v;
    FI(self, 0x24) = 1;
}

// Constructor for the 0x2A0-byte record at rec (also installs the callback
// table at self+0xCC0). Every field is written, so the order is only retail's.
void fn_801D9D6C(void* self, void* rec) {
    *(cb_fn*)((char*)self + 0xcc0) = fn_801D959C;
    *(cb_fn*)((char*)self + 0xcc4) = fn_801D952C;
    *(cb_fn*)((char*)self + 0xcc8) = 0;
    *(cb_fn*)((char*)self + 0xccc) = fn_801D94D4;
    *(cb_fn*)((char*)self + 0xcd0) = 0;
    *(cb_fn*)((char*)self + 0xcd4) = fn_801D9380;

    char* r = (char*)rec;
    const int M = 0x7fffffff;
    FI(r, 0x18) = 0;
    setw(r, 0x94, 0xb4, 0);
    FI(r, 0xb8) = 1;
    setw(r, 0x1c, 0x38, 0);
    FI(r, 0x3c) = M;
    FI(r, 0x40) = 1;
    setw(r, 0x44, 0x60, 0);
    FI(r, 0x64) = -1;
    FI(r, 0x68) = 1;
    setw(r, 0x6c, 0x88, 0);
    FI(r, 0x8c) = -1;
    FI(r, 0x90) = 1;
    setw(r, 0xbc, 0xd8, 0);
    FI(r, 0xdc) = -1;
    FI(r, 0xe0) = 1;
    setw(r, 0xe4, 0x100, 0);
    FI(r, 0x104) = M;
    FI(r, 0x108) = 1;
    setw(r, 0x10c, 0x110, 0);
    FI(r, 0x114) = -1;
    FI(r, 0x118) = -1;
    setw(r, 0x11c, 0x124, 0);
    setw(r, 0x128, 0x1a4, 0);
    FI(r, 0x1a8) = 1;
    setw(r, 0x1ac, 0x1b4, 0);
    setw(r, 0x1b8, 0x234, 0);
    FI(r, 0x238) = -5;
    FI(r, 0x23c) = 1;
    FI(r, 0x240) = -5;
    FI(r, 0x244) = 1;
    FI(r, 0x248) = -5;
    FI(r, 0x24c) = 1;
    FI(r, 0x250) = -5;
    FI(r, 0x254) = M;
    FI(r, 0x258) = 0;
    FI(r, 0x25c) = M;
    FI(r, 0x260) = 0;
    FI(r, 0x264) = 0;
    FI(r, 0x268) = 1000;
    FI(r, 0x26c) = 0;
    FI(r, 0x270) = 0;
    FI(r, 0x274) = 1;
    FI(r, 0x278) = 100;
    *(float*)(r + 0x27c) = lbl_801EC0CC;
    FI(r, 0x280) = 0;
    *(float*)(r + 0x284) = lbl_801EC0CC;
    FI(r, 0x288) = -1;
    FI(r, 0x28c) = FI(r, 0x264);
    FI(r, 0x290) = 0;
    FI(r, 0x294) = -5;
    FI(r, 0x298) = 0;
    FI(r, 0x29c) = 1;
}

}
