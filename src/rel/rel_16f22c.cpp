// REL unit .text 0x16F22C..0x16F268 (unit 0x16F22C..0x16F22C in the
// split table is 0x16F22C..0x16F268 for the first function; see the
// unit header below): stream slot table helpers over the singleton
// at lbl_1_bss_49064. fn_1_16F22C runs the expiry sweep fn_1_16FE14
// then the header writer fn_1_16F5EC on the lbl_1_bss_490B0 pair.
// fn_1_16F268 reads a slot word. fn_1_16F29C finds/reuses a slot via
// fn_1_16F4E0, stamps the pair and time from fn_1_177758, bit-copies
// the source stream in and marks the slot used. fn_1_16F5EC writes
// a session header (zero byte, copied stream, timestamp pokes at
// fixed bit offsets) into the singleton stream and ships it through
// fn_1_16E3E8. fn_1_16FE14 expires slots older than 0xBB8.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed char s8;

extern "C" {
extern void fn_1_16B4CC(void* stream);
extern s32 fn_1_16E3E8(void* self, void* out, u32 len, u32 cap, void* pair, s32 flag);
extern void fn_1_177758(void* obj, void* stream, s32* out);
extern void fn_1_1783D0(void* obj, void* stream);
}

struct Rel16F22CStream {
    void* f0;
    u8* f4;
    u32 f8;
    u32 fC;
    u32 f10;
};

struct Rel16F22CSub {
    u8 pad0[0x3C];
    void* f3C;
};

struct Rel16F22CBig {
    u8 pad0[4];
    Rel16F22CSub* f4;
    u8 pad8[4];
    Rel16F22CSub* fC;
    void* f10;
    u8 pad14[4];
    Rel16F22CStream* f18;
    u8 pad1C[0x9CC];
    s32 f9E8;
    s32 f9EC;
};

extern "C" Rel16F22CBig* lbl_1_bss_49064;

struct Rel16F22CPair {
    u32 f0;
    u16 f4;
};

extern "C" Rel16F22CPair lbl_1_bss_490B0;

struct Rel16F22CRecord {
    u8 pad0[4];
    u32 f4;
    u16 f8;
    s32 fC;
    Rel16F22CStream* f10;
};

struct Rel16F22CEntry {
    Rel16F22CRecord* f0;
    s32 f4;
    u8 f8;
    u8 pad9[3];
};

struct Rel16F22CTable {
    u8 pad0[4];
    Rel16F22CEntry* f4;
    u32 f8;
};

struct Rel16F22CSelf {
    u8 pad0[0xC];
    Rel16F22CStream* fC;
    u8 f10;
    s32 f14;
};

typedef void* (*Rel16F22CAlignFn)(void* stream);

#define REL16F22C_WRITEBITSAT(dst, bitPos, srcPtr, nbits) do { \
    u32 dstPos_ = (bitPos); \
    u32 srcPos_ = 0; \
    u32 remaining_ = (nbits); \
    const u8* src_ = (const u8*)(srcPtr); \
    while (remaining_ != 0) { \
        u32 srcOff_ = srcPos_ & 7; \
        u32 dstOff_ = dstPos_ & 7; \
        u32 srcRoom_ = 8 - srcOff_; \
        u32 dstRoom_ = 8 - dstOff_; \
        u32 chunk_ = dstRoom_; \
        u32 dstIdx_ = dstPos_ >> 3; \
        u8 byte_; \
        if (remaining_ < srcRoom_) { \
            srcRoom_ = remaining_; \
        } \
        if (srcRoom_ < chunk_) { \
            chunk_ = srcRoom_; \
        } \
        if (chunk_ == 8) { \
            (dst)->f4[dstIdx_] = 0; \
        } else { \
            (dst)->f4[dstIdx_] = (u8)((dst)->f4[dstIdx_] & ~(((1 << chunk_) - 1) << dstOff_)); \
        } \
        if (chunk_ == 8) { \
            byte_ = src_[srcPos_ >> 3]; \
        } else { \
            byte_ = (u8)(((1 << chunk_) - 1) & (src_[srcPos_ >> 3] >> srcOff_)); \
        } \
        srcPos_ += chunk_; \
        dstPos_ += chunk_; \
        (dst)->f4[dstIdx_] = (u8)((dst)->f4[dstIdx_] | (byte_ << dstOff_)); \
        remaining_ -= chunk_; \
    } \
} while (0)

