// ig unit .text 0x800C7D3C-0x800C8CD0: start-up latch (fn_800C7D3C), 22 lazy
// singleton getters that build a table entry once (fn_800C7DB8..fn_800C8544),
// two small table initialisers (fn_800C85A0, fn_800C85F0) and the big helpers
// of the run (fn_800C866C, fn_800C8900, fn_800C8C80).
#include "ig/ig_types.h"

extern "C" void* fn_80054328(void* a, void* b, void* c, int n);
extern "C" void fn_800649C8(void* obj, const char* name, igS32 flags, void* out);
extern "C" void fn_80053568(void* obj, const char* name, void* out);
extern "C" void fn_8006BD54(void* block, void* header);

extern "C" void fn_800D8324(void);
extern "C" void fn_800D715C(void);
extern "C" void fn_800D663C(void);
extern "C" void fn_800CDD20(void);
extern "C" void fn_800CDB08(void);
extern "C" void fn_800BAFFC(void);
extern "C" void fn_800BADFC(void);
extern "C" void fn_800B92A8(void);

extern "C" igU8 lbl_8023AA58[];
extern "C" signed char lbl_8023AA59[];  // static-init guard
extern "C" void* lbl_802329D4;

// Lazy singleton: builds the table at base + a/b/c with n entries once,
// then returns the cached pointer.
#define IG_LAZY_TABLE(NAME, BASE, CACHE, A, B, C, N)                       \
    extern "C" char BASE[];                                                 \
    extern "C" void* CACHE[];                                               \
    extern "C" void* NAME() {                                               \
        char* table = BASE;                                                 \
        if (CACHE[0] == 0)                                                  \
            CACHE[0] = fn_80054328(table + A, table + B, table + C, N);     \
        return CACHE[0];                                                       \
    }

extern "C" void fn_800C7D3C() {
    if (lbl_8023AA59[0] == 0) {
        lbl_8023AA59[0] = 1;
        lbl_8023AA58[0] = 0;
    }
    if (lbl_8023AA58[0] == 0) {
        lbl_8023AA58[0] = 1;
        fn_800D8324();
        fn_800D715C();
        fn_800D663C();
        fn_800CDD20();
        fn_800CDB08();
        fn_800BAFFC();
        fn_800BADFC();
        fn_800B92A8();
    }
}

IG_LAZY_TABLE(fn_800C7DB8, lbl_8020DAB8, lbl_8023AA60, 0x110, 0xE0, 0xF8, 6)
IG_LAZY_TABLE(fn_800C7E14, lbl_8020DBE8, lbl_8023AA68, 0x9D4, 0x804, 0x8EC, 0x3A)
IG_LAZY_TABLE(fn_800C7E70, lbl_8020E5D8, lbl_8023AA70, 0x124, 0xF4, 0x10C, 6)
IG_LAZY_TABLE(fn_800C7ECC, lbl_8020E718, lbl_8023AA78, 0xA0, 0x80, 0x90, 4)
IG_LAZY_TABLE(fn_800C7F28, lbl_8020E7D0, lbl_8023AA80, 0xC4, 0x9C, 0xB0, 5)
IG_LAZY_TABLE(fn_800C7F84, lbl_8020E8B0, lbl_8023AA88, 0xB0, 0x90, 0xA0, 4)
IG_LAZY_TABLE(fn_800C7FE0, lbl_8020E978, lbl_8023AA90, 0x58, 0x48, 0x50, 2)
IG_LAZY_TABLE(fn_800C803C, lbl_8020E9F0, lbl_8023AA98, 0xF8, 0xD0, 0xE4, 5)
IG_LAZY_TABLE(fn_800C8098, lbl_8020EB08, lbl_8023AAA0, 0x520, 0x448, 0x4B4, 0x1B)
IG_LAZY_TABLE(fn_800C80F4, lbl_8020F040, lbl_8023AAA8, 0x15C, 0x12C, 0x144, 6)
IG_LAZY_TABLE(fn_800C8150, lbl_8020F1B8, lbl_8023AAB0, 0x240, 0x1E8, 0x214, 0xB)
IG_LAZY_TABLE(fn_800C81AC, lbl_8020F418, lbl_8023AAB8, 0x134, 0xF4, 0x114, 8)
IG_LAZY_TABLE(fn_800C8208, lbl_8020F568, lbl_8023AAC0, 0x48, 0x38, 0x40, 2)
IG_LAZY_TABLE(fn_800C8264, lbl_8020F5C8, lbl_8023AAC8, 0x160, 0x120, 0x140, 8)
IG_LAZY_TABLE(fn_800C82C0, lbl_8020F748, lbl_8023AAD0, 0x5C, 0x44, 0x50, 3)
IG_LAZY_TABLE(fn_800C831C, lbl_8020F7B8, lbl_8023AAD8, 0x144, 0x104, 0x124, 8)
IG_LAZY_TABLE(fn_800C8378, lbl_8020F918, lbl_8023AAE0, 0x14C, 0x10C, 0x12C, 8)
IG_LAZY_TABLE(fn_800C83D4, lbl_8020FA80, lbl_8023AAE8, 0x54, 0x44, 0x4C, 2)
IG_LAZY_TABLE(fn_800C8430, lbl_8020FAE8, lbl_8023AAF0, 0x9C, 0x84, 0x90, 3)
IG_LAZY_TABLE(fn_800C848C, lbl_8020FBA8, lbl_8023AAF8, 0x48, 0x38, 0x40, 2)
IG_LAZY_TABLE(fn_800C84E8, lbl_8020FC08, lbl_8023AB00, 0xC0, 0x90, 0xA8, 6)
IG_LAZY_TABLE(fn_800C8544, lbl_8020FCD8, lbl_8023AB08, 0x68, 0x50, 0x5C, 3)

