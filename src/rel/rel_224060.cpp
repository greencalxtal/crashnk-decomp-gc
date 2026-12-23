// main_rel unit .text 0x224060-0x224794: sound/effect object reference handling,
// the lbl_1_bss_5F108 manager teardown and the render-list setup for 0x22454C.
// Names are local placeholders.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)((u8*)p + off); }

// Every refcounted object: vtable at 0x00, refcount at 0x04 (low 23 bits count).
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

// Calls the virtual slot at byte offset `off` (retail vtable offsets).
static inline void* vslot(void* o, u32 off) {
    return *(void**)((u8*)*(void**)o + off);
}

// Array-like container: count at 0x08, capacity at 0x0C, items at 0x10.
struct Array {
    void* vt;           // 0x00
    u32 refs;           // 0x04
    s32 count;          // 0x08
    s32 cap;            // 0x0C
    void** items;       // 0x10
};

extern "C" {
extern u8 lbl_1_bss_5F608;
extern void* lbl_1_bss_5F018;
extern void* lbl_1_bss_5F604;
extern void* lbl_1_bss_58950;
extern u32 lbl_1_bss_58960;
extern void* lbl_8023F728;
extern u8 lbl_1_bss_5F108[];
extern f32 lbl_80239B10[3];
extern f32 lbl_1_rodata_178E0;
extern f32 lbl_1_rodata_178E8;
extern f32 lbl_1_rodata_178EC;

void* fn_8004E1C0();
s32 fn_8005A5AC(void* self, void* target);
void* fn_80100948(void* p);
void fn_801361BC(void* t, void* value, void* fn);
void fn_1_221494();
void* fn_80093924(void* pool);
void fn_800A66FC(void* p);
void* fn_80094BD8(void* pool);
void* fn_800ACECC(void* pool);
void* fn_8008C8E0(void* p);
void fn_8011CE18(void* self, u32 flag);
void fn_8011D09C(void* self);
void* fn_1_1E8B78(s32 v);
void fn_1_1E92BC(void* geom, void* desc, s32 lock);
void fn_1_1E92FC(void* geom, void* desc, s32 flags);
void fn_1_1E933C(void* geom, s32 n);
void fn_800288A4(void* list, s32 index);
void fn_800D84A4(void* iter);
void fn_8005B9F8(void* list, void* value);
void fn_1_2250AC(void* lo, void* hi, f32* b, f32* a);
}

struct Desc {
    u32 kind;           // 0x20
    u32 stride;         // 0x24
    u32 zero;           // 0x28
    u32 count;          // 0x2C
    void* lo;           // 0x30, filled by fn_800D84A4
    void* hi;           // 0x34
};

// 0x224060: arm/drop an object's two references (r3 = ref, r4 = obj).
extern "C" s32 fn_1_224060(void* ref, void* obj) {
    if (lbl_1_bss_5F608) return 0;
    if (ref && !(fn_8005A5AC(ref, lbl_8023F728) & 0xFF)) ref = 0;
    if (obj && !(fn_8005A5AC(obj, lbl_1_bss_5F018) & 0xFF)) obj = 0;

    ((void (*)(void*, u32, u32))vslot(obj, 0x64))(obj, 0xC, 0);
    addref(ref);
    release(P(obj, 0x68));
    P(obj, 0x68) = ref;
    ((void (*)(void*))vslot(obj, 0x98))(obj);
    release(P(obj, 0x68));
    P(obj, 0x68) = 0;
    return 0;
}

