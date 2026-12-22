// REL unit .text 0x26C48..0x26EC0 (Input and controls): four functions over
// the 8-entry control table at obj+0x0 (0x70-byte entries). Each entry has a
// pointer at +0x20, a count at +0x84, flags at +0x88/+0x89 and a 0x18-byte
// sub-record array at +0x34/+0x38. The iterator (fn_1_26B3C/fn_1_269A0/
// fn_1_269AC) is a 0x10-byte record: container, cursor, filter, kind.
//
// EQUIVALENT, not matching (see the equivalents log): same calls, argument
// values, offsets, vtable slots and branch structure as the retail disassembly
// build/GCNE7D/main_rel/asm/auto/tu_026c48.s. Register allocation and the
// frame layout differ.
//
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed int s32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_48F78;

void* fn_1_136A10(void* a, s32 b);
void* fn_1_2AA68(void* a, void* b);
void fn_1_2C680(void* a, s32 b, s32 c, void* d, void* e);
void fn_1_2667C(void);
void fn_1_16981C(void*, void*, s32);
char* fn_1_13A368(char* dst, const char* src, s32 n);
void fn_1_26B3C(void* out, void* container, s32 mask, s32 kind);
void fn_1_269A0(void* out, void* container);
void fn_1_269AC(void* container, void* it);

// fn_1_26C48 (0x26C48, 300 bytes): resolve the cached handle (lbl_967C), copy
// it to obj+0x8, clear obj+0x3EC, then walk the eight entries and call
// fn_1_2C680 for every sub-record of each active entry.
void fn_1_26C48(void* obj) {
    void* h = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    if (lbl_1_bss_967C == 0) {
        void** vt = *(void***)h;
        void* x = ((void* (*)(void*, s32))vt[0x1C / 4])(h, 0x134);
        if (x != 0) {
            x = fn_1_2AA68(x, h);
        }
        lbl_1_bss_967C = x;
    }
    P(obj, 0x8) = lbl_1_bss_967C;
    B(obj, 0x3EC) = 0;

    for (s32 i = 0; i < 8; i++) {
        u8* e = (u8*)obj + i * 0x70;
        if (P(e, 0x20) == 0 || B(e, 0x88) == 0) {
            continue;
        }
        for (s32 k = 0; k < W(e, 0x84); k++) {
            u8* r = e + k * 0x18;
            void* f = 0;
            if (B(e, 0x89) == 0) {
                f = P(r, 0x38);
            }
            fn_1_2C680(P(obj, 0x8), k, i, f, P(r, 0x34));
        }
    }
}

// fn_1_26D74 (0x26D74, 228 bytes): iterate the container at obj+0x3A4 with
// the iterator, call the vtable slot 0x14 of each cursor's object, then
// reset obj+0x8, obj+0x3EC and each active entry's count and flags.
void fn_1_26D74(void* obj) {
    u8 it[0x10];
    fn_1_26B3C(it, P(obj, 0x3A4), -1, 0xFF);

    for (;;) {
        void* end;
        fn_1_269A0(&end, P(it, 0));
        if (P(it, 4) == end) {
            break;
        }
        void* o = P(P(it, 4), 8);
        void** vt = (void**)P(o, 4);
        ((void (*)(void*))vt[0x14 / 4])(o);
        fn_1_269AC(P(obj, 0x3A4), it);
    }

    fn_1_2667C();
    P(obj, 0x8) = 0;
    B(obj, 0x3EC) = 0;
    for (s32 i = 0; i < 8; i++) {
        u8* e = (u8*)obj + i * 0x70;
        if (P(e, 0x20) != 0) {
            W(e, 0x84) = 0;
            B(e, 0x88) = 0;
            B(e, 0x89) = 0;
        }
    }
}

// fn_1_26E58 (0x26E58, 64 bytes): when entry idx has a pointer at +0x20,
// release lbl_48F78 through fn_1_16981C.
void fn_1_26E58(void* obj, s32 idx, s32 arg2) {
    u8* e = (u8*)obj;
    e += idx * 0x70;
    if (*(void**)(e + 0x20) != 0) {
        fn_1_16981C(lbl_1_bss_48F78, *(void**)(e + 0x20), arg2);
    }
}

// fn_1_26E98 (0x26E98, 40 bytes): copy 0x10 bytes from src (r4, passed
// through unchanged in retail) into obj+0xC.
void fn_1_26E98(void* obj, const char* src) {
    fn_1_13A368((char*)obj + 0xC, src, 0x10);
}
}
