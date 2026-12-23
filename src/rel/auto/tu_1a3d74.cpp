// main_rel unit .text 0x1A3D74-0x1A44F8
//
// fn_1_1A3D74 (0x1A3D74, 1924 bytes): reset a 0xF0-byte menu-screen object
// (counted handles at +0x0, +0x4, +0xC, +0x24, +0x28, +0x54, +0x5C, +0x60;
// the +0x8 and +0x58 words are plain), then build the screen's render
// objects from the global screen table (lbl_730 + 0x58) and wire them into
// the list at +0xC and the two lists at +0x5C/+0x20.
//
// EQUIVALENT, not matching: same calls, argument values, vtable slots and
// refcount updates as build/GCNE7D/main_rel/asm/auto/tu_1a3d74.s. Register
// allocation and the stack frame differ.
//
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_557EC;
extern s8 lbl_1_bss_4C07C;
extern u32 lbl_1_bss_4FD8C;
extern u32 lbl_802333A8;
extern void* lbl_8023EBE8;
extern const char lbl_1_data_24A34[];
extern f32 lbl_1_rodata_17088;
extern f32 lbl_1_rodata_1708C;
extern f32 lbl_1_rodata_17090;
extern f32 lbl_1_rodata_17094;
extern f32 lbl_1_rodata_17098;
extern f32 lbl_1_rodata_1709C;
extern f32 lbl_1_rodata_170A0;

void* fn_1_136A10(void* a, s32 b);
void* fn_1_1CA240(void* x, void* obj);
void fn_1_1E1E3C(void);
u32 fn_80046988(s32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_8005B9F8(void* list, void* value);
void fn_8006BD54(void* block, void* chunk);
void* fn_8008829C(void* pool);
void* fn_8008BA80(void* pool);
void* fn_8008C8E0(void* pool);
void* fn_800924F0(void* pool);
void* fn_80093924(void* pool);
void* fn_80094BD8(void* pool);
void fn_800A66FC(void* p);
void fn_800A6FB8(void* m, void* v);
void fn_800A786C(void* m, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6);
void fn_800A7F1C(void* m, void* a, void* b, void* c, void* d, f32 f1, f32 f2);
void* fn_800F5AD0(void* pool);
void* fn_8012D5F8(void* pool);
}

// Counted handle: refcount at +4, released through fn_800590E4 when the low 23 bits hit 0.
static inline void addRef(void* p) {
    if (p) ((u32*)p)[1] += 1;
}