// 0x2241A4: rebuilds the manager's sub-objects at lbl_1_bss_5F108.
extern "C" void fn_1_2241A4() {
    u8* G = lbl_1_bss_5F108;

    void* t = fn_80100948(fn_8004E1C0());
    if (!lbl_1_bss_5F018 || !(A<u32>(lbl_1_bss_5F018, 0x24) & 4)) fn_1_221494();
    fn_801361BC(t, lbl_1_bss_5F018, (void*)fn_1_224060);
    release(t);

    void* x = fn_8004E1C0();
    release(P(G, 0x4BC));
    P(G, 0x4BC) = fn_80093924(x);
    fn_800A66FC((u8*)P(G, 0x4BC) + 0xC);

    x = fn_8004E1C0();
    release(P(G, 0x4CC));
    P(G, 0x4CC) = fn_80094BD8(x);
    fn_800A66FC((u8*)P(G, 0x4CC) + 0xC);

    x = fn_8004E1C0();
    release(P(G, 0x4FC));
    void* n = fn_800ACECC(x);
    P(G, 0x4FC) = n;
    A<f32>(n, 0x8) = lbl_80239B10[0];
    A<f32>(n, 0xC) = lbl_80239B10[1];
    A<f32>(n, 0x10) = lbl_80239B10[2];
    A<f32>(n, 0x14) = lbl_1_rodata_178EC;

    x = fn_8004E1C0();
    release(P(G, 0x4DC));
    n = fn_8008C8E0(x);
    P(G, 0x4DC) = n;
    ((void (*)(void*, u32))vslot(n, 0x74))(n, 0);
    // retail also releases the saved `t` slot here, but that slot was zeroed above: no-op
}

// 0x2243CC: drops every manager sub-object (the 0x4EC..0x4FC chain).
extern "C" void fn_1_2243CC() {
    u8* G = lbl_1_bss_5F108;
    void* p = P(G, 0x4EC);
    release(p);
    p = P(G, 0x4BC);
    P(G, 0x4EC) = 0;
    release(p);
    p = P(G, 0x4CC);
    P(G, 0x4BC) = 0;
    release(p);
    p = P(G, 0x4DC);
    P(G, 0x4CC) = 0;
    release(p);
    p = P(G, 0x4FC);
    P(G, 0x4DC) = 0;
    release(p);
    P(G, 0x4FC) = 0;
}

// 0x2244E8: forwards the four floats at 0x40..0x4C of self to vslot 0x74 of self->0x78.
extern "C" void fn_1_2244E8(void* self) {
    fn_8011D09C(self);
    f32 f3 = A<f32>(self, 0x4C);
    f32 f2 = A<f32>(self, 0x48);
    f32 f1 = A<f32>(self, 0x44);
    f32 f0 = A<f32>(self, 0x40);
    f32 v[4];
    v[0] = f0;
    v[1] = f1;
    v[2] = f2;
    v[3] = f3;
    void* o = P(self, 0x78);
    ((void (*)(void*, f32*))vslot(o, 0x74))(o, v);
}

// 0x22454C: rebuilds the render-list descriptor of self (flag = r4 low byte).
extern "C" void fn_1_22454C(void* self, u32 flag) {
    fn_8011CE18(self, flag);
    if (!(flag & 0xFF)) {
        u32 flags = 0x10001;
        void* geom = fn_1_1E8B78(0);
        ((void (*)(void*, u32*, u32, u32, u32))vslot(geom, 0x74))(geom, &flags, 4, 0, 0);
        ((void (*)(void*, u32, u32, u32))vslot(geom, 0x90))(geom, 4, 1, 0);
        ((void (*)(void*, u32, u32))vslot(geom, 0x94))(geom, 0, 4);

        Array* list = (Array*)P(self, 0x20);
        while (list->count != 0) {
            s32 n = list->count;
            release(list->items[n - 1]);
            fn_800288A4(list, n - 1);
            list->items[list->count] = 0;
        }
        fn_8005B9F8(list, geom);

        Desc d;
        fn_800D84A4(&d);
        u32 idx = lbl_1_bss_58960;
        d.kind = 0;
        d.stride = 3;
        d.zero = 0;
        d.count = A<u32>(P(geom, idx * 4 + 0x34), 0xC);
        fn_1_1E92BC(geom, &d, 1);

        f32 bpair[2] = {lbl_1_rodata_178E0, lbl_1_rodata_178E0};
        f32 apair[2] = {lbl_1_rodata_178E8, lbl_1_rodata_178E8};
        fn_1_2250AC(d.lo, d.hi, bpair, apair);
        fn_1_1E92FC(geom, &d, 0);
        fn_1_1E933C(geom, -1);
        release(geom);
    }
    void* r30 = lbl_1_bss_5F604;
    addref(r30);
    release(P(self, 0xC));
    P(self, 0xC) = r30;
}
