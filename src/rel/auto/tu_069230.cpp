// main_rel unit .text 0x69230-0x6988C
//
// fn_1_69230 opens one record of the 0x54-byte table: it takes a handle from
// fn_1_1157C, sets the 0x448-object flags from the name, and when the name
// carries the 0x148 tag it builds a 7-entry list (fn_8009ACD8 .. fn_80089144)
// and stores it at the object's +0x38, releasing the old list. fn_1_69688 walks
// the table and runs the per-record virtual at +0x58; fn_1_69848 appends to the
// fn_1_69848 pair list at +0xF0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_69230, fn_1_69688: same calls, vtable slots, refcount updates and order
//   as retail; mwcc schedules the strstr chain and the 64-bit product differently.
// - fn_1_69848: same two branches; the pair index is computed the same way.
//
// Offsets and the pool strings (lbl_1_data_D130 + off) come from the retail disassembly.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;

#define OFS(T, p, off) (*(T*)((u8*)(p) + (off)))
#define POOL(off) ((const char*)lbl_1_data_D130 + (off))
#define VTBL(p, off) ((*(void***)(p))[(off) / 4])

typedef void* (*VPtr)(void* self);
typedef void (*VVoid)(void* self);
typedef void (*VVoidI)(void* self, s32 a);
typedef void (*VVoidP)(void* self, void* a);
typedef void (*VVoid60)(void* self, s32 a, u64 b);

// engine globals
extern "C" u8 lbl_1_data_D130[];
extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_4604;
extern "C" void* lbl_1_bss_84C0;

// callees (other units or SDK)
extern "C" void* fn_1_1157C(void* eng, const char* name, s32 a, s32 flag);
extern "C" void fn_1_182448(void* obj, u8 arg1, s8 arg2);
extern "C" void fn_1_10598(void** out, void* boot);
extern "C" void* fn_80100948(void* p);
extern "C" void* fn_800F5AD0(void* a);
extern "C" void* fn_8009ACD8(void* pool);
extern "C" void* fn_800924F0(void* a);
extern "C" void* fn_8008CC54(void* pool);
extern "C" void* fn_8008C8E0(void* a);
extern "C" void* fn_8008BA80(void* a);
extern "C" void* fn_80089F80(void* pool);
extern "C" void* fn_80089144(void* pool);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void fn_800590E4(void* p);
extern "C" s32 fn_8003D81C(const void* a, const void* b);
extern "C" char* strstr(const char*, const char*);

// refcount helpers: +4 holds the count, the low 23 bits reaching 0 frees the object
static void addref(void* p) {
    if (p != 0) {
        OFS(s32, p, 4) += 1;
    }
}

