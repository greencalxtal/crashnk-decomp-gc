//@ group: fn_1_16DCE0
//@ reference: fn_1_16DCE0
// 832 B, 2 copies. Bit-stream reader with no symbol references at all: reads
// two 16-bit fields MSB-first from stream->data at bit position stream->0C
// (each field is copied chunk by chunk, the destination buffer indexed as
// bytes, so the u32 view is first8<<24 | second8<<16), then folds the buffer
// into the repeated halfword ((x>>16) * 0x10001, written as the retail
// rlwinm/add sequence), tracks the maximum of the first field at self+0x84
// (halfword) and, when the first field did not raise the maximum, advances the
// position by the second field's low halfword when it stays within
// stream->08. The first argument is never read.
#include "rel/twins.h"

struct Eq16DCE0Stream {
    u8 pad0[4];
    u8* data;   // 0x04
    u32 f8;     // 0x08
    u32 fC;     // 0x0C
    u32 f10;    // 0x10
};

struct Eq16DCE0Self {
    u8 pad0[0x84];
    unsigned short f84;   // 0x84
};

static u32 Eq16DCE0Read16(Eq16DCE0Stream* s) {
    if (s->fC + 16 > s->f10) {
        return 0;
    }
    u32 buf = 0;
    u8* bytes = (u8*)&buf;
    u32 dst = 0;
    u32 src = s->fC;
    u32 n = 16;
    while (n != 0) {
        u32 so = src & 7;
        u32 dofs = dst & 7;
        u32 cnt = 8 - dofs;
        if (cnt > 8 - so) {
            cnt = 8 - so;
        }
        if (cnt > n) {
            cnt = n;
        }
        u32 idx = dst >> 3;
        u32 chunk;
        if (cnt == 8) {
            chunk = s->data[src >> 3];
            bytes[idx] = 0;
        } else {
            chunk = (s->data[src >> 3] >> so) & ((1u << cnt) - 1);
            bytes[idx] &= ~(((1u << cnt) - 1) << dofs);
        }
        bytes[idx] |= chunk << dofs;
        dst += cnt;
        src += cnt;
        n -= cnt;
    }
    s->fC += 16;
    u32 x = buf;
    return ((x & 0xFF) << 8) + (((x >> 24) & 0xFF) << 16)
         + ((x & 0xFF) << 24) + ((x >> 24) & 0xFF);
}

extern "C" void ${name}(void* unused, Eq16DCE0Self* self, Eq16DCE0Stream* s) {
    u32 v1 = Eq16DCE0Read16(s);
    u32 v2 = Eq16DCE0Read16(s);
    u32 old = self->f84;
    u32 flag;
    if ((v1 & 0xFFFF) > old) {
        self->f84 = (unsigned short)v1;
        flag = 1;
    } else {
        flag = 0;
    }
    if ((u8)flag == 0) {
        u32 np = s->fC + (v2 & 0xFFFF);
        if (np <= s->f8) {
            s->fC = np;
        }
    }
}
