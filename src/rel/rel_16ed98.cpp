// REL unit .text 0x16ED98..0x16F22C: builds an array of arg2 stream
// objects (each an 0x14 node with an fn_1_1789D0 pair at +4 and a
// zeroed 0x200-bit stream at +0x10) plus a spare stream object at
// +0xC, optionally bit-copies arg3's stream contents into the spare,
// and publishes itself at lbl_1_bss_49064+8.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed char s8;

extern "C" {
extern void fn_1_1789D0(void* out);
extern void* memset(void* dst, s32 value, u32 n);
}

struct Rel16ED98Big {
    u8 pad0[8];
    void* f8;
};

extern "C" Rel16ED98Big* lbl_1_bss_49064;

struct Rel16ED98Stream {
    void* f0;
    u8* f4;
    u32 f8;
    u32 fC;
    u32 f10;
};

struct Rel16ED98Node {
    void* f0;
    s32 f4;
    u16 f8;
    u16 padA;
    s32 fC;
    Rel16ED98Stream* f10;
};

struct Rel16ED98Obj {
    void* f0;
    void* f4;
    u32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
};

typedef void* (*Rel16ED98Alloc)(void* holder, u32 size);
#define REL16ED98_ALLOC(holder, size) \
    ((Rel16ED98Alloc)(*(void***)holder)[0x1C / 4])(holder, size)


#define REL16ED98_COPYBITS(dst_, src_) do { \
    u32 count = src_->f10 - src_->fC;\
    u32 dstPos_;\
    u32 srcPos_;\
    u32 remaining_;\
    if ((dst_->f10 + count) > dst_->f8) {\
        break;\
    }\
    dstPos_ = dst_->f10;\
    srcPos_ = src_->fC & 7;\
    remaining_ = count;\
    if ((dstPos_ & 7) == 0 && (srcPos_ & 7) == 0 && (count >> 3) != 0) {\
        u32 nbytes = count >> 3;\
        u32 i;\
        for (i = 0; i < nbytes; i++) {\
            dst_->f4[(dstPos_ >> 3) + i] = src_->f4[(src_->fC >> 3) + i];\
        }\
        dstPos_ += nbytes * 8;\
        srcPos_ += nbytes * 8;\
        remaining_ = count & 7;\
    }\
    while (remaining_ != 0) {\
        u32 srcOff = srcPos_ & 7;\
        u32 dstOff = dstPos_ & 7;\
        u32 srcRoom = 8 - srcOff;\
        u32 dstRoom = 8 - dstOff;\
        u32 chunk = dstRoom;\
        u32 dstIdx;\
        u8 byte;\
        if (remaining_ < srcRoom) {\
            srcRoom = remaining_;\
        }\
        if (srcRoom < chunk) {\
            chunk = srcRoom;\
        }\
        dstIdx = dstPos_ >> 3;\
        if (chunk == 8) {\
            dst_->f4[dstIdx] = 0;\
        } else {\
            dst_->f4[dstIdx] = (u8)(dst_->f4[dstIdx] & ~(((1 << chunk) - 1) << dstOff));\
        }\
        if (chunk == 8) {\
            byte = src_->f4[(src_->fC >> 3) + (srcPos_ >> 3)];\
        } else {\
            byte = (u8)(((1 << chunk) - 1) & (src_->f4[(src_->fC >> 3) + (srcPos_ >> 3)] >> srcOff));\
        }\
        srcPos_ += chunk;\
        dstPos_ += chunk;\
        dst_->f4[dstIdx] = (u8)(dst_->f4[dstIdx] | (byte << dstOff));\
        remaining_ -= chunk;\
    }\
    dst_->f10 += count; \
} while (0)


extern "C" void* fn_1_16ED98(Rel16ED98Obj* self, void* holder, u32 arg2, Rel16ED98Stream* arg3) {
    u32 i;
    self->f0 = holder;
    self->f8 = arg2;
    self->f10 = 0;
    self->f14 = 0;
    self->f4 = REL16ED98_ALLOC(holder, arg2 * 0xC);
    for (i = 0; i < arg2; i++) {
        Rel16ED98Node* node = (Rel16ED98Node*)REL16ED98_ALLOC(holder, 0x14);
        char* slot = (char*)self->f4 + i * 0xC;
        if (node != 0) {
            Rel16ED98Stream* inner;
            node->f0 = holder;
            fn_1_1789D0((char*)node + 4);
            inner = (Rel16ED98Stream*)REL16ED98_ALLOC(holder, 0x14);
            if (inner != 0) {
                u32 sz;
                u32 rounded;
                inner->f0 = holder;
                inner->f8 = 0x200;
                inner->f4 = (u8*)REL16ED98_ALLOC(holder, 0x40);
                sz = inner->f8;
                rounded = sz;
                if ((rounded & 7) != 0) {
                    rounded += 8 - (rounded & 7);
                }
                memset(inner->f4, 0, rounded >> 3);
                inner->fC = 0;
                inner->f10 = 0;
                node->f10 = inner;
            }
        }
        *(void**)slot = node;
        *(u32*)(slot + 8) = 0;
    }
    {
        Rel16ED98Stream* spare = (Rel16ED98Stream*)REL16ED98_ALLOC(holder, 0x14);
        if (spare != 0) {
            u32 sz;
            u32 rounded;
            spare->f0 = holder;
            spare->f8 = 0x200;
            spare->f4 = (u8*)REL16ED98_ALLOC(holder, 0x40);
            sz = spare->f8;
            rounded = sz;
            if ((rounded & 7) != 0) {
                rounded += 8 - (rounded & 7);
            }
            memset(spare->f4, 0, rounded >> 3);
            spare->fC = 0;
            spare->f10 = 0;
        }
        self->fC = (s32)spare;
        if (arg3 != 0) {
            REL16ED98_COPYBITS(spare, arg3);
        }
    }
    lbl_1_bss_49064->f8 = self;
    return self;
}
