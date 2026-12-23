// main_rel unit .text 0x224930-0x2250AC: render-list entry push/pop for two
// manager objects, the per-frame update of a sound-like object and its
// attenuation curve (0x224EF0). Names are local placeholders.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)((u8*)p + off); }

static inline void* vslot(void* o, u32 off) {
    return *(void**)((u8*)*(void**)o + off);
}

// Refcounted objects: refcount at 0x04, low 23 bits are the count.
struct RefHdr {
    void* vt;
    u32 refs;
};

static inline void addref(void* p) {
    if (p) ((RefHdr*)p)->refs++;
}

extern "C" void fn_800590E4(void* p);

static inline void release(void* p) {
    if (p) {
        RefHdr* h = (RefHdr*)p;
        h->refs--;
        if (!(h->refs & 0x7FFFFF)) fn_800590E4(p);
    }
}

// Entry list: count at 0x08, capacity at 0x0C, items at 0x10 (an array of
// pointers, kept as void* so the layout check reads it). The fields after
// items only exist on the per-entry lists (see the `key` users).
struct Entry {
    void* vt;               // 0x00
    u32 refs;               // 0x04
    s32 count;              // 0x08
    s32 cap;                // 0x0C
    void* items;            // 0x10, void*[cap]
    void* dflt;             // 0x14
    s32 key;                // 0x18
    void* onRemove;         // 0x1C, void (*)(void* last, void* arg)
};

static inline void** itemsOf(void* e) {
    return (void**)A<void*>(e, 0x10);
}

extern "C" {
extern void* lbl_80239590;
extern void* lbl_1_bss_5F5E4;
extern void* lbl_1_bss_58950;
extern u8 lbl_1_bss_5F108[];
extern f32 lbl_80239B10[3];
extern f32 lbl_1_rodata_178E0;
extern f32 lbl_1_rodata_178E8;
extern f32 lbl_1_rodata_178F0;
extern f32 lbl_1_rodata_178F4;

s32 fn_8005A5AC(void* self, void* target);
void fn_800282F4(void* arr, s32 count, s32 elemSize);
void fn_800F7BCC(void* mgr, void* entry, s32 idx);
void fn_8012AF7C(void* a, void* b, void* c);
void fn_800A2254(void* p);
void fn_800A21B8(void* a, void* b);
void fn_1_2253FC(void* self);
s32 fn_1_225398(void* self);
void fn_1_2250EC(void* self, void* p, u32 v);
void fn_800AD880(f32* out, f32* normal, void* arg, f32 d);
f64 cos(f64 x);
}

// Per-entry list lookup: entry index is the item's short at 0x0A plus the table
// value at the item's short at 0x08 (table at mgr+0x44, entries at mgr+0x10).
static void pushItem(void* mgr, void* x) {
    s32* table = (s32*)P(mgr, 0x44);
    Entry* holder = (Entry*)P(mgr, 0x10);
    s32 idx = (s16)A<s16>(x, 0x0A) + table[(s16)A<s16>(x, 0x08)];
    Entry* e = (Entry*)itemsOf(holder)[idx];
    s32 n = e->count;
    if (n < e->cap) {
        e->count = n + 1;
    } else {
        fn_800282F4(e, n + 1, 4);
    }
    itemsOf(e)[n] = x;
    fn_800F7BCC(mgr, e, idx);
}

static void popItem(void* mgr, void* x) {
    s32* table = (s32*)P(mgr, 0x44);
    Entry* holder = (Entry*)P(mgr, 0x10);
    s32 idx = (s16)A<s16>(x, 0x0A) + table[(s16)A<s16>(x, 0x08)];
    Entry* e = (Entry*)itemsOf(holder)[idx];
    void* last = itemsOf(e)[e->count - 1];
    if (e->onRemove) ((void (*)(void*, void*))e->onRemove)(last, P(mgr, 0x30));
    e->count = e->count - 1;
    fn_800F7BCC(mgr, e, idx);
}