#define REL16F22C_COPYBITS(dst, src) do { \
    u32 count_ = (src)->f10 - (src)->fC; \
    u32 dstPos_ = (dst)->f10; \
    u32 srcPos_ = (src)->fC & 7; \
    u32 remaining_ = count_; \
    if ((dstPos_ + count_) <= (dst)->f8) { \
        if ((dstPos_ & 7) == 0 && (srcPos_ & 7) == 0 && (count_ >> 3) != 0) { \
            u32 nbytes_ = count_ >> 3; \
            u32 i_; \
            for (i_ = 0; i_ < nbytes_; i_++) { \
                (dst)->f4[(dstPos_ >> 3) + i_] = (src)->f4[((src)->fC >> 3) + i_]; \
            } \
            dstPos_ += nbytes_ * 8; \
            srcPos_ += nbytes_ * 8; \
            remaining_ = count_ & 7; \
        } \
        while (remaining_ != 0) { \
            u32 srcOff_ = srcPos_ & 7; \
            u32 dstOff_ = dstPos_ & 7; \
            u32 srcRoom_ = 8 - srcOff_; \
            u32 dstRoom_ = 8 - dstOff_; \
            u32 chunk_ = dstRoom_; \
            u32 dstIdx_ = dstPos_ >> 3; \
            u8 byte_; \
            if (remaining_ < srcRoom_) { \
                srcRoom_ = remaining_; \
            } \
            if (srcRoom_ < chunk_) { \
                chunk_ = srcRoom_; \
            } \
            if (chunk_ == 8) { \
                (dst)->f4[dstIdx_] = 0; \
            } else { \
                (dst)->f4[dstIdx_] = (u8)((dst)->f4[dstIdx_] & ~(((1 << chunk_) - 1) << dstOff_)); \
            } \
            if (chunk_ == 8) { \
                byte_ = (src)->f4[((src)->fC >> 3) + (srcPos_ >> 3)]; \
            } else { \
                byte_ = (u8)(((1 << chunk_) - 1) & ((src)->f4[((src)->fC >> 3) + (srcPos_ >> 3)] >> srcOff_)); \
            } \
            srcPos_ += chunk_; \
            dstPos_ += chunk_; \
            (dst)->f4[dstIdx_] = (u8)((dst)->f4[dstIdx_] | (byte_ << dstOff_)); \
            remaining_ -= chunk_; \
        } \
        (dst)->f10 += count_; \
    } \
} while (0)

#define REL16F22C_WRITE8(dst, srcWord) do { \
    u32 dstPos_ = (dst)->f10; \
    if (dstPos_ + 8 <= (dst)->f8) { \
        REL16F22C_WRITEBITSAT(dst, dstPos_, srcWord, 8); \
        (dst)->f10 += 8; \
    } \
} while (0)

extern "C" s32 fn_1_16F4E0(Rel16F22CTable* table, Rel16F22CPair* pair) {
    s32 best = -1;
    u32 bestAge = 0;
    u32 i;
    for (i = 0; i < table->f8; i++) {
        Rel16F22CEntry* e = (Rel16F22CEntry*)((char*)table->f4 + i * 0xC);
        if (e->f8 != 0) {
            if (e->f0->f4 == pair->f0 && e->f0->f8 == pair->f4) {
                return (s32)i;
            }
        }
        if (e->f8 == 0) {
            if (best == -1 || ((Rel16F22CEntry*)((char*)table->f4 + best * 0xC))->f8 != 0) {
                best = (s32)i;
                bestAge = (u32)-1;
            }
        } else {
            u32 age = (u32)(lbl_1_bss_49064->f9E8 - e->f4);
            if (age > bestAge) {
                best = (s32)i;
                bestAge = age;
            }
        }
    }
    return best;
}