static void release(void* p) {
    if (p != 0) {
        OFS(s32, p, 4) -= 1;
        if ((OFS(u32, p, 4) & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" s32 fn_1_69230(void* selfp, s32 idx, s32 flag) {
    u8* self = (u8*)selfp;
    u8* E = self + idx * 0x54;
    const char* nm = (const char*)(E + 0xC);

    OFS(void*, E, 0x50) = fn_1_1157C(lbl_1_bss_4604, nm, OFS(s32, E, 0x5C), flag);

    s32 f29 = 0;
    if (strstr(nm, POOL(0xF4)) != 0 ||
        (strstr(nm, POOL(0x110)) != 0 && strstr(nm, POOL(0x130)) == 0)) {
        f29 = 1;
    }
    s32 f30 = 0;
    if (strstr(nm, POOL(0x134)) == 0 && strstr(nm, POOL(0x13C)) == 0) {
        f30 = 1;
    }

    void* obj = OFS(void*, E, 0x50);
    fn_1_182448(obj, (u8)f30, (s8)f29);

    void* p4c = OFS(void*, E, 0x4C);
    if (p4c != 0) {
        ((VVoidP)VTBL(p4c, 0xC))(p4c, obj);
    }

    if (strstr(nm, POOL(0x148)) != 0) {
        void* K = OFS(void*, lbl_1_bss_730, 0x64);
        void* s1 = fn_800F5AD0(K);

        void* s2 = fn_8009ACD8(K);
        ((VVoidI)VTBL(s2, 0x58))(s2, 0);
        ((VVoidI)VTBL(s2, 0x74))(s2, 1);
        fn_8005B9F8(OFS(void*, s1, 0x20), s2);

        void* s3 = fn_800924F0(K);
        ((VVoidI)VTBL(s3, 0x74))(s3, 0);
        fn_8005B9F8(OFS(void*, s1, 0x20), s3);

        void* s4 = fn_8008CC54(K);
        ((VVoidI)VTBL(s4, 0x74))(s4, 0);
        fn_8005B9F8(OFS(void*, s1, 0x20), s4);

        void* s5 = fn_8008C8E0(K);
        ((VVoidI)VTBL(s5, 0x74))(s5, 1);
        fn_8005B9F8(OFS(void*, s1, 0x20), s5);

        void* s6 = fn_8008BA80(K);
        ((VVoidI)VTBL(s6, 0x78))(s6, 0);
        fn_8005B9F8(OFS(void*, s1, 0x20), s6);

        void* s7 = fn_80089F80(K);
        ((VVoidI)VTBL(s7, 0x74))(s7, 1);
        fn_8005B9F8(OFS(void*, s1, 0x20), s7);

        void* s8 = fn_80089144(K);
        ((VVoidI)VTBL(s8, 0x74))(s8, 4);
        ((VVoidI)VTBL(s8, 0x78))(s8, 5);
        fn_8005B9F8(OFS(void*, s1, 0x20), s8);

        addref(s1);
        release(OFS(void*, obj, 0x38));
        OFS(void*, obj, 0x38) = s1;
        release(s8);
        release(s7);
        release(s6);
        release(s5);
        release(s4);
        release(s3);
        release(s2);
        release(s1);
    }
    return 1;
}

extern "C" void fn_1_69688(void* selfp) {
    u8* self = (u8*)selfp;

    void* s = fn_80100948(OFS(void*, lbl_1_bss_730, 0x80));
    ((VPtr)VTBL(s, 0x70))(s);

    void* P = lbl_1_bss_84C0;
    u32 X = OFS(u32, OFS(void*, P, 4), 0xC);
    ((VVoid60)VTBL(s, 0x60))(s, 0, (u64)1000000u * X);

    void* x = 0;
    fn_1_10598(&x, lbl_1_bss_4604);
    void* t = ((VPtr)VTBL(x, 0x8C))(x);
    ((VVoidP)VTBL(s, 0x64))(s, t);
    release(x);

    for (s32 i = 0, off = 0; i < OFS(s32, self, 0x1F8C); i++, off += 0x54) {
        u8* E = self + off;
        if (OFS(void*, E, 0x50) != 0) {
            const char* nm = (const char*)(E + 0xC);
            if (strstr(nm, POOL(0xF4)) == 0 &&
                (strstr(nm, POOL(0x110)) == 0 || strstr(nm, POOL(0x154)) != 0)) {
                ((VVoidP)VTBL(s, 0x58))(s, OFS(void*, E, 0x50));
            }
        }
    }
    release(s);
}

// r4 is overwritten (the pair table pointer) before any use, so it is not a parameter:
// the stored values arrive in r5 (a5) and r6 (a6). Returns r3 as retail leaves it:
// self on the first path, the written pair on the second.
extern "C" void* fn_1_69848(u8* self, void* unused_r4, s32 a5, s32 a6) {
    u8* P = OFS(u8*, self, 0xF0);
    s32 n = OFS(s32, P, 8);
    if (n == 0) {
        OFS(u8, self, 0x30) = 0;
        OFS(s32, self, 0x14) = a6;
        OFS(s32, self, 0x10) = a5;
        return self;
    }
    u8* base = OFS(u8*, P, 0x10);
    u8* ent = base + (n * 8 - 8);
    OFS(s32, ent, 4) = a6;
    OFS(s32, ent, 0) = a5;
    return ent;
}