// 0x224930: attaches the two render items of self to the manager arg2 and
// detaches them again after the 0x8012AF7C update.
extern "C" void fn_1_224930(void* self, void* arg2) {
    pushItem(arg2, P(self, 0x78));
    if (!A<u8>(self, 0x7C)) pushItem(arg2, lbl_1_bss_5F5E4);
    fn_8012AF7C(P(P(self, 0x68), 0x44), self, arg2);
    if (!A<u8>(self, 0x7C)) popItem(arg2, lbl_1_bss_5F5E4);
    popItem(arg2, P(self, 0x78));
}

// 0x224B80: per-frame update: refreshes self->0x4C and re-links the 0x4BC/0x4CC/0x4FC objects.
extern "C" void fn_1_224B80(void* self) {
    u8* G = lbl_1_bss_5F108;
    fn_800A2254(P(self, 0x5C));
    if (!A<u8>(self, 0x2C)) return;
    fn_1_2253FC(self);
    if (!(fn_1_225398(self) & 0xFF)) return;

    fn_800A21B8(P(self, 0x5C), (u8*)self + 0x50);
    A<f32>(self, 0x4C) = ((f32 (*)(void*))vslot(self, 0xA0))(self);
    void* o = P(self, 0x78);
    ((void (*)(void*, void*))vslot(o, 0x74))(o, (u8*)self + 0x40);

    // First entry of self->0x20, zeroed if the metadata check fails.
    void* r28 = itemsOf(P(self, 0x20))[0];
    if (r28 && !(fn_8005A5AC(r28, lbl_1_bss_58950) & 0xFF)) r28 = 0;
    fn_1_2250EC(self, r28, A<u32>(self, 0x30));

    void* mgr = P(P(self, 0x68), 0x34);
    pushItem(mgr, P(G, 0x4BC));
    pushItem(mgr, P(G, 0x4CC));

    void* r = P(self, 0x5C);
    addref(r);
    release(P(self, 0xC));
    P(self, 0xC) = r;
    ((void (*)(void*, void*))vslot(self, 0x9C))(self, mgr);

    r = P(G, 0x4FC);
    addref(r);
    release(P(self, 0xC));
    P(self, 0xC) = r;

    popItem(mgr, P(G, 0x4CC));
    popItem(mgr, P(G, 0x4BC));
}

// 0x224EF0: attenuation factor in [0, 1] from the cone angle (cos of self->0x38 scaled).
extern "C" f32 fn_1_224EF0(void* self) {
    f32 f31 = lbl_1_rodata_178E8;
    if (A<u8>(self, 0x3C)) {
        f32 v[3];
        v[0] = lbl_1_rodata_178E0;
        v[1] = lbl_1_rodata_178E0;
        v[2] = f31;
        void* y = lbl_80239590;
        void* mgr = P(P(self, 0x68), 0x34);
        s32* table = (s32*)P(mgr, 0x44);
        Entry* holder = (Entry*)P(mgr, 0x10);
        Entry* e = (Entry*)itemsOf(holder)[table[A<u32>(y, 0x08)]];
        void* item;
        if (e->key >= 0) {
            item = itemsOf(e)[e->key];
        } else if (e->count != 0) {
            item = itemsOf(e)[e->count - 1];
        } else {
            item = e->dflt;
        }
        // Retail does not set f1 (the fourth argument) before this call; 0.0f is a stand-in.
        fn_800AD880(v, v, (u8*)item + 0xC, 0.0f);

        f32 c = (f32)cos((f64)(lbl_1_rodata_178F0 * A<f32>(self, 0x38)));
        if (c < lbl_1_rodata_178F4) {
            f32 ratio = (v[2] - c) / (lbl_1_rodata_178E8 - c);
            f31 = f31 * ratio;
            if (f31 <= lbl_1_rodata_178E0) return lbl_1_rodata_178E0;
            f32 f4 = lbl_1_rodata_178E8;
            if (f31 < f4) f4 = f31;
            f31 = (f4 > lbl_1_rodata_178E0) ? f4 : lbl_1_rodata_178E0;
        }
    }

    f32 t = (A<f32>(self, 0x64) + A<f32>(self, 0x58)) / (A<f32>(self, 0x64) - A<f32>(self, 0x60));
    if (t >= lbl_1_rodata_178E8) t = lbl_1_rodata_178E8;
    if (t <= lbl_1_rodata_178E0) t = lbl_1_rodata_178E0;
    return f31 * t;
}