extern "C" void fn_1_16F5EC(Rel16F22CSelf* self, Rel16F22CPair* pair) {
    Rel16F22CBig* big = lbl_1_bss_49064;
    s32 now = big->f9E8;
    if (self->f10 != 0) {
        Rel16F22CStream* stream;
        u32 zero = 0;
        u32 swapped;
        bool equal = false;
        if (pair->f0 == lbl_1_bss_490B0.f0 && pair->f4 == lbl_1_bss_490B0.f4) {
            equal = true;
        }
        if (equal && (u32)(now - self->f14) < 0x5DC) {
            return;
        }
        stream = big->f18;
        fn_1_16B4CC(stream);
        REL16F22C_WRITE8(stream, &zero);
        fn_1_1783D0(*(void**)((char*)big->fC + 0x4C), stream);
        REL16F22C_COPYBITS(stream, self->fC);
        if ((stream->f10 & 7) != 0) {
            u32 t = stream->f10 + (8 - (stream->f10 & 7));
            if (t <= stream->f8) {
                stream->f10 = t;
            }
        }
        swapped = (now >> 24) + (((now >> 8) & 0xFF00) + ((now << 8) & 0xFF0000) + (now << 24));
        REL16F22C_WRITEBITSAT(stream, stream->fC + 0x20, &swapped, 0x18);
        REL16F22C_WRITEBITSAT(stream, stream->fC + 0x38, &zero, 7);
        REL16F22C_WRITEBITSAT(stream, stream->fC + 0x3F, &zero, 1);
        REL16F22C_WRITEBITSAT(stream, stream->fC + 0x40, &zero, 0x10);
        fn_1_16E3E8(big->f10, stream->f4 + (stream->fC >> 3),
                    ((stream->f10 - stream->fC) >> 3) + ((stream->f10 - stream->fC) & 7 ? 1 : 0),
                    stream->f8 >> 3, pair, 0);
        self->f14 = now;
    }
}

extern "C" void fn_1_16FE14(Rel16F22CTable* table) {
    u32 i;
    s32 now = lbl_1_bss_49064->f9E8;
    for (i = 0; i < table->f8; i++) {
        Rel16F22CEntry* e = (Rel16F22CEntry*)((char*)table->f4 + i * 0xC);
        if (e->f8 != 0 && (u32)(now - e->f4) >= 0xBB8) {
            e->f8 = 0;
        }
    }
}

extern "C" void fn_1_16F22C(Rel16F22CTable* self) {
    fn_1_16F5EC((Rel16F22CSelf*)self, &lbl_1_bss_490B0);
    fn_1_16FE14(self);
}

extern "C" s32 fn_1_16F268(Rel16F22CTable* self, u32 arg1) {
    Rel16F22CEntry* e;
    if (arg1 >= self->f8) {
        return 0;
    }
    e = (Rel16F22CEntry*)((char*)self->f4 + arg1 * 0xC);
    if (e->f8 == 0) {
        return 0;
    }
    return (s32)e->f0;
}

extern "C" void fn_1_16F29C(Rel16F22CTable* self, Rel16F22CStream* arg1, Rel16F22CPair* arg2) {
    s32 stamp;
    s32 idx;
    Rel16F22CEntry* e;
    fn_1_177758(lbl_1_bss_49064->f4->f3C, arg1, &stamp);
    idx = fn_1_16F4E0(self, arg2);
    if (idx == -1) {
        arg1->f10 = 0;
        arg1->fC = 0;
        return;
    }
    s32 now = lbl_1_bss_49064->f9E8;
    Rel16F22CRecord* rec = ((Rel16F22CEntry*)((char*)self->f4 + idx * 0xC))->f0;
    rec->f4 = arg2->f0;
    rec->f8 = arg2->f4;
    rec->fC = stamp;
    rec->f10->f10 = 0;
    rec->f10->fC = 0;
    REL16F22C_COPYBITS(rec->f10, arg1);
    arg1->f10 = 0;
    arg1->fC = 0;
    e = (Rel16F22CEntry*)((char*)self->f4 + idx * 0xC);
    e->f8 = 1;
    e = (Rel16F22CEntry*)((char*)self->f4 + idx * 0xC);
    e->f4 = now;
}
