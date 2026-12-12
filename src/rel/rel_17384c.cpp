// REL unit .text 0x17384C..0x175124: packet handlers over the
// singleton at lbl_1_bss_49064. fn_1_17384C reads a 16/8-bit header
// and creates via slot 0x20 or skips. fn_1_173BA8 allocates a packet
// object through fn_1_16FEA0 when the pool at self->0xC has room and
// ships a type-2 record, else emits three keepalive records.
// fn_1_17461C expires stale list entries through fn_1_175C7C.
// fn_1_174754 walks the pool at self->0x30 dispatching each element
// by fn_1_16D458/fn_1_1749C4 or the fn_1_169D44 attenuation test.
// fn_1_1749C4 writes a type-4 record. fn_1_174FC0 clears used flags.
// fn_1_17502C dispatches array entries through fn_1_175124.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed char s8;
typedef float f32;

extern "C" {
extern void fn_1_169A60(void** out, void* list, void* arg);
extern void fn_1_169A54(void** out, void* list);
extern void fn_1_169C58(void** out, void* list, void* arg);
extern void fn_1_169C4C(void** out, void* list);
extern f32 fn_1_169D44(void* self, void* peer, s32 now, f32 dist);
extern void fn_1_169E50(void* self, void* stream, u32 tag);
extern void fn_1_16B4CC(void* stream, void* arg);
extern void fn_1_16D458(void* self, void* elem, s32 arg);
extern void* fn_1_16FEA0(void* self, void* holder, void* pair, s32 arg3, u32 bits, s32 arg5, s32 arg6);
extern void fn_1_170B24(void* self, void* stream, u8 arg, s32 flag);
extern s32 fn_1_16E3E8(void* self, void* out, u32 len, u32 cap, void* arg, s32 flag);
extern void* fn_1_1716EC(void* self, u16 id);
extern f32 fn_1_17176C(void* self, void* point);
extern void fn_1_175124(void* self, void* entry, void* arg);
extern void fn_1_175C7C(void* self, void* node, s32 arg);
extern u8 fn_1_17851C(s32 arg);
extern void fn_1_1787BC(void* obj, void* stream);
extern char lbl_1_rodata_169F8;
}

struct Rel17384CStream {
    void* f0;
    u8* f4;
    u32 f8;
    u32 fC;
    u32 f10;
};

struct Rel17384CBig {
    u8 pad0[4];
    void* f4;
    u8 pad8[4];
    void* fC;
    void* f10;
    u8 pad14[4];
    Rel17384CStream* f18;
    u8 pad1C[0x9CC];
    s32 f9E8;
    u32 f9EC;
};

extern "C" Rel17384CBig* lbl_1_bss_49064;

struct Rel17384CNode;

struct Rel17384CPool {
    void* f0;
    void* f4;
    Rel17384CNode* f8;
    Rel17384CNode* fC;
    void* f10;
    s32 f14;
    s32 f18;
};

struct Rel17384CWrap {
    u8 pad0[4];
    Rel17384CPool* f4;
    void* f8;
};

struct Rel17384CEntry {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 pad9[7];
    Rel17384CStream* f10;
};

struct Rel17384CObj {
    void* f0;
    u8 f4;
    u8 pad5[3];
    void* f8;
    void* fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u32 f28;
    u8 f2C;
    u8 f2D;
    u8 pad2E[2];
    Rel17384CPool* f30;
    u32 f34;
    s32 f38;
    s32 f3C;
    void* f40;
    u32 f44;
    s32 f48;
    void* f4C;
    u8 pad50[0x38];
    Rel17384CStream* f88;
};

struct Rel17384CNode {
    Rel17384CNode* next;
    Rel17384CNode* prev;
    void* f8;
};

struct Rel17384CElem {
    u8 pad0[8];
    union {
        u32 f8;
        u8 pad8_[2];
        u16 fA;
    };
    u8 fC;
    u8 padD[3];
    u32 f10;
    s32 f14;
    s32 f18;
    u32 f1C;
    u8 pad20[4];
    u8 f24;
    u8 pad25[0x5D];
    u16 f82;
};

