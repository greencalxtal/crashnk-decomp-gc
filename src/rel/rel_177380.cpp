// REL unit .text 0x177380..0x177674 (card 758, cold, VV core / ring output).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): fn_1_177380 looks the payload
// up by key (fn_1_176D70) and fn_1_1773F0 appends to its ring buffer six bytes
// of the key, a 4-byte big-endian length and the data. Retail writes the
// length through a stack word (native big-endian); this writes its bytes
// explicitly, so the stream stays big-endian on any host.

typedef unsigned char u8;
typedef unsigned long u32;

#define B(p, off) ((u8*)(p) + (off))
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern void* lbl_1_bss_49068;

extern "C" {
void* fn_1_176D70(void* mgr, const void* key);
void* memcpy(void*, const void*, unsigned long);
}

// Appends n bytes to the ring at obj+4 (buffer +4, size +8, write pos +0xC),
// wrapping at the end like retail: a second copy starts at the buffer head.
static void ringWrite(void* obj, const u8* src, u32 n) {
    void* ring = A<void*>(obj, 4);
    u32 size = A<u32>(ring, 8);
    u32 pos = A<u32>(obj, 0xC);
    u32 first = size - pos;
    if (first > n) {
        first = n;
    }
    memcpy(B(A<void*>(ring, 4), pos), src, first);
    pos += first;
    A<u32>(obj, 0xC) = (pos >= size) ? 0 : pos;

    u32 rest = n - first;
    if (rest != 0) {
        memcpy(B(A<void*>(ring, 4), A<u32>(obj, 0xC)), src + first, rest);
        A<u32>(obj, 0xC) += rest;
    }
}

// Writes the record for payload p: key bytes c[0..5], big-endian length b,
// then the b data bytes a. c is the payload's key at self+0x8C.
extern "C" void fn_1_1773F0(void* p, const u8* a, u32 b, const u8* c) {
    void* obj = A<void*>(p, 0x94);
    ringWrite(obj, c, 4);
    ringWrite(obj, c + 4, 2);
    u8 len[4] = {(u8)(b >> 24), (u8)(b >> 16), (u8)(b >> 8), (u8)b};
    ringWrite(obj, len, 4);
    ringWrite(obj, a, b);
}

extern "C" u32 fn_1_177380(void* self, const u8* a, u32 b, void* unused, const void* key) {
    void* p = fn_1_176D70(lbl_1_bss_49068, key);
    if (p == 0) {
        return 0;
    }
    fn_1_1773F0(p, a, b, (const u8*)self + 0x8C);
    return 1;
}