static inline void relRef(void* p) {
    if (p) {
        u32 n = ((u32*)p)[1] - 1;
        ((u32*)p)[1] = n;
        if ((n & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

// Counted array: count 4 bytes before the data, header 8 bytes before.
static inline void relCounted(void* m) {
    if (m) {
        u32 n = ((u32*)m)[-1] - 1;
        ((u32*)m)[-1] = n;
        if (n == 0) fn_8006BD54(*(void**)((u8*)m - 8), (void*)((u8*)m - 8));
    }
}

// Stores null into a handle field and takes the (null) reference, as retail does.
static inline void clearRef(void* p, u32 off) {
    P(p, off) = 0;
    addRef(P(p, off));
}

// The screen table (lbl_730 + 0x58) is read fresh at each use, as retail does.
static inline void* screenPool() {
    return P(lbl_1_bss_730, 0x58);
}

// Virtual slot 0x74 (index 29) and slot 0x78 (index 30) on a render object.
static inline void vcall74(void* obj, void* a) {
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[0x74 / 4])(obj, a);
}

static inline void vcall78(void* obj, void* a) {
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[0x78 / 4])(obj, a);
}

extern "C" void* fn_1_1A3D74(void* S) {
    void* s20;
    void* s1C;
    void* s18;
    void* s14;
    void* s10;
    void* sC;
    void* s8;
    void* h;
    void* r29;
    u32 t;
    f32 m94[12];
    f32 m54[12];
    f32 v24[3];
    f32 v30[3];
    f32 v3C[3];
    f32 v48[3];
    f32 c88;
    f32 c8c;
    f32 c90;
    f32 c94;
    f32 c98;
    f32 c9c;
    f32 ca0;

    P(S, 0x0) = 0;
    addRef(P(S, 0x0));
    clearRef(S, 0x4);
    B(S, 0x8) = 0;
    clearRef(S, 0xC);
    B(S, 0x10) = 0;
    B(S, 0x11) = 0;
    W(S, 0x14) = 0;
    W(S, 0x18) = -1;
    W(S, 0x1C) = -1;
    B(S, 0x20) = 0;
    B(S, 0x21) = 0;
    clearRef(S, 0x24);
    clearRef(S, 0x28);
    W(S, 0x2C) = 0;
    W(S, 0x30) = -1;
    W(S, 0x34) = 0;
    W(S, 0x38) = 0;
    W(S, 0x3C) = 0;
    W(S, 0x40) = 0;
    W(S, 0x44) = 0;
    W(S, 0x48) = 0;
    W(S, 0x50) = 0;
    clearRef(S, 0x54);
    W(S, 0x58) = 0;
    clearRef(S, 0x5C);
    clearRef(S, 0x60);
    B(S, 0x64) = 0;
    W(S, 0x68) = 0;
    lbl_1_bss_4C07C = 0;

    // Replace the handle at +0x60 with a fresh one from the screen pool.
    r29 = screenPool();
    relRef(P(S, 0x60));
    P(S, 0x60) = fn_8012D5F8(r29);

    if (lbl_802333A8 == 0) {
        t = fn_80046988(0x10);
        if (t != 0) t = (u32)fn_8004679C((void*)t);
        lbl_802333A8 = t;
    }
    h = P(S, 0x60);
    void* r30 = fn_800468DC((void*)lbl_802333A8, lbl_1_data_24A34);
    relCounted(P(h, 0x8));
    P(h, 0x8) = r30;

    if (lbl_1_bss_557EC == 0 || !(W(lbl_1_bss_557EC, 0x24) & 4)) {
        fn_1_1E1E3C();
    }

    s20 = fn_80093924(screenPool());
    fn_800A66FC(m94);

    c90 = lbl_1_rodata_17090;
    c98 = lbl_1_rodata_17098;
    c94 = lbl_1_rodata_17094;
    c8c = lbl_1_rodata_1708C;
    c88 = lbl_1_rodata_17088;
    c9c = lbl_1_rodata_1709C;
    ca0 = lbl_1_rodata_170A0;

    v30[0] = c90; v30[1] = c98; v30[2] = c90;
    v3C[0] = c90; v3C[1] = c90; v3C[2] = c94;
    v48[0] = c90; v48[1] = c90; v48[2] = c90;
    fn_800A7F1C(m94, v48, v3C, v30, &lbl_1_rodata_17090, c98, c90);

    v24[0] = c90; v24[1] = c8c; v24[2] = c90;
    fn_800A6FB8(m94, v24);
    fn_800A66FC(m94);
    vcall74(s20, m94);

    // Replace +0x5C: read the pool before releasing the old handle.
    r29 = screenPool();
    relRef(P(S, 0x5C));
    P(S, 0x5C) = fn_800F5AD0(r29);

    s1C = fn_80094BD8(screenPool());
    fn_800A786C(m94, c90, c88, c8c, c90, c9c, ca0);
    vcall74(s1C, m94);

    // Both lists at +0x5C get the two render objects. The retail code reads
    // field 0x20 even when the handle is null; it never is, so no guard.
    r29 = P(S, 0x5C);
    if (r29 == 0 || fn_8005A5AC(r29, lbl_8023EBE8) == 0) r29 = 0;
    fn_8005B9F8(P(r29, 0x20), s20);

    r29 = P(S, 0x5C);
    if (r29 == 0 || fn_8005A5AC(r29, lbl_8023EBE8) == 0) r29 = 0;
    fn_8005B9F8(P(r29, 0x20), s1C);

    relRef(s1C);
    relRef(s20);

    // Replace +0xC with a fresh object from the pool.
    r29 = screenPool();
    relRef(P(S, 0xC));
    P(S, 0xC) = fn_8008829C(r29);

    s18 = fn_80093924(screenPool());
    fn_800A66FC(m54);
    fn_800A66FC(m54);
    vcall74(s18, m54);

    s14 = fn_80094BD8(screenPool());
    fn_800A786C(m54, c90, c88, c90, c8c, c9c, ca0);
    vcall74(s14, m54);

    s10 = fn_800924F0(screenPool());
    vcall74(s10, 0);

    sC = fn_8008C8E0(screenPool());
    vcall74(sC, (void*)1);

    s8 = fn_8008BA80(screenPool());
    vcall78(s8, 0);

    fn_8005B9F8(P(S, 0xC), s18);
    fn_8005B9F8(P(S, 0xC), s14);
    fn_8005B9F8(P(S, 0xC), s10);
    fn_8005B9F8(P(S, 0xC), sC);
    fn_8005B9F8(P(S, 0xC), s8);

    relRef(s8);
    relRef(sC);
    relRef(s10);
    relRef(s14);
    relRef(s18);

    // Cached handle from the pool (lbl_730 + 0x54), created once.
    h = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    if (lbl_1_bss_4FD8C == 0) {
        void** vt = *(void***)h;
        void* x = ((void* (*)(void*, s32))vt[0x1C / 4])(h, 0x40);
        if (x != 0) x = fn_1_1CA240(x, h);
        lbl_1_bss_4FD8C = (u32)x;
    }
    return S;
}