typedef void* (*Rel17384CSlot20)(void* obj, u32 arg);
typedef void (*Rel17384CSlotC)(void* obj, void* arg);
typedef void (*Rel17384CSlot24)(void* obj, void* arg);
typedef void (*Rel17384CSlot10)(void* obj, void* arg);
typedef u8 (*Rel17384CSlot10b)(void* obj, void* arg);
typedef u8 (*Rel17384CSlot18)(void* obj);
typedef void* (*Rel17384CSlot14)(void* obj, u32 a, u32 b);
typedef u32 (*Rel17384CSlot14b)(void* obj, u32 arg);
typedef void* (*Rel17384CAlloc)(void* holder, u32 size);
#define REL17384C_ALLOC(holder, size) \
    ((Rel17384CAlloc)(*(void***)holder)[0x1C / 4])(holder, size)

#define REL17384C_READBITS(stream, nbits, out) do { \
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

#define REL17384C_WRITEBITSAT(dst, bitPos, srcPtr, nbits) do { \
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

#define REL17384C_WRITEBITS(dst, srcPtr, nbits) do { \
    if ((dst)->f10 + (nbits) <= (dst)->f8) { \
        REL17384C_WRITEBITSAT(dst, (dst)->f10, srcPtr, nbits); \
        (dst)->f10 += (nbits); \
    } \
} while (0)

#define REL17384C_COPYBITS(dst, src) do { \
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

extern "C" void fn_1_17384C(Rel17384CObj* self, Rel17384CStream* stream) {
    u32 first;
    u32 second;
    void* created;
    REL17384C_READBITS(stream, 16, first);
    REL17384C_READBITS(stream, 8, second);
    created = ((Rel17384CSlot20)(*(void***)self->f8)[0x20 / 4])(self->f8, (u8)second);
    if (created == 0) {
        if (stream->fC + first <= stream->f8) {
            stream->fC += first;
        }
    } else {
        ((Rel17384CSlotC)(*(void***)((char*)created + 4))[0xC / 4])(created, stream);
        ((Rel17384CSlot24)(*(void***)self->f8)[0x24 / 4])(self->f8, created);
    }
}

extern "C" void fn_1_173BA8(Rel17384CObj* self, void* streamArg, void* pairArg) {
    if (self->f4 != 0 && *(Rel17384CPool**)((char*)self->fC + 4) != 0 && (*(Rel17384CPool**)((char*)self->fC + 4))->f18 != (*(Rel17384CPool**)((char*)self->fC + 4))->f14) {
        if (fn_1_17851C((s32)self->f4C) != 0) {
            void* holder = self->f0;
            Rel17384CPool* pool = self->f30;
            u32 bits = (u32)self->f10 * 8;
            s32 poolCount = pool->f18;
            void* pkt = REL17384C_ALLOC(holder, 0xB4);
            Rel17384CStream* out;
            u32 w;
            if (pkt != 0) {
                pkt = fn_1_16FEA0(pkt, holder, pairArg, (s32)streamArg, bits, 4, poolCount);
            }
            {
                Rel17384CPool* list = *(Rel17384CPool**)((char*)self->fC + 4);
                Rel17384CNode* node = (Rel17384CNode*)list->fC;
                list->fC = node->next;
                list->fC->prev = node->prev;
                list->fC->prev->next = list->fC;
                node->f8 = pkt;
                node->next = list->f8;
                node->prev = list->f8->prev;
                list->f8->prev->next = node;
                list->f8->prev = node;
                list->f8 = node;
                list->f14 += 1;
            }
            out = lbl_1_bss_49064->f18;
            fn_1_16B4CC(out, &lbl_1_bss_49064);
            w = 0x02000000;
            REL17384C_WRITEBITS(out, &w, 8);
            fn_1_1787BC(self->f4C, out);
            if ((out->f10 & 7) != 0) {
                u32 t = out->f10 + (8 - (out->f10 & 7));
                if (t <= out->f8) {
                    out->f10 = t;
                }
            }
            fn_1_170B24(pkt, out, self->f2D, 0);
        }
    } else {
        s32 i;
        u32 now = (u32)lbl_1_bss_49064->f9E8;
        u32 swappedNow = (now >> 24) + (((now >> 8) & 0xFF00) + ((now << 8) & 0xFF0000) + (now << 24));
        for (i = 0; i < 3; i++) {
            Rel17384CStream* out = lbl_1_bss_49064->f18;
            u32 w = 0x03000000;
            u32 z = 0;
            fn_1_16B4CC(out, &lbl_1_bss_49064);
            REL17384C_WRITEBITS(out, &w, 8);
            REL17384C_WRITEBITS(out, &z, 8);
            if ((out->f10 & 7) != 0) {
                u32 t = out->f10 + (8 - (out->f10 & 7));
                if (t <= out->f8) {
                    out->f10 = t;
                }
            }
            REL17384C_WRITEBITSAT(out, out->fC + 0x20, &swappedNow, 0x18);
            w = 0xFF000000;
            REL17384C_WRITEBITSAT(out, out->fC + 0x38, &w, 7);
            REL17384C_WRITEBITSAT(out, out->fC + 0x3F, &z, 1);
            REL17384C_WRITEBITSAT(out, out->fC + 0x40, &z, 0x10);
            fn_1_16E3E8(streamArg, out->f4 + (out->fC >> 3),
                        ((out->f10 - out->fC) >> 3) + (((out->f10 - out->fC) & 7) ? 1 : 0),
                        out->f8 >> 3, pairArg, 0);
        }
    }
}

