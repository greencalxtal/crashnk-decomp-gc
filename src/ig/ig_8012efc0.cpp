// ig unit (fn_8012EFC0..fn_8012F3D8): field setup of one class, and the keyframe lookup
// (wrap the time by the mode at +0x30, then binary search the key times).
#include "global.h"
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802420B8;
extern char lbl_8021CB18[];
extern void* lbl_80239738;
extern void* lbl_802397A0;
extern const f64 lbl_801E7E68;  // 0

s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 index);
void fn_80045A94(void* field, s32 value);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void fn_8012EC78(void* self);
double floor(double x);
}

static void* defaultOf(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(lbl_802329D0->_34);
    return *slot;
}

extern "C" void fn_8012EFC0() {
    void* meta = lbl_802420B8;
    char* const base = lbl_8021CB18;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x30, 0x10);
    char* f = (char*)fn_80056674(meta, n);
    *(void (**)(void*))(f + 0x30) = fn_8012EC78;
    fn_80045A94(fn_80056674(meta, n + 1), 1);
    fn_80045A94(fn_80056674(meta, n + 2), 1);
    fn_80045A94(fn_80056674(meta, n + 3), 1);
    f = (char*)fn_80056674(meta, n + 4);
    *(void**)(f + 0x38) = defaultOf(&lbl_80239738);
    f = (char*)fn_80056674(meta, n + 5);
    *(void**)(f + 0x38) = defaultOf(&lbl_80239738);
    f = (char*)fn_80056674(meta, n + 7);
    *(void**)(f + 0x38) = defaultOf(&lbl_802397A0);
    ((char*)fn_80056674(meta, n + 8))[0x26] = 0;
    ((char*)fn_80056674(meta, n + 9))[0x26] = 0;
    ((char*)fn_80056674(meta, n + 10))[0x26] = 0;
    ((char*)fn_80056674(meta, n + 11))[0x26] = 0;
    ((char*)fn_80056674(meta, n + 12))[0x26] = 0;
    ((char*)fn_80056674(meta, n + 13))[0x26] = 0;
    ((char*)fn_80056674(meta, n + 14))[0x26] = 0;
    ((char*)fn_80056674(meta, n + 15))[0x26] = 0;
    fn_80056738(meta, base + 0x184, base + 0x1C4, base + 0x204, n);
}

struct KeyTimes {
    u8 _00[8];
    s32 count;    // +8
    u8 _0C[4];
    f64* data;    // +0x10
};

struct KeyValues {
    u8 _00[8];
    s32 count;
    u8 _0C[4];
    void** data;
};

struct KeySequence {
    u8 _00[0x1C];
    KeyValues* values;  // +0x1C
    KeyTimes* times;    // +0x20
    u8 _24[4];
    f64 start;          // +0x28
    s32 mode;           // +0x30
};

extern "C" s32 fn_8012F3D8(KeyTimes* times, f64 t);

extern "C" void* fn_8012F210(KeySequence* self, f64 now) {
    if (self->start < lbl_801E7E68)
        self->start = now;
    if (self->values->count == 0)
        return 0;
    f64 t = now - self->start;
    if (t < lbl_801E7E68)
        t = lbl_801E7E68;
    f64 last = self->times->data[self->values->count - 1];
    f64 q = t / last;
    s32 n = (s32)floor(q);
    f64 local;
    switch (self->mode) {
    case 1:
        // Retail swaps in the unscaled time (or the last key) before the ping-pong step.
        if (n > 1)
            q = last;
        else
            q = t;
    case 2:
        if (n % 2 != 0)
            local = last - last * (q - (f64)n);
        else
            local = last * (q - (f64)n);
        break;
    case 0:
        local = last * (q - (f64)n);
        break;
    default:
        local = last * (q - (f64)n);
        break;
    }
    s32 i = fn_8012F3D8(self->times, local);
    return self->values->data[i];
}

extern "C" s32 fn_8012F3D8(KeyTimes* times, f64 t) {
    s32 count = times->count;
    s32 lo = 0;
    s32 hi = count - 1;
    while (lo < hi) {
        s32 mid = (hi + (lo + 1)) >> 1;
        if (t < times->data[mid])
            hi = mid - 1;
        else
            lo = mid;
    }
    if (count != 0 && times->data[lo] < t)
        lo++;
    return lo;
}
