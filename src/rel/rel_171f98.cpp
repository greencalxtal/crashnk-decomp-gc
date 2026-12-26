// REL unit .text 0x171F98..0x1724E0: fn_1_171F98 loops on ring reads
// (fn_1_16E18C) into the stream arg2, searches the list at arg0+4
// for the node whose pair word matches the header pair, and either
// stamps the pair halfword and returns the node or falls through
// fn_1_1720E4, which reads a type byte and a sub-type byte from the
// stream (skipping 0x30 bits between) and dispatches: type 0 ->
// fn_1_16F29C when the singleton slot at +8 is live, type 12 ->
// fn_1_16F5EC(pair), type 1 -> fn_1_173BA8 when +0xC is live, with
// stream resets on the handled paths.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void fn_1_169A60(void** out, void* list);
extern void fn_1_169A54(void** out, void* list);
extern u32 fn_1_16E18C(void* self, void* out, u32 len, void* pair, void* arg);
extern void fn_1_16F29C(void* table, void* stream, void* pair);
extern void fn_1_16F5EC(void* self, void* pair);
extern void fn_1_173BA8(void* obj, void* stream, void* socket, void* addr);
extern void fn_1_1789D0(void* out);
}

struct Rel171F98Big {
    u8 pad0[8];
    void* f8;
    void* fC;
};

extern "C" Rel171F98Big* lbl_1_bss_49064;

struct Rel171F98Stream {
    u8 pad0[4];
    u8* f4;
    u32 f8;
    u32 fC;
    u32 f10;
};

struct Rel171F98Node {
    Rel171F98Node* next;
    void* pad4;
    void* f8obj;
    u8 pad10[4];
    s32 f14;
};

struct Rel171F98Elem {
    Rel171F98Node* next;
    void* pad4;
    Rel171F98Node* f8;
};

struct Rel171F98Pair {
    u32 f0;
    u16 f4;
};

struct Rel171F98List {
    u8 pad0[8];
    void* f8;
};

#define REL171F98_READBITS(stream, nbits, out) do { \
    u32 dstPos_ = 0;\
    u32 srcPos_ = (stream)->fC;\
    u32 remaining_ = nbits;\
    u32 local_ = 0;\
    u8* dstBytes_ = (u8*)&local_;\
    if (srcPos_ + nbits > (stream)->f10) {\
        (out) = 0; break;\
    }\
    if ((srcPos_ & 7) == 0 && (nbits >> 3) != 0) {\
        u32 nbytes = nbits >> 3;\
        u32 i;\
        for (i = 0; i < nbytes; i++) {\
            dstBytes_[i] = (stream)->f4[(srcPos_ >> 3) + i];\
        }\
        srcPos_ += nbytes * 8;\
        dstPos_ += nbytes * 8;\
        remaining_ = nbits & 7;\
    }\
    while (remaining_ != 0) {\
        u32 srcOff = srcPos_ & 7;\
        u32 dstOff = dstPos_ & 7;\
        u32 srcRoom = 8 - srcOff;\
        u32 dstRoom = 8 - dstOff;\
        u32 chunk = dstRoom;\
        u32 dstIdx = dstPos_ >> 3;\
        u8 byte;\
        if (remaining_ < srcRoom) {\
            srcRoom = remaining_;\
        }\
        if (srcRoom < chunk) {\
            chunk = srcRoom;\
        }\
        if (chunk == 8) {\
            dstBytes_[dstIdx] = 0;\
        } else {\
            dstBytes_[dstIdx] = (u8)(dstBytes_[dstIdx] & ~(((1 << chunk) - 1) << dstOff));\
        }\
        if (chunk == 8) {\
            byte = (stream)->f4[srcPos_ >> 3];\
        } else {\
            byte = (u8)(((1 << chunk) - 1) & ((stream)->f4[srcPos_ >> 3] >> srcOff));\
        }\
        srcPos_ += chunk;\
        dstPos_ += chunk;\
        dstBytes_[dstIdx] = (u8)(dstBytes_[dstIdx] | (byte << dstOff));\
        remaining_ -= chunk;\
    }\
    (stream)->fC += nbits;\
    (out) = (local_ >> 24) + (((local_ >> 8) & 0xFF00) + ((local_ << 8) & 0xFF0000) + (local_ << 24)); \
} while (0)


extern "C" void* fn_1_171F98(void* arg0, void* arg1, Rel171F98Stream* arg2) {
    Rel171F98Pair pair;
    if (arg1 == 0) {
        return 0;
    }
    for (;;) {
        u32 r;
        void* buf;
        void* found;
        fn_1_1789D0(&pair);
        arg2->f10 = 0;
        arg2->fC = 0;
        buf = arg2->f4;
        r = fn_1_16E18C(arg1, (char*)buf + (arg2->fC >> 3), arg2->f8 >> 3, &pair, buf);
        if (r <= 0xA) {
            return 0;
        }
        if (arg2->f10 + r * 8 <= arg2->f8) {
            arg2->f10 += r * 8;
        }
        {
            void* first;
            void* end;
            Rel171F98Node* cur;
            found = 0;
            fn_1_169A60(&first, *(void**)((char*)arg0 + 4));
            cur = (Rel171F98Node*)first;
            for (;;) {
                fn_1_169A54(&end, *(void**)((char*)arg0 + 4));
                if (cur == (Rel171F98Node*)end) {
                    break;
                }
                {
                    void* elemNext = *(void**)((char*)cur + 8);
                    if (pair.f0 == *(u32*)((char*)elemNext + 4)) {
                        found = elemNext;
                        break;
                    }
                }
                cur = cur->next;
            }
        }
        if (arg2->fC + 0x18 <= arg2->f8) {
            arg2->fC += 0x18;
        }
        if (found == 0) {
            extern void fn_1_1720E4(void* a, void* b, Rel171F98Stream* c, Rel171F98Pair* d);
            fn_1_1720E4(arg0, arg1, arg2, &pair);
            continue;
        }
        *(u16*)((char*)found + 8) = pair.f4;
        return found;
    }
}

extern "C" void fn_1_1720E4(void* arg1, void* arg2, Rel171F98Stream* arg3stream, Rel171F98Pair* pair) {
    u32 type; REL171F98_READBITS(arg3stream, 8, type);
    if (type != 1) {
        arg3stream->f10 = 0;
        arg3stream->fC = 0;
        return;
    }
    if (arg3stream->fC + 0x30 <= arg3stream->f8) {
        arg3stream->fC += 0x30;
    }
    {
        u32 sub; REL171F98_READBITS(arg3stream, 8, sub);
        switch (sub) {
        case 0:
            if (lbl_1_bss_49064->f8 != 0) {
                fn_1_16F29C(lbl_1_bss_49064->f8, arg3stream, pair);
                arg3stream->f10 = 0;
                arg3stream->fC = 0;
            }
            return;
        case 12:
            if (lbl_1_bss_49064->f8 != 0) {
                fn_1_16F5EC(lbl_1_bss_49064->f8, pair);
            }
            break;
        case 1:
            if (lbl_1_bss_49064->fC != 0) {
                fn_1_173BA8(lbl_1_bss_49064->fC, arg3stream, arg2, pair);
                arg3stream->f10 = 0;
                arg3stream->fC = 0;
                return;
            }
            break;
        default:
            arg3stream->f10 = 0;
            arg3stream->fC = 0;
            break;
        }
    }
}