extern "C" void fn_1_17461C(Rel17384CObj* self) {
    Rel17384CWrap* wrap = (Rel17384CWrap*)self->fC;
    s32 now = lbl_1_bss_49064->f9E8;
    void* first;
    void* end;
    void* end2;
    void* end3;
    void* var;
    fn_1_169A60(&first, wrap->f4, lbl_1_bss_49064);
    wrap->f8 = first;
    fn_1_169A54(&end, wrap->f4);
    var = (wrap->f8 == end) ? 0 : *(void**)((char*)wrap->f8 + 8);
    while (var != 0) {
        void* cur;
        if ((u32)(now - *(s32*)((char*)var + 0x14)) > (u32)-0x15A0) {
            fn_1_175C7C(self, var, 1);
        }
        fn_1_169A60(&first, wrap->f4, 0);
        wrap->f8 = first;
        fn_1_169A54(&end, wrap->f4);
        fn_1_169A54(&end2, wrap->f4);
        cur = wrap->f8;
        if (cur == end2) {
            var = 0;
        } else {
            wrap->f8 = *(void**)cur;
            fn_1_169A54(&end3, wrap->f4);
            var = (wrap->f8 == end3) ? 0 : *(void**)((char*)wrap->f8 + 8);
        }
    }
}

extern "C" void fn_1_1749C4(void* mgr, void* elem, Rel17384CStream* stream, u32 now);

extern "C" void fn_1_174754(Rel17384CObj* self, Rel17384CObj* arg1) {
    Rel17384CBig* big = lbl_1_bss_49064;
    Rel17384CStream* stream = big->f18;
    s32 now = big->f9E8;
    u32 now2 = big->f9EC;
    void* first;
    void* end;
    Rel17384CNode* cur;
    fn_1_169C58(&first, self->f30, &lbl_1_bss_49064);
    cur = (Rel17384CNode*)first;
    for (;;) {
        Rel17384CElem* elem;
        fn_1_169C4C(&end, self->f30);
        if (cur == (Rel17384CNode*)end) {
            break;
        }
        elem = (Rel17384CElem*)cur->f8;
        if ((stream->f10 - stream->fC) <= (stream->f8 - 0x200)) {
            if (self->f2C != 0 && *(u32*)((char*)arg1 + 0xC) == (u32)self->f18) {
                fn_1_16D458(big->f4, elem, 1);
            } else if (elem->f24 != 0) {
                if (elem->fC != 0 || (u32)((Rel17384CSlot14b)(*(void***)((char*)big + 0x1C))[0x14 / 4])((char*)big + 0x1C, 0x7D0) < (u32)(0x3E8 / (u32)self->f1C)) {
                    fn_1_1749C4(self, elem, stream, (u32)now);
                }
            } else {
                f32 dist = fn_1_17176C(arg1, (char*)elem + 0x10);
                void* found = fn_1_1716EC(arg1, elem->fA);
                if (found != 0) {
                    ((Rel17384CSlot14b)(*(void***)((char*)found + 4))[0x14 / 4])(found, (u32)(now2 - self->f24));
                }
                if (fn_1_169D44(elem, found, (s32)now, dist) >= *(f32*)((char*)self + 0x28)) {
                    if (found == 0) {
                        void* created = ((Rel17384CSlot14)(*(void***)self->f8)[0x14 / 4])(self->f8, (u8)elem->f8, elem->fA);
                        if (created != 0) {
                            Rel17384CPool* list = (Rel17384CPool*)((char*)arg1 + 0xB0);
                            Rel17384CNode* node = list->fC;
                            list->fC = node->next;
                            list->fC->prev = node->prev;
                            list->fC->prev->next = list->fC;
                            node->f8 = created;
                            node->next = list->f8;
                            node->prev = list->f8->prev;
                            list->f8->prev->next = node;
                            list->f8->prev = node;
                            list->f8 = node;
                            list->f14 += 1;
                            found = created;
                            ((Rel17384CSlot10)(*(void***)((char*)found + 4))[0x10 / 4])(found, elem);
                            *(s32*)((char*)found + 0x18) = now;
                            fn_1_1749C4(self, elem, stream, (u32)now);
                        }
                    } else {
                        ((Rel17384CSlot10)(*(void***)((char*)found + 4))[0x10 / 4])(found, elem);
                        *(s32*)((char*)found + 0x18) = now;
                        fn_1_1749C4(self, elem, stream, (u32)now);
                    }
                }
            }
        }
        cur = cur->next;
    }
}


