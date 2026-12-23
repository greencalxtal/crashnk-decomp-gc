// REL unit .text 0x1783D0..0x1787BC: fn_1_1783D0 writes one 32-bit word into a
// bit writer; fn_1_17851C reads two 32-bit words from a bit reader and returns
// whether the first equals the box's word at +4.

#include "rel/rsa_bits.h"

extern "C" {

void fn_1_1783D0(const u8* src, BitWriter* w) {
    write_bits(w, src + 4, 32);
}

bool fn_1_17851C(RsaBox* b, BitReader* r) {
    u8 tmp[4] = {0, 0, 0, 0}; // retail leaves this unread when the first read is skipped
    read_bits(r, tmp, 32);
    read_bits(r, (u8*)&b->n, 32);
    return b->len == be32(tmp);
}
}
