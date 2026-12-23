// Only .text 0x16B2A4..0x16BA30; the neighbours live in other units.
// REL unit .text 0x16AFB0..0x16BF0C: packet build/ship helpers over
// the singleton at lbl_1_bss_49064. fn_1_16AFB0 allocates a packet
// node (pair from fn_1_1789D0 overwritten by lbl_1_bss_490A8, stream
// object with a zeroed 0x200-bit buffer) and hands it to fn_1_16B130,
// which ships it through fn_1_16FEA0 into the list at self->0x10
// (move-to-front relink), notifies slot 0xC, writes an 8-bit header
// record via fn_1_16B2A4 (fn_1_16B4CC reset + fn_1_1778AC +
// fn_1_170B24) and stamps the state. fn_1_16B4CC resets a stream
// and writes a 6-byte header (three zero bytes, 0x01, two skipped).
// fn_1_16BA30 writes three type/code records (0x03, byte-swapped
// code), notifies slot 0x10, pulls the shipped node out of the list
// and frees it through fn_1_17020C/slot 0x2C.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void fn_1_169A60(void** out, void* list);
extern void fn_1_169A54(void** out, void* list);
extern void fn_1_16CD24(void* obj);
extern void* fn_1_16FEA0(void* a, void* b, void* c, s32 d, s32 e, s32 f, void* g);
extern void fn_1_170B24(void* node, void* stream, s32 a, s32 b);
extern void fn_1_17020C(void* node, s32 arg);
extern s32 fn_1_17789C(void* a, s32 b, void* c);
extern void fn_1_1778AC(void* a, void* stream);
extern void fn_1_1789D0(void* out);
extern void* memset(void* dst, s32 value, u32 n);
}

struct Rel16AFB0Pair {
    s32 f0;
    u16 f4;
};

extern "C" Rel16AFB0Pair lbl_1_bss_490A8;

struct Rel16AFB0Stream {
    void* f0;        // 0x00 holder
    u8* f4;          // 0x04 byte buffer
    u32 f8;          // 0x08 capacity in bits
    u32 fC;          // 0x0C read bit position
    u32 f10;         // 0x10 write bit position
    u8 pad14[4];
    void* f18;       // 0x18
};

struct Rel16AFB0Node1030 {
    void* f0;        // 0x00 holder
    s32 f4;          // 0x04
    u16 f8;          // 0x08
    u16 padA;
    s32 fC;          // 0x0C
    Rel16AFB0Stream* f10;   // 0x10 stream object
};

struct Rel16AFB0Sub {
    u8 pad0[0x4C];
    void* f4C;       // 0x4C
};

struct Rel16AFB0Big {
    u8 pad0[4];
    void* f4;
    u8 pad8[4];
    Rel16AFB0Sub* fC;
    s32 f10;
    u8 pad14[4];
    Rel16AFB0Stream* f18;
    u8 pad1C[0x9CC];
    s32 f9E8;
    s32 f9EC;
};

extern "C" Rel16AFB0Big* lbl_1_bss_49064;

struct Rel16AFB0ListNode {
    Rel16AFB0ListNode* next;
    Rel16AFB0ListNode* prev;
    s32 f8;
};

struct Rel16AFB0List {
    void* f0;
    void* f4;
    Rel16AFB0ListNode* f8;
    Rel16AFB0ListNode* fC;
    u8 pad10[4];
    s32 f14;
};

struct Rel16AFB0Wrap {
    void* f0;
    Rel16AFB0List* f4;
    void* f8;
};

struct Rel16AFB0Mgr {
    void* f0;        // 0x00 holder
    s32 f4;          // 0x04 state
    s32 f8;          // 0x08
    void* fC;        // 0x0C slotC object
    Rel16AFB0Wrap* f10;   // 0x10
    s32 f14;         // 0x14
    s32 f18;         // 0x18
    u8 pad1C[4];
    s32 f20;         // 0x20
    u8 pad24[8];
    Rel16AFB0Stream* f2C;   // 0x2C
    u32 f30;         // 0x30
    u32 f34;         // 0x34
    u8 pad38[4];
    void* f3C;       // 0x3C
};