extern "C" char lbl_8020FD58[];
extern "C" void* lbl_8023AB40;

extern "C" void fn_800C85A0() {
    fn_800649C8(lbl_802329D4, lbl_8020FD58, 0x80, &lbl_802329D4);
    fn_80053568(lbl_8023AB40, lbl_8020FD58, &lbl_8023AB40);
}

// Copies a shared string reference into the object at +0x58: takes a count on
// the new one, drops the count on the old one (freeing it at zero).
extern "C" void fn_800C85F0(void* self, void** src) {
    void* p = *src;
    if (p)
        ((igU32*)p)[-1]++;
    void* old = *(void**)((char*)self + 0x58);
    if (old) {
        igU32* h = (igU32*)((char*)old - 8);
        if (--h[1] == 0)
            fn_8006BD54((void*)h[0], h);
    }
    *(void**)((char*)self + 0x58) = *src;
}

// Scales an index by a float factor (bias lbl_801E7330) and clamps it to n - 1.
extern "C" float lbl_801E7330;

extern "C" igS32 fn_800C8C80(igS32 x, igS32 n, float scale) {
    igS32 v = (igS32)((float)x * scale + lbl_801E7330);
    if (v >= n)
        v = n - 1;
    return v;
}

// Copy-assign of the engine object at self from other (flag: also deep-copy the
// buffer at +0x34 and the object at +0x44). Field offsets are the retail ones.
extern "C" igU32 fn_80046988(igS32 size);
extern "C" void* fn_8004679C(void* memory);
extern "C" void* fn_800468DC(void* pool, const char* text);
extern "C" void* fn_8005A688(void* self, igU32 size, igU32 align);
extern "C" void* fn_8005A8B4(void* self);
extern "C" void fn_800B9AB8(void* a, void* b, igS32 c);
extern "C" void* fn_800B9F00(void* pool);
extern "C" void fn_8004B2E0(void* p);
extern "C" void fn_800590E4(void* p);
extern "C" void* lbl_802333A8;
extern "C" void* memcpy(void*, const void*, unsigned long);

#define IG_W(p, off) (*(igU32*)((igU8*)(p) + (off)))

// Drops one reference of an engine object (count in the low 23 bits of +4).
static inline void releaseRef(void* o) {
    if (o) {
        igU32* r = (igU32*)o;
        r[1] = r[1] - 1;
        if (!(r[1] & 0x7FFFFF))
            fn_800590E4(o);
    }
}

