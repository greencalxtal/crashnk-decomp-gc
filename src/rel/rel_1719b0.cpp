// Only .text 0x1719B0..0x171F68; the neighbours live in other units.
// REL unit .text 0x16FEA0..0x171F98: packet stream processing over
// the singleton at lbl_1_bss_49064. fn_1_16FEA0 builds a packet
// object (16 stream slots at +0x40, two node pools). fn_1_17020C
// tears it down. fn_1_170480 parses a packet header (type byte must
// be 1, then 24/7/1/16-bit fields with a sequence-window check) and
// fn_1_170B24 writes the reply header (timestamp split across fixed
// bit offsets, sequence byte, flag bit) shipping via fn_1_16E3E8.
// fn_1_171094 appends queued entries, fn_1_171680 reports more
// pending, fn_1_1716EC finds a pool element by id, fn_1_17176C finds
// the nearest element to a point, fn_1_171868/fn_1_171908/fn_1_171950
// are timer-driven sends through fn_1_171C30, and fn_1_1719B0 adapts
// the send interval from incoming packets.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef signed char s8;
typedef float f32;

extern "C" {
extern void fn_1_169A60(void** out, void* list);
extern void fn_1_169A54(void** out, void* list);
extern void fn_1_169C58(void** out, void* list, void* arg);
extern void fn_1_169C4C(void** out, void* list);
extern void fn_1_16A238(void* self, s32 a, s32 b, s32 c);
extern void fn_1_16A2A0(void* self, u32 a);
extern void fn_1_16A2B0(void* self, s32 arg);
extern void fn_1_16AF98(void** out, void* list);
extern void fn_1_16AFA4(void** out, void* list);
extern void fn_1_16B4CC(void* stream, void* arg);
extern s32 fn_1_16E3E8(void* self, void* out, u32 len, u32 cap, void* pair, s32 flag);
extern void fn_1_16E650(void* obj);
extern void fn_80006E00(void* obj);
extern void* memset(void* dst, s32 value, u32 n);
extern char lbl_1_rodata_169F8;
}

struct Rel16FEA0Stream {
    void* f0;
    u8* f4;
    u32 f8;
    u32 fC;
    u32 f10;
};

struct Rel16FEA0Big {
    u8 pad0[4];
    void* f4;
    u8 pad8[4];
    void* fC;
    void* f10;
    u8 pad14[4];
    Rel16FEA0Stream* f18;
    u8 pad1C[0x9CC];
    s32 f9E8;
    u32 f9EC;
};

extern "C" Rel16FEA0Big* lbl_1_bss_49064;

struct Rel16FEA0Pool {
    void* f0;
    void* f4;
    void* f8;
    void* fC;
    void* f10;
    s32 f14;
    s32 f18;
};

struct Rel16FEA0Obj {
    void* f0;
    s32 f4;
    u16 f8;
    u16 padA;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 f28;
    u8 pad29[3];
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    Rel16FEA0Stream* f40[16];
    u16 f80;
    u16 f82;
    u32 f84;
    u32 f88;
    u32 f8C;
    u32 f90;
    u32 f94;
    u32 f98;
    u32 f9C;
    u32 fA0;
    u32 fA4;
    u32 fA8;
    Rel16FEA0Pool* fAC;
    Rel16FEA0Pool* fB0;
};

struct Rel16FEA0Node {
    Rel16FEA0Node* next;
    Rel16FEA0Node* prev;
    void* f8;
};

struct Rel16FEA0Elem {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
};

typedef void* (*Rel16FEA0Alloc)(void* holder, u32 size);
typedef void (*Rel16FEA0Free2C)(void* holder, void* arg);
#define REL16FEA0_ALLOC(holder, size) \
    ((Rel16FEA0Alloc)(*(void***)holder)[0x1C / 4])(holder, size)
#define REL16FEA0_FREE2C(holder, arg) \
    ((Rel16FEA0Free2C)(*(void***)holder)[0x2C / 4])(holder, arg)

