// REL unit .text 0x18356C-0x183CCC: detach a child from its owner's slots
// (fn_1_18356C), and two timed-record fillers (fn_1_1837BC, fn_1_183A48).
//
// The fillers take a timestamp pair (sec, sub) as microseconds in a 64-bit
// value, store it at +0x38/+0x3C, then, when the caller's flag and owner are
// set, scale a float per element by (us >> 18) and write back 64-bit negated
// or subtracted products at +0x40/+0x44. Shared tail: copy the indexed
// element's +0x30/+0x34 pair and add it to the timestamp.
//
// Note: fn_1_183A48 passes r6 to fn_1_183CCC after fn_1_18419C clobbered it,
// so the value there is undefined in retail; 0 is passed here.

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;

template <class T>
static inline T& F(void* p, u32 off) {
    return *(T*)((char*)p + off);
}

extern "C" {
void fn_800288A4(void* list, s32 index);
void fn_800EF004(void* q);
void fn_800EF6B8(void* q, void* key, u32 a, u32 b, u32 zero);
void fn_1_183CCC(void* x, u32 idx, u32 mapped, u32 a6, u32 hi, u32 lo, u32 a9, u32 a10);
long long fn_1_18419C(void* self, void* a);
u64 __cvt_dbl_usll(f32 v);
int fn_8005A5AC(void* obj, void* meta);
void fn_800590E4(void* p);
extern void* lbl_8023E668;
}