extern "C" void fn_800C866C(void* self, void* other, igU8 flag) {
    if (other == self) {
        if (*((igU8*)self + 0x3C) == 0 && flag != 0 && IG_W(self, 0x34) != 0) {
            void* nb = fn_8005A688(self, IG_W(self, 0x30), 0x80);
            memcpy(nb, (void*)IG_W(self, 0x34), IG_W(self, 0x30));
            *((igU8*)self + 0x3C) = 1;
            IG_W(self, 0x34) = (igU32)nb;
        }
        return;
    }
    IG_W(self, 0x08) = IG_W(other, 0x08);
    IG_W(self, 0x0C) = IG_W(other, 0x0C);
    IG_W(self, 0x10) = IG_W(other, 0x10);
    IG_W(self, 0x14) = IG_W(other, 0x14);
    IG_W(self, 0x18) = IG_W(other, 0x18);
    IG_W(self, 0x2C) = IG_W(other, 0x2C);
    *((igU8*)self + 0x50) = *((igU8*)other + 0x50);

    void* src58 = (void*)IG_W(other, 0x58);
    void* local = 0;
    if (src58 != 0) {
        if (lbl_802333A8 == 0) {
            void* p = (void*)fn_80046988(0x10);
            void* v = 0;
            if (p)
                v = fn_8004679C(p);
            lbl_802333A8 = v;
        }
        local = fn_800468DC(lbl_802333A8, (const char*)src58);
    }
    fn_800C85F0(self, &local);
    if (local != 0) {
        igU32* h = (igU32*)((igU8*)local - 8);
        if (--h[1] == 0)
            fn_8006BD54((void*)h[0], h);
    }

    IG_W(self, 0x30) = IG_W(other, 0x30);
    IG_W(self, 0x4C) = IG_W(other, 0x4C);
    IG_W(self, 0x40) = IG_W(other, 0x40);
    IG_W(self, 0x1C) = IG_W(other, 0x1C);
    IG_W(self, 0x20) = IG_W(other, 0x20);
    IG_W(self, 0x24) = IG_W(other, 0x24);
    IG_W(self, 0x28) = IG_W(other, 0x28);
    IG_W(self, 0x48) = IG_W(other, 0x48);
    IG_W(self, 0x54) = IG_W(other, 0x54);

    if (IG_W(self, 0x34) != 0 && *((igU8*)self + 0x3C) != 0)
        fn_8004B2E0((void*)IG_W(self, 0x34));
    IG_W(self, 0x34) = 0;

    if (IG_W(self, 0x44) != 0) {
        igU32* o = (igU32*)IG_W(self, 0x44);
        if ((--o[1] & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
    IG_W(self, 0x44) = 0;

    if ((flag & 0xFF) == 0)
        return;
    if (IG_W(other, 0x34) != 0) {
        IG_W(self, 0x34) = (igU32)fn_8005A688(self, IG_W(self, 0x30), 0x80);
        *((igU8*)self + 0x3C) = 1;
        memcpy((void*)IG_W(self, 0x34), (void*)IG_W(other, 0x34), IG_W(self, 0x30));
    }
    if (IG_W(other, 0x44) != 0) {
        void* pool = fn_8005A8B4(self);
        if (IG_W(self, 0x44) != 0) {
            igU32* o = (igU32*)IG_W(self, 0x44);
            if ((--o[1] & 0x7FFFFF) == 0)
                fn_800590E4(o);
        }
        IG_W(self, 0x44) = (igU32)fn_800B9F00(pool);
        fn_800B9AB8((void*)IG_W(self, 0x44), (void*)IG_W(other, 0x44), 1);
    }
}

extern "C" void* fn_800CC6E4(void* pool);
extern "C" void* fn_800CD18C(void* pool);
extern "C" igS32 fn_800CCE90(igS32 mode);
extern "C" igU8 fn_800C93D8(void* self, igS32 fmt, void* src);
extern "C" void fn_800CB130(void* self, igS32 fmt, igU32 width, igU32 height, igS32* size, igS32* out10,
                            igS32* stride);

typedef void (*CopyFromFn)(void* self, void* src, igS32 flag);

// Sum of the per-channel bit counts of an image; a low 3 bits set means the
// pixel is not a whole number of bytes.
static inline igU32 pixelBits(void* img) {
    return IG_W(img, 0x1C) + IG_W(img, 0x20) + IG_W(img, 0x24) + IG_W(img, 0x28) + IG_W(img, 0x48) +
           IG_W(img, 0x40) + IG_W(img, 0x54);
}

// Makes self a w x h copy of the rectangle of src at (x, y). Images with
// non-byte pixels are first converted through a temporary and converted back.
extern "C" void fn_800C8900(void* self, void* src, igS32 x, igS32 y, igS32 w, igS32 h) {
    void* tmp = 0;
    void* conv = fn_800CD18C(fn_8005A8B4(self));
    if (pixelBits(src) & 7) {
        tmp = fn_800CC6E4(fn_8005A8B4(self));
        if (!fn_800C93D8(tmp, fn_800CCE90((igS32)IG_W(src, 0x2C)), src)) {
            releaseRef(conv);
            releaseRef(tmp);
            return;
        }
        ((CopyFromFn)(*(void***)self)[0x50 / 4])(self, tmp, 0);
    } else {
        ((CopyFromFn)(*(void***)self)[0x50 / 4])(self, src, 0);
    }

    void* s = src;
    if (tmp)
        s = tmp;
    IG_W(self, 0x08) = w;
    IG_W(self, 0x0C) = h;
    igS32 size, out10, stride;
    fn_800CB130(self, (igS32)IG_W(self, 0x2C), IG_W(self, 0x08), IG_W(self, 0x0C), &size, &out10, &stride);
    IG_W(self, 0x30) = size;
    IG_W(self, 0x10) = out10;
    IG_W(self, 0x4C) = stride;
    IG_W(self, 0x34) = (igU32)fn_8005A688(self, IG_W(self, 0x30), 0x80);
    *((igU8*)self + 0x3C) = 1;

    igU8* row = (igU8*)IG_W(s, 0x34) + y * (igS32)IG_W(s, 0x4C) + x * ((igS32)pixelBits(s) >> 3);
    igU8* dst = (igU8*)IG_W(self, 0x34);
    for (igS32 i = 0; i < h; i++) {
        memcpy(dst, row, IG_W(self, 0x4C));
        row += IG_W(s, 0x4C);
        dst += IG_W(self, 0x4C);
    }

    if (IG_W(src, 0x44) != 0) {
        void* pool = fn_8005A8B4(self);
        releaseRef((void*)IG_W(self, 0x44));
        IG_W(self, 0x44) = (igU32)fn_800B9F00(pool);
        fn_800B9AB8((void*)IG_W(self, 0x44), (void*)IG_W(src, 0x44), 1);
    }
    if (pixelBits(src) & 7)
        fn_800C93D8(self, (igS32)IG_W(src, 0x2C), self);
    releaseRef(conv);
    releaseRef(tmp);
}