#define REL16FEA0_READBITS(stream, nbits, out) do { \
    u32 dstPos_ = 0; \
    u32 srcPos_ = (stream)->fC; \
    u32 remaining_ = (nbits); \
    u32 local_ = 0; \
    u8* dstBytes_ = (u8*)&local_; \
    if (srcPos_ + (nbits) > (stream)->f10) { (out) = 0; break; } \
    if ((srcPos_ & 7) == 0 && ((nbits) >> 3) != 0) { \
        u32 nbytes_ = (nbits) >> 3; \
        u32 i_; \
        for (i_ = 0; i_ < nbytes_; i_++) { \
            dstBytes_[i_] = (stream)->f4[(srcPos_ >> 3) + i_]; \
        } \
        srcPos_ += nbytes_ * 8; \
        dstPos_ += nbytes_ * 8; \
        remaining_ = (nbits) & 7; \
    } \
    while (remaining_ != 0) { \
        u32 srcOff_ = srcPos_ & 7; \
        u32 dstOff_ = dstPos_ & 7; \
        u32 srcRoom_ = 8 - srcOff_; \
        u32 dstRoom_ = 8 - dstOff_; \
        u32 chunk_ = dstRoom_; \
        u32 dstIdx_ = dstPos_ >> 3; \
        u8 byte_; \
        if (remaining_ < srcRoom_) { srcRoom_ = remaining_; } \
        if (srcRoom_ < chunk_) { chunk_ = srcRoom_; } \
        if (chunk_ == 8) { \
            dstBytes_[dstIdx_] = 0; \
        } else { \
            dstBytes_[dstIdx_] = (u8)(dstBytes_[dstIdx_] & ~(((1 << chunk_) - 1) << dstOff_)); \
        } \
        if (chunk_ == 8) { \
            byte_ = (stream)->f4[srcPos_ >> 3]; \
        } else { \
            byte_ = (u8)(((1 << chunk_) - 1) & ((stream)->f4[srcPos_ >> 3] >> srcOff_)); \
        } \
        srcPos_ += chunk_; \
        dstPos_ += chunk_; \
        dstBytes_[dstIdx_] = (u8)(dstBytes_[dstIdx_] | (byte_ << dstOff_)); \
        remaining_ -= chunk_; \
    } \
    (stream)->fC += (nbits); \
    (out) = (local_ >> 24) + (((local_ >> 8) & 0xFF00) + ((local_ << 8) & 0xFF0000) + (local_ << 24)); \
} while (0)

#define REL16FEA0_WRITEBITSAT(dst, bitPos, srcPtr, nbits) do { \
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
        if (remaining_ < srcRoom_) { srcRoom_ = remaining_; } \
        if (srcRoom_ < chunk_) { chunk_ = srcRoom_; } \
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

#define REL16FEA0_WRITEBITS(dst, srcPtr, nbits) do { \
    if ((dst)->f10 + (nbits) <= (dst)->f8) { \
        REL16FEA0_WRITEBITSAT(dst, (dst)->f10, srcPtr, nbits); \
        (dst)->f10 += (nbits); \
    } \
} while (0)

#define REL16FEA0_COPYBITS(dst, src) do { \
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
            if (remaining_ < srcRoom_) { srcRoom_ = remaining_; } \
            if (srcRoom_ < chunk_) { chunk_ = srcRoom_; } \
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

static void Rel16FEA0BuildPool(Rel16FEA0Pool* pool, void* holder, s32 count) {
    char* base;
    char* node;
    s32 i;
    s32 off;
    pool->f0 = holder;
    pool->f18 = count;
    pool->f14 = 0;
    pool->f4 = REL16FEA0_ALLOC(holder, (count + 2) * 0xC);
    base = (char*)pool->f4;
    pool->f10 = base;
    *(void**)base = base;
    *(void**)(base + 4) = base;
    pool->f8 = base;
    i = 1;
    off = 0xC;
    for (;;) {
        if (!(i < count + 2)) {
            break;
        }
        i++;
        node = base + off;
        *(void**)node = node + 0xC;
        off += 0xC;
        *(void**)(node + 4) = node - 0xC;
    }
    *(void**)(base + 0x10) = base + count * 0xC + 0xC;
    *(void**)(base + count * 0xC + 0xC) = base + 0xC;
    pool->fC = base + 0xC;
}