static void release(void* p) {
    if (p) {
        u32& refs = F<u32>(p, 4);
        refs--;
        if ((refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static void vcall(void* self, u32 off, void* a) {
    void** vt = F<void**>(self, 0);
    ((void (*)(void*, void*))vt[off >> 2])(self, a);
}

// Index lists hold integers (+0x10 array, count at +0x8).
static s32 map_index(void* vec, s32 k) {
    return k < F<s32>(vec, 8) ? (s32)F<u32*>(vec, 0x10)[k] : k;
}

static void bit_clear(void* v, s32 i) {
    u32 mask = 1u << (i & 31);
    if (F<s32>(v, 8) != 0 && (i >> 5) < F<s32>(v, 8)) {
        F<u32*>(v, 0x10)[i >> 5] &= ~mask;
    }
}

// Detach element idx from node y: set its index, call slot +0x8C on it with
// its own list element idx, then clear bit idx in its bit set.
static void detach(void* y, s32 idx) {
    F<s32>(y, 0x28) = idx;
    vcall(y, 0x8C, F<void**>(F<void*>(y, 0x20), 0x10)[idx]);
    bit_clear(F<void*>(y, 0x2C), idx);
}

extern "C" void fn_1_18356C(void* self, void* other) {
    void* x = F<void*>(self, 0x50);
    if (x != 0) {
        detach(F<void*>(x, 0x18), F<s32>(other, 0x54));
    }

    s32 k = 0;
    while (k < F<s32>(F<void*>(self, 0x20), 8)) {
        void* z = F<void**>(F<void*>(self, 0x20), 0x10)[k];
        detach(z, F<s32>(other, 0x54));
        k++;
    }

    k = 0;
    while (k < F<s32>(F<void*>(self, 0x2C), 8)) {
        void* list = F<void*>(self, 0x2C);
        void* el = F<void**>(list, 0x10)[k];
        if (el == other) {
            release(el);
            fn_800288A4(list, k);
            F<u32*>(list, 0x10)[F<s32>(list, 8)] = 0;
        }
        k++;
    }

    void* z = F<void*>(self, 0x28);
    if (z != 0) {
        detach(z, F<s32>(other, 0x54));
    }
}

// Timestamp in microseconds from (sec, sub): sub*1e6 + (sec*1e6 << 32).
static u64 mk_time(u32 sec, u32 sub) {
    return (u64)sub * 1000000u + ((u64)(u32)(sec * 1000000u) << 32);
}

// Scale (us >> 18) by the float at +0x38 of rec and write -(v << 18) to
// rec +0x40/+0x44 (base 0 in both fillers that use this).
static void scale_store(void* rec, u32 q, u64 base) {
    f32 x = (f32)q * F<f32>(rec, 0x38);
    u64 v = __cvt_dbl_usll(x);
    u64 w = base - (v << 18);
    F<u32>(rec, 0x40) = (u32)(w >> 32);
    F<u32>(rec, 0x44) = (u32)w;
}

// Shared tail: obj +0x168/+0x16C = (+0x38/+0x3C) + pair, where pair is the
// +0x30/+0x34 of the element at map(a5) in self->f50->f1C (zero if absent).
static void copy_tail(void* self, void* obj, u32 a5) {
    void* x = F<void*>(self, 0x50);
    s32 j = map_index(F<void*>(self, 0x58), a5);
    void* list = F<void*>(x, 0x1C);
    u32 hi = 0;
    u32 lo = 0;
    if (j < F<s32>(list, 8)) {
        void* e = F<void**>(list, 0x10)[j];
        if (e != 0) {
            hi = F<u32>(e, 0x30);
            lo = F<u32>(e, 0x34);
        }
    }
    F<u32>(obj, 0x174) = lo;
    F<u32>(obj, 0x170) = hi;
    // Reloads the pair from obj, as retail does after the two stores.
    u64 base = ((u64)F<u32>(obj, 0x38) << 32) | F<u32>(obj, 0x3C);
    u64 sum = base + (((u64)F<u32>(obj, 0x170) << 32) | F<u32>(obj, 0x174));
    F<u32>(obj, 0x16C) = (u32)sum;
    F<u32>(obj, 0x168) = (u32)(sum >> 32);
    F<u32>(obj, 0x160) = 0;
    F<u32>(obj, 0x178) = a5;
}

extern "C" void fn_1_1837BC(void* self, void* obj, u32 a5, u32 a6, u32 sec, u32 sub,
                            u32 a9, u32 a10, u8 flag) {
    F<u32>(obj, 0x20) = a5;
    long long r = fn_1_18419C(self, (void*)a5);
    F<u32>(obj, 0xAC) = (u32)r;
    F<u32>(obj, 0xA8) = (u32)((u64)r >> 32);
    u64 ts = mk_time(sec, sub);
    F<u32>(obj, 0x3C) = (u32)ts;
    F<u32>(obj, 0x38) = (u32)(ts >> 32);
    F<u32>(obj, 0x44) = 0;
    F<u32>(obj, 0x40) = 0;

    if (flag != 0 && F<void*>(self, 0x50) != 0) {
        void* x = F<void*>(self, 0x50);
        s32 idx = map_index(F<void*>(self, 0x58), a5);
        void* list = F<void*>(x, 0x1C);
        if (idx < F<s32>(list, 8) && F<void**>(list, 0x10)[idx] != 0) {
            void* key = F<void**>(list, 0x10)[idx];
            void* e = F<void**>(F<void*>(F<void*>(x, 0x18), 0x20), 0x10)[F<s32>(obj, 0x54)];
            void* q = F<void*>(e, 0x20);
            if (q != 0 && (fn_8005A5AC(q, lbl_8023E668) & 0xFF) == 0) {
                q = 0;
            }
            fn_800EF004(q);
            fn_800EF6B8(q, key, a9, a10, 0);

            void* found = 0;
            void* cands = F<void*>(q, 0x18);
            for (s32 k = 0; k < F<s32>(cands, 8); k++) {
                void* c = F<void**>(cands, 0x10)[k];
                if (F<u32>(c, 8) == (u32)key) {
                    found = c;
                    break;
                }
            }
            // shortcut: retail writes through a null found element; skipped here.
            if (found != 0) {
                scale_store(found, (u32)(ts >> 18), 0);
            }
        }
        copy_tail(self, obj, a5);
    }
}

extern "C" void fn_1_183A48(void* self, void* obj, u32 a5, u32 a6, u32 sec, u32 sub,
                            u32 a9, u32 a10, u8 flag) {
    F<u32>(obj, 0x20) = a5;
    long long r = fn_1_18419C(self, (void*)a5);
    F<u32>(obj, 0xAC) = (u32)r;
    F<u32>(obj, 0xA8) = (u32)((u64)r >> 32);
    u64 ts = mk_time(sec, sub);
    F<u32>(obj, 0x3C) = (u32)ts;
    F<u32>(obj, 0x38) = (u32)(ts >> 32);
    F<u32>(obj, 0x44) = 0;
    F<u32>(obj, 0x40) = 0;

    if (flag != 0 && F<void*>(self, 0x50) != 0) {
        void* x = F<void*>(self, 0x50);
        if (F<s32>(obj, 0x58) == 2 && (F<u32>(obj, 0xA8) | F<u32>(obj, 0xAC)) != 0) {
            u64 cur = ((u64)F<u32>(obj, 0x168) << 32) | F<u32>(obj, 0x16C);
            if (cur != 0 && (s64)cur < (s64)ts) {
                u32 q = (u32)(ts >> 18);
                void* e = F<void**>(F<void*>(F<void*>(x, 0x18), 0x20), 0x10)[F<s32>(obj, 0x54)];
                void* list = F<void*>(F<void*>(e, 0x20), 0x18);
                u64 base = ((u64)F<u32>(obj, 0x170) << 32) | F<u32>(obj, 0x174);
                for (s32 k = 0; k < F<s32>(list, 8); k++) {
                    void* rec = F<void**>(list, 0x10)[k];
                    f32 xq = (f32)q * F<f32>(rec, 0x38);
                    u64 v = (u64)__cvt_dbl_usll(xq);
                    u64 w = base - (v << 18);
                    F<u32>(rec, 0x40) = (u32)(w >> 32);
                    F<u32>(rec, 0x44) = (u32)w;
                }
            }
        }
        fn_1_183CCC(x, F<u32>(obj, 0x54), (u32)map_index(F<void*>(self, 0x58), a5), 0, (u32)(ts >> 32), (u32)ts, a9, a10);
        copy_tail(self, obj, a5);
    }
}