typedef void* (*Rel16AFB0Alloc)(void* holder, u32 size);
typedef void (*Rel16AFB0Free2C)(void* holder, void* arg);
typedef void (*Rel16AFB0SlotC5)(void* obj, s32 a, void* b, void* c, void* d);
typedef void (*Rel16AFB0Slot10)(void* obj, void* arg);
#define REL16AFB0_ALLOC(holder, size) \
    ((Rel16AFB0Alloc)(*(void***)holder)[0x1C / 4])(holder, size)
#define REL16AFB0_FREE2C(holder, arg) \
    ((Rel16AFB0Free2C)(*(void***)holder)[0x2C / 4])(holder, arg)

extern "C" void fn_1_16B4CC(Rel16AFB0Stream* stream);

#define REL16AFB0_WRITE8(dst, srcWord) do { \
    u32 dstPos_ = (dst)->f10; \
    if (dstPos_ + 8 <= (dst)->f8) { \
        const u8* src_ = (const u8*)(srcWord); \
        u32 srcPos_ = 0; \
        u32 remaining_ = 8; \
        if ((dstPos_ & 7) == 0) { \
            (dst)->f4[dstPos_ >> 3] = src_[0]; \
            dstPos_ += 8; \
            srcPos_ = 8; \
            remaining_ = 0; \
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
                byte_ = src_[srcPos_ >> 3]; \
            } else { \
                byte_ = (u8)(((1 << chunk_) - 1) & (src_[srcPos_ >> 3] >> srcOff_)); \
            } \
            srcPos_ += chunk_; \
            dstPos_ += chunk_; \
            (dst)->f4[dstIdx_] = (u8)((dst)->f4[dstIdx_] | (byte_ << dstOff_)); \
            remaining_ -= chunk_; \
        } \
        (dst)->f10 += 8; \
    } \
} while (0)

#define REL16AFB0_RESET(stream) do { \
    u32 v0_ = 0; \
    u32 v1_ = 0; \
    u32 v2_ = 0; \
    u32 v3_ = 0x01000000; \
    (stream)->f10 = 0; \
    (stream)->fC = 0; \
    REL16AFB0_WRITE8(stream, &v0_); \
    REL16AFB0_WRITE8(stream, &v1_); \
    REL16AFB0_WRITE8(stream, &v2_); \
    REL16AFB0_WRITE8(stream, &v3_); \
    if ((stream)->f10 + 0x30 <= (stream)->f8) { \
        (stream)->f10 += 0x30; \
    } \
} while (0)

static void* Rel16AFB0Advance(Rel16AFB0Wrap* wrap) {
    void* first;
    void* probe;
    void* cur;
    fn_1_169A60(&first, wrap->f4);
    wrap->f8 = first;
    fn_1_169A54(&probe, wrap->f4);
    cur = wrap->f8;
    if (cur == probe) {
        return 0;
    }
    return *(void**)((char*)cur + 8);
}

extern "C" void fn_1_16B2A4(Rel16AFB0Mgr* self) {
    void* var = Rel16AFB0Advance(self->f10);
    if (var != 0) {
        Rel16AFB0Stream* stream = lbl_1_bss_49064->f18;
        u32 hdr = 0x01000000;
        fn_1_16B4CC(stream);
        REL16AFB0_WRITE8(stream, &hdr);
        fn_1_1778AC(self->f3C, stream);
        if ((stream->f10 & 7) != 0) {
            u32 t = stream->f10 + (8 - (stream->f10 & 7));
            if (t <= stream->f8) {
                stream->f10 = t;
            }
        }
        fn_1_170B24(var, stream, 0, 0);
    }
}

extern "C" void fn_1_16B4CC(Rel16AFB0Stream* stream) {
    REL16AFB0_RESET(stream);
}

extern "C" void fn_1_16BA30(Rel16AFB0Mgr* self, u32 arg1);

extern "C" void fn_1_16B130(Rel16AFB0Mgr* self, Rel16AFB0Node1030* node, void* unused);

extern "C" void fn_1_16AFB0(Rel16AFB0Mgr* self);
