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

extern "C" void* fn_1_16FEA0(Rel16FEA0Obj* self, void* holder, Rel16FEA0Stream* pairSrc, s32 arg3, u32 arg4, s32 arg5, s32 arg6) {
    u32 i;
    self->f0 = holder;
    self->f4 = *(s32*)pairSrc;
    self->f8 = *(u16*)((char*)pairSrc + 4);
    self->fC = arg3;
    self->f10 = 0;
    self->f18 = 0;
    self->f1C = 0;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
    self->f34 = 0;
    self->f38 = -1;
    self->f80 = 0;
    self->f82 = 0;
    self->f84 = 0;
    self->f88 = 0;
    self->f8C = 0;
    self->f90 = 0;
    self->f94 = 0;
    self->f98 = 0;
    self->f9C = 0;
    self->fA0 = 0;
    self->fA4 = 0;
    self->fA8 = 0;
    for (i = 0; i < 16; i++) {
        Rel16FEA0Stream* s = (Rel16FEA0Stream*)REL16FEA0_ALLOC(holder, 0x14);
        if (s != 0) {
            u32 rounded;
            s->f0 = holder;
            s->f8 = arg4;
            rounded = arg4;
            if ((rounded & 7) != 0) {
                rounded += 8 - (rounded & 7);
            }
            s->f4 = (u8*)REL16FEA0_ALLOC(holder, rounded >> 3);
            memset(s->f4, 0, rounded >> 3);
            s->fC = 0;
            s->f10 = 0;
        }
        self->f40[i] = s;
    }
    {
        Rel16FEA0Pool* pool = (Rel16FEA0Pool*)REL16FEA0_ALLOC(holder, 0x1C);
        if (pool != 0) {
            Rel16FEA0BuildPool(pool, holder, arg5);
        }
        self->fAC = pool;
    }
    {
        Rel16FEA0Pool* pool = (Rel16FEA0Pool*)REL16FEA0_ALLOC(holder, 0x1C);
        if (pool != 0) {
            Rel16FEA0BuildPool(pool, holder, arg6);
        }
        self->fB0 = pool;
    }
    self->f14 = lbl_1_bss_49064->f9E8;
    return self;
}