extern "C" void* fn_1_16FEA0(Rel16FEA0Obj* self, void* holder, Rel16FEA0Stream* pairSrc, s32 arg3, u32 arg4, s32 arg5, s32 arg6);

extern "C" void* fn_1_17020C(Rel16FEA0Obj* self, s16 arg1);

extern "C" s32 fn_1_170480(Rel16FEA0Obj* self, Rel16FEA0Stream* stream, s32 argPass);

extern "C" void fn_1_171C30(Rel16FEA0Obj* self, u32 code, u32 byteArg);

extern "C" void fn_1_170B24(Rel16FEA0Obj* self, Rel16FEA0Stream* stream, u32 arg2, s32 arg3);

extern "C" void fn_1_171C30(Rel16FEA0Obj* self, u32 code, u32 byteArg) {
    Rel16FEA0Stream* stream = lbl_1_bss_49064->f18;
    u32 now = lbl_1_bss_49064->f9E8;
    u32 swapped;
    fn_1_16B4CC(stream, &lbl_1_bss_49064);
    swapped = (code >> 24) + (((code >> 8) & 0xFF00) + ((code << 8) & 0xFF0000) + (code << 24));
    REL16FEA0_WRITEBITS(stream, &swapped, 8);
    swapped = (now >> 24) + (((now >> 8) & 0xFF00) + ((now << 8) & 0xFF0000) + (now << 24));
    REL16FEA0_WRITEBITS(stream, &swapped, 0x20);
    if ((stream->f10 & 7) != 0) {
        u32 t = stream->f10 + (8 - (stream->f10 & 7));
        if (t <= stream->f8) {
            stream->f10 = t;
        }
    }
    fn_1_170B24(self, stream, byteArg, 1);
    self->f38 = (s32)code;
    self->f3C = (s32)now;
}

extern "C" void fn_1_171094(Rel16FEA0Obj* self, Rel16FEA0Stream* stream);

extern "C" s32 fn_1_171680(Rel16FEA0Obj* self);

extern "C" void* fn_1_1716EC(Rel16FEA0Obj* self, u16 id);

extern "C" f32 fn_1_17176C(Rel16FEA0Obj* self, f32* point);

extern "C" void fn_1_171950(Rel16FEA0Obj* self, void* arg1);

extern "C" void fn_1_171868(Rel16FEA0Obj* self, void* arg1);

extern "C" void fn_1_171908(Rel16FEA0Obj* self);

extern "C" void fn_1_171950(Rel16FEA0Obj* self, void* arg1);

extern "C" void fn_1_1719B0(Rel16FEA0Obj* self, s32 arg1, Rel16FEA0Stream* arg3) {
    u32 value;
    u32 now = (u32)lbl_1_bss_49064->f9E8;
    REL16FEA0_READBITS(arg3, 0x20, value);
    switch (arg1) {
    case 7:
        self->f2C = (s32)now;
        fn_1_171C30(self, (u32)(arg1 + 1), (u32)(unsigned long)arg3);
        break;
    default: {
        u32 delta = now - (u32)self->f2C;
        if (delta < (u32)self->f30) {
            self->f30 = (s32)delta;
            self->f24 = (s32)((u32)self->f2C - (value - (delta >> 1)));
        }
        fn_1_171C30(self, (u32)(arg1 + 1), (u32)(unsigned long)arg3);
        break;
    }
    case 10:
        self->f38 = 10;
        if (self->f34 < 2) {
            fn_1_171C30(self, 7, (u32)(unsigned long)arg3);
            self->f2C = (s32)now;
        }
        break;
    }
    if (arg1 == 9 || arg1 == 10) {
        self->f34 += 1;
        if (self->f34 >= 3) {
            self->f34 = 0;
            self->f30 = 0x3B9ACA00;
            self->f28 = 1;
        }
    }
}