extern "C" void fn_1_1749C4(void* mgr, void* elem, Rel17384CStream* stream, u32 now) {
    u32 w = 0x04000000;
    u32 savedPos;
    u32 beforeCopy;
    u32 len;
    REL17384C_WRITEBITS(stream, &w, 8);
    savedPos = stream->f10;
    if (savedPos + 0x10 <= stream->f8) {
        stream->f10 = savedPos + 0x10;
    }
    w = (u32)*(s32*)((char*)elem - 8 + 0x10);
    REL17384C_WRITEBITS(stream, &w, 8);
    w = (u32)*(u16*)((char*)elem + 0xA);
    REL17384C_WRITEBITS(stream, &w, 0x10);
    beforeCopy = stream->f10;
    len = stream->f10 - stream->fC;
    fn_1_169E50(elem, stream, now);
    stream->f10 = savedPos;
    w = (stream->f10 - stream->fC) - len;
    REL17384C_WRITEBITS(stream, &w, 0x10);
    stream->f10 = beforeCopy + (stream->f10 - savedPos) + len;
    if ((stream->f10 & 7) != 0) {
        u32 t = stream->f10 + (8 - (stream->f10 & 7));
        if (t <= stream->f8) {
            stream->f10 = t;
        }
    }
    (void)now;
}

extern "C" void fn_1_174FC0(Rel17384CObj* self) {
    void* first;
    void* end;
    Rel17384CNode* cur;
    fn_1_169C58(&first, self->f30, 0);
    cur = (Rel17384CNode*)first;
    for (;;) {
        fn_1_169C4C(&end, self->f30);
        if (cur == (Rel17384CNode*)end) {
            break;
        }
        *(u32*)((char*)cur->f8 + 0xC) = 0;
        cur = cur->next;
    }
}

extern "C" void fn_1_17502C(Rel17384CObj* self, Rel17384CObj* arg1) {
    u32 t4 = *(u16*)((char*)arg1 + 0x82);
    u32 hi = t4 >> 31;
    u32 t0 = (t4 << 28) - hi;
    u32 entryIdx = ((t0 << 4) | (t0 >> 28)) + hi;
    void* entry = *(void**)((char*)arg1 + entryIdx * 4 + 0x40);
    void* stream = lbl_1_bss_49064->f18;
    u32 i;
    for (i = 0; i < self->f44; i++) {
        void* e = *(void**)((char*)self->f40 + i * 4);
        if (((Rel17384CSlot10b)(*(void***)((char*)e + 4))[0x10 / 4])(e, arg1) != 0) {
            if (((Rel17384CSlot18)(*(void***)((char*)e + 4))[0x18 / 4])(e) != 0) {
                fn_1_175124(self, e, entry);
            } else {
                fn_1_175124(self, e, stream);
            }
        }
    }
}