extern "C" void* fn_1_17020C(Rel16FEA0Obj* self, s16 arg1) {
    if (self != 0) {
        Rel16FEA0Pool* pool;
        void* first;
        void* end;
        void* end2;
        Rel16FEA0Node* cur;
        s32 i;
        pool = self->fB0;
        if (pool != 0) {
            fn_1_16AFA4(&first, pool);
            cur = (Rel16FEA0Node*)first;
            for (;;) {
                fn_1_16AF98(&end, pool);
                if (cur == (Rel16FEA0Node*)end) {
                    break;
                }
                fn_1_16AF98(&end2, pool);
                if (cur != (Rel16FEA0Node*)end2) {
                    Rel16FEA0Node* tmp = cur;
                    Rel16FEA0Node* next = tmp->next;
                    if (tmp == *(Rel16FEA0Node**)((char*)pool + 8)) {
                        *(Rel16FEA0Node**)((char*)pool + 8) = next;
                    }
                    tmp->next->prev = tmp->prev;
                    tmp->prev->next = tmp->next;
                    tmp->next = *(Rel16FEA0Node**)((char*)pool + 0xC);
                    tmp->prev = (*(Rel16FEA0Node**)((char*)pool + 0xC))->prev;
                    (*(Rel16FEA0Node**)((char*)pool + 0xC))->prev->next = tmp;
                    (*(Rel16FEA0Node**)((char*)pool + 0xC))->prev = tmp;
                    *(Rel16FEA0Node**)((char*)pool + 0xC) = tmp;
                    *(s32*)((char*)pool + 0x14) -= 1;
                    cur = next;
                }
            }
            REL16FEA0_FREE2C(pool->f0, pool->f4);
        }
        REL16FEA0_FREE2C(pool->f0, pool);
        pool = self->fAC;
        if (pool != 0) {
            void* pfirst;
            void* pend;
            void* pend2;
            Rel16FEA0Node* pcur;
            fn_1_169C58(&pfirst, pool, 0);
            pcur = (Rel16FEA0Node*)pfirst;
            for (;;) {
                fn_1_169C4C(&pend, pool);
                if (pcur == (Rel16FEA0Node*)pend) {
                    break;
                }
                fn_1_169C4C(&pend2, pool);
                if (pcur != (Rel16FEA0Node*)pend2) {
                    Rel16FEA0Node* tmp = pcur;
                    Rel16FEA0Node* next = tmp->next;
                    if (tmp == *(Rel16FEA0Node**)((char*)pool + 8)) {
                        *(Rel16FEA0Node**)((char*)pool + 8) = next;
                    }
                    tmp->next->prev = tmp->prev;
                    tmp->prev->next = tmp->next;
                    tmp->next = *(Rel16FEA0Node**)((char*)pool + 0xC);
                    tmp->prev = (*(Rel16FEA0Node**)((char*)pool + 0xC))->prev;
                    (*(Rel16FEA0Node**)((char*)pool + 0xC))->prev->next = tmp;
                    (*(Rel16FEA0Node**)((char*)pool + 0xC))->prev = tmp;
                    *(Rel16FEA0Node**)((char*)pool + 0xC) = tmp;
                    *(s32*)((char*)pool + 0x14) -= 1;
                    pcur = next;
                }
            }
            REL16FEA0_FREE2C(pool->f0, pool->f4);
        }
        REL16FEA0_FREE2C(pool->f0, pool);
        for (i = 15; i >= 0; i--) {
            Rel16FEA0Stream* s = self->f40[i];
            if (s != 0) {
                REL16FEA0_FREE2C(s->f0, s->f4);
            }
            REL16FEA0_FREE2C(s->f0, s);
        }
        if (arg1 > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" s32 fn_1_170480(Rel16FEA0Obj* self, Rel16FEA0Stream* stream, s32 argPass) {
    u32 type;
    u32 field24;
    u32 field7;
    u32 bit1;
    u32 field16;
    u32 total = stream->f10 - stream->fC;
    self->f14 = lbl_1_bss_49064->f9E8;
    REL16FEA0_READBITS(stream, 8, type);
    if (type != 1) {
        stream->f10 = 0;
        stream->fC = 0;
        return 0;
    }
    REL16FEA0_READBITS(stream, 0x18, field24);
    if (self->f28 != 0) {
        fn_1_16A238((char*)self + 0x88, (s32)(total >> 3), (s32)(field24 + self->f24), argPass);
    }
    REL16FEA0_READBITS(stream, 7, field7);
    {
        u32 pos = stream->fC;
        if (pos + 1 > stream->f10) {
            bit1 = 0;
        } else {
            stream->fC = pos + 1;
            bit1 = ((1 << (pos & 7)) & stream->f4[pos >> 3]) != 0;
        }
    }
    REL16FEA0_READBITS(stream, 0x10, field16);
    {
        u32 combined = (field24 << 8) | field7;
        u32 prev = (u32)self->f1C;
        int mismatch = 0;
        if (self->f28 != 0) {
            if (combined <= prev) {
                if ((u32)(prev - combined) >= 0x7FFFFFFF) {
                    mismatch = 1;
                }
            } else {
                if ((u32)(combined - prev) > 0x7FFFFFFF) {
                    mismatch = 1;
                }
            }
        }
        if (mismatch) {
            self->f98 += 1;
            stream->f10 = 0;
            stream->fC = 0;
            return 0;
        }
    }
    self->f1C = (s32)((field24 << 8) | field7);
    if ((u16)field16 > (u16)self->f80) {
        self->f80 = (u16)field16;
    }
    self->f10 = (s32)bit1;
    return (s32)(total - 0x38);
}

extern "C" void fn_1_171C30(Rel16FEA0Obj* self, u32 code, u32 byteArg);

extern "C" void fn_1_170B24(Rel16FEA0Obj* self, Rel16FEA0Stream* stream, u8 arg2, s32 arg3) {
    Rel16FEA0Big* big = lbl_1_bss_49064;
    u32 now = big->f9E8;
    if ((stream->f10 - stream->fC) > 0x50 || (u32)(now - self->f20) > 0x7D0 || arg2 != 0) {
        u32 swapped;
        u32 seq;
        u32 flag;
        u32 w;
        if (now != (u32)self->f20) {
            self->f18 = 0;
        }
        swapped = (now >> 24) + (((now >> 8) & 0xFF00) + ((now << 8) & 0xFF0000) + (now << 24));
        REL16FEA0_WRITEBITSAT(stream, stream->fC + 0x20, &swapped, 0x18);
        seq = self->f18;
        self->f18 = (u8)(seq + 1);
        swapped = (seq >> 24) + (((seq >> 8) & 0xFF00) + ((seq << 8) & 0xFF0000) + (seq << 24));
        REL16FEA0_WRITEBITSAT(stream, stream->fC + 0x38, &swapped, 7);
        flag = (arg2 == 0) ? (u32)-1 : 0;
        REL16FEA0_WRITEBITSAT(stream, stream->fC + 0x3F, &flag, 1);
        w = self->f84;
        swapped = (w >> 24) + (((w >> 8) & 0xFF00) + ((w << 8) & 0xFF0000) + (w << 24));
        REL16FEA0_WRITEBITSAT(stream, stream->fC + 0x40, &swapped, 0x10);
        fn_1_16E3E8((void*)(long)self->fC, stream->f4 + (stream->fC >> 3),
                    ((stream->f10 - stream->fC) >> 3) + (((stream->f10 - stream->fC) & 7) ? 1 : 0),
                    stream->f8 >> 3, (char*)self + 4, arg3);
        fn_1_16A2A0((char*)self + 0x88, (u32)((stream->f10 - stream->fC) >> 3));
        self->f20 = (s32)now;
    }
    stream->f10 = 0;
    stream->fC = 0;
}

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
    fn_1_170B24(self, stream, (u8)byteArg, 1);
    self->f38 = (s32)code;
    self->f3C = (s32)now;
}

extern "C" void fn_1_171094(Rel16FEA0Obj* self, Rel16FEA0Stream* stream) {
    u16 idx = (u16)self->f80;
    while (idx != (u16)self->f82) {
        u32 t6 = idx;
        u32 hi = t6 >> 31;
        u32 t0 = (t6 << 28) - hi;
        u32 entryIdx = ((t0 << 4) | (t0 >> 28)) + hi;
        Rel16FEA0Stream* entry = *(Rel16FEA0Stream**)((char*)self + entryIdx * 4 + 0x40);
        u32 w = 0x0B000000;
        u32 val;
        REL16FEA0_WRITEBITS(stream, &w, 8);
        val = idx + 1;
        w = (val >> 24) + (((val >> 8) & 0xFF00) + ((val << 8) & 0xFF0000) + (val << 24));
        REL16FEA0_WRITEBITS(stream, &w, 0x10);
        val = entry->f10 - entry->fC;
        w = (val >> 24) + (((val >> 8) & 0xFF00) + ((val << 8) & 0xFF0000) + (val << 24));
        REL16FEA0_WRITEBITS(stream, &w, 0x10);
        REL16FEA0_COPYBITS(stream, entry);
        idx += 1;
    }
}

extern "C" s32 fn_1_171680(Rel16FEA0Obj* self) {
    u16 t5 = (u16)self->f82;
    u32 hi = t5 >> 31;
    u32 t0 = (t5 << 28) - hi;
    u32 entryIdx = ((t0 << 4) | (t0 >> 28)) + hi;
    Rel16FEA0Stream* entry = *(Rel16FEA0Stream**)((char*)self + entryIdx * 4 + 0x40);
    if ((entry->f10 - entry->fC) != 0) {
        if (t5 == (u16)-2) {
            return 0;
        }
        self->f82 = (u32)(u16)(t5 + 1);
        return self->f82 != self->f80;
    }
    return 1;
}

extern "C" void* fn_1_1716EC(Rel16FEA0Obj* self, u16 id) {
    void* first;
    void* end;
    Rel16FEA0Node* cur;
    fn_1_16AFA4(&first, self->fB0);
    cur = (Rel16FEA0Node*)first;
    for (;;) {
        fn_1_16AF98(&end, self->fB0);
        if (cur == (Rel16FEA0Node*)end) {
            return 0;
        }
        if (id == *(u16*)((char*)cur->f8 + 8)) {
            return cur->f8;
        }
        cur = cur->next;
    }
}

extern "C" f32 fn_1_17176C(Rel16FEA0Obj* self, f32* point) {
    f32 best = 3.4028235e38f;
    void* first;
    void* end;
    Rel16FEA0Node* cur;
    f32 px = point[1];
    f32 py = point[0];
    f32 pz = point[2];
    fn_1_169C58(&first, self->fAC, &lbl_1_rodata_169F8);
    cur = (Rel16FEA0Node*)first;
    for (;;) {
        Rel16FEA0Elem* e;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 d;
        fn_1_169C4C(&end, self->fAC);
        if (cur == (Rel16FEA0Node*)end) {
            break;
        }
        e = (Rel16FEA0Elem*)cur->f8;
        dx = e->f18 - pz;
        dy = e->f10 - py;
        dz = e->f14 - px;
        d = (dz * dz) + ((dy * dy) + (dx * dx));
        if (best < d) {
            d = best;
        }
        best = d;
        cur = cur->next;
    }
    return best;
}

extern "C" void fn_1_171950(Rel16FEA0Obj* self, void* arg1);

extern "C" void fn_1_171868(Rel16FEA0Obj* self, void* arg1) {
    void* t = (void*)(u32)self->f38;
    if ((t == (void*)7 || t == (void*)9) && (u32)(lbl_1_bss_49064->f9E8 - self->f3C) > 0x3E8) {
        fn_1_171C30(self, (u32)t, (u32)(unsigned long)arg1);
    }
    if (self->f38 == 10 && (u32)(lbl_1_bss_49064->f9E8 - self->f3C) > 0x2710) {
        fn_1_171950(self, arg1);
    }
}

extern "C" void fn_1_171908(Rel16FEA0Obj* self) {
    fn_1_16E650((void*)(long)self->fC);
    fn_1_16A2B0((char*)self + 0x88, lbl_1_bss_49064->f9E8);
}

extern "C" void fn_1_171950(Rel16FEA0Obj* self, void* arg1) {
    u32 now = lbl_1_bss_49064->f9E8;
    fn_1_171C30(self, 7, (u32)(unsigned long)arg1);
    self->f2C = (s32)now;
    self->f30 = 0x3B9ACA00;
    self->f34 = 0;
}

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
