// Runtime unit .text 0x80006EF0..0x80007500 (retail fn_80006EF0, fn_80006FAC,
// fn_80007024, dtor_8000711C, fn_800071D4, fn_800072D4): CodeWarrior array
// new/delete helpers (16-byte cookie {elem size, count}), a dynamic array
// destructor, and a wildcard matcher. Equivalent, not matching: the EH cleanup
// paths of the array constructors (the dtor argument of fn_80007024 and
// fn_800071D4) are never taken on the normal path and are not reproduced.

typedef unsigned char u8;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

extern "C" void fn_80006E00(void* p);   // delete (fn_80006B40 body)

// Array of elements with a destructor and a growable count (dtor_8000711C).
struct DynArrayHdr {
    u8* base;              // 0x00
    u32 size;              // 0x04: element size
    u32 max;               // 0x08
    void (*dtor)(void*, s16); // 0x0C
    u32 count;             // 0x10
};

// Array delete. The cookie sits 16 bytes before the elements. Elements are
// destroyed from the last one back to the first, then the block is released;
// dealloc gets the block size only when flags != 0 (retail leaves it undefined).
extern "C" void fn_80006EF0(u8* p, void (*dtor)(void*, s16), void (*dealloc)(void*, u32), s16 flags) {
    if (!p) return;
    u32 size = *(u32*)(p - 0x10);
    u32 count = *(u32*)(p - 0xC);
    u8* end = p + size * count;
    if (dtor) {
        for (u32 i = 0; i < count; i++) {
            end -= size;
            dtor(end, -1);
        }
    }
    if (dealloc) {
        if (flags) dealloc(p - 0x10, size * count + 0x10);
        else dealloc(p - 0x10, 0);
    }
}

// Destroys count elements from the end of the array, without a cookie.
extern "C" void fn_80006FAC(u8* p, void (*dtor)(void*, s16), u32 size, u32 count) {
    u8* end = p + size * count;
    while (count != 0) {
        end -= size;
        dtor(end, -1);
        count--;
    }
}

// Constructs count elements in order with ctor(elem, 1). dtor is only the EH
// cleanup in retail and is unused here.
extern "C" void fn_80007024(u8* base, void (*ctor)(void*, s16), void (*dtor)(void*, s16), u32 size, u32 count) {
    (void)dtor;
    u8* p = base;
    for (u32 i = 0; i < count; i++) {
        ctor(p, 1);
        p += size;
    }
}

// Destroys the live elements of a DynArrayHdr from the end, then deletes it
// when flags > 0. Returns self (dtor convention).
extern "C" void* dtor_8000711C(DynArrayHdr* self, s16 flags) {
    if (self) {
        if (self->count < self->max && self->dtor) {
            u8* end = self->base + self->size * self->count;
            while (self->count != 0) {
                end -= self->size;
                self->dtor(end, -1);
                self->count--;
            }
        }
        if (flags > 0) fn_80006E00(self);
    }
    return self;
}

// Array new: writes the cookie {size, count} into the first 8 bytes of buf,
// constructs the elements with ctor(elem, 1) and returns the element base.
extern "C" u8* fn_800071D4(u8* buf, void (*ctor)(void*, s16), void (*dtor)(void*, s16), u32 size, u32 count) {
    (void)dtor;
    if (!buf) return 0;
    *(u32*)(buf + 0) = size;
    *(u32*)(buf + 4) = count;
    u8* base = buf + 0x10;
    if (ctor) {
        u8* p = base;
        for (u32 i = 0; i < count; i++) {
            ctor(p, 1);
            p += size;
        }
    }
    return base;
}

// Wildcard matcher. Pattern tokens: 'P' prefixes with optional 'C', 'V' and a
// final 'v' (a match when the subject starts with 'P' or '*'); '*' and '!'
// are literal in the subject and split numbered fields, the number between
// the second and third '!' is stored in *out. Control flow follows retail
// block by block; the subject and pattern are both read up to their NUL
// (retail runs past a missing terminator).
extern "C" s32 fn_800072D4(const char* s, const char* p, s32* out) {
    const char* r3 = s;   // subject cursor
    const char* r6;       // pattern cursor
    signed char sc = 0;
    signed char pc = 0;
    s32 num = 0;

    *out = 0;
    if (!p) return 1;

    r6 = p;
    if (*p == 'P') {
        r6 = p + 1;
        if (*r6 == 'C') r6++;
        if (*r6 == 'V') r6++;
        if (*r6 == 'v' && (*s == 'P' || *s == '*')) return 1;
        r6 = p;
    }

L_80007348:
    sc = (signed char)*r3;
    if (sc == '*' || sc == '!') goto L_80007368;
    goto L_80007498;

L_80007368:
    sc = (signed char)*r3++;
    pc = (signed char)*r6++;
    if (sc != pc) return 0;

L_80007390:
    pc = (signed char)*r6++;
    sc = (signed char)*r3;
    if (sc != pc) goto L_800073F0;
    r3++;
    if (sc != '!') goto L_80007390;
    num = 0;
    goto L_800073D8;

L_800073D8:
    // Digits up to the next '!' (or NUL) form the number.
    while ((signed char)*r3 != '!' && *r3 != 0) {
        num = num * 10 + ((signed char)*r3 - 0x30);
        r3++;
    }
    *out = num;
    return 1;

L_800073F0:
    // Skip the subject past two '!' fields, then restart the pattern at p + 1.
    for (int field = 0; field < 2; field++) {
        while (*r3 != 0) {
            char c = *r3++;
            if (c == '!') break;
        }
    }
    if (*r3 == 0) return 0;
    r6 = p + 1;
    goto L_80007390;

L_80007498:
    sc = (signed char)*r3;
    if (sc == 'P' || sc == 'R') goto L_800074B0;
    goto L_800074E0;

L_800074B0:
    pc = (signed char)*r6;
    if (sc == pc) goto L_8000742C;
    goto L_800074E0;

L_8000742C:
    pc = (signed char)*++r6;
    r3++;
    if (pc == 'C') {
        if (*r3 == 'C') r3++;
        r6++;
    }
    // L_80007450
    sc = (signed char)*r3;
    if (sc == 'C') return 0;
    if (*r6 == 'V') {
        if (sc == 'V') r3++;
        r6++;
    }
    // L_80007484
    if (*r3 == 'V') return 0;
    goto L_80007498;

L_800074E0:
    for (;;) {
        sc = (signed char)*r3;
        pc = (signed char)*r6;
        if (sc != pc) return 0;
        if (sc == 0) return 1;
        r3++;
        r6++;
    }
}
