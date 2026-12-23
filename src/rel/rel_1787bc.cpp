// REL unit .text 0x1787BC..0x178934: modular-exponent block cipher step.
//
//   fn_1_1787BC: transforms the 16 key bytes at key+8 with the modulus at
//     key+0x18 and appends the 16 result words (0x200 bits, read as bytes)
//     to the LSB-first bit stream. Does nothing if they do not fit.
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct BitWriter {
    u8 pad00[4];
    u8* buf;          // +0x04
    u32 cap;          // +0x08 capacity in bits
    u32 readPos;      // +0x0C
    u32 writePos;     // +0x10
};

extern "C" void fn_1_178934(u32* modp, u8* src, s32 count, u32* out);

extern "C" void fn_1_1787BC(u8* arg0, BitWriter* w) {
    u8 sp8[64];
    fn_1_178934((u32*)(arg0 + 0x18), arg0 + 8, 0x10, (u32*)sp8);
    u32 dstBit = w->writePos;
    if (dstBit + 0x200 <= w->cap) {
        u32 remaining = 0x200;
        u32 srcBit = 0;
        if ((dstBit & 7) == 0) {
            u32 dstByte = dstBit >> 3;
            u32 srcByte = 0;
            for (int i = 0; i < 0x40; i++) {
                w->buf[dstByte] = sp8[srcByte];
                srcByte++;
                dstByte++;
            }
            dstBit = dstByte * 8;
            srcBit = srcByte * 8;
            remaining = 0;
        }
        while (remaining != 0) {
            u32 srcOff = srcBit & 7;
            u32 dstOff = dstBit & 7;
            u32 chunk = 8 - srcOff;
            u32 dstRoom = 8 - dstOff;
            if (remaining < chunk) {
                chunk = remaining;
            }
            if (chunk < dstRoom) {
                dstRoom = chunk;
            }
            chunk = dstRoom;
            u32 dstByte = dstBit >> 3;
            u8 masked;
            if (chunk == 8) {
                masked = 0;
            } else {
                masked = w->buf[dstByte] & ~(((1 << chunk) - 1) << dstOff);
            }
            w->buf[dstByte] = masked;
            u32 bits;
            if (chunk == 8) {
                bits = sp8[srcBit >> 3];
            } else {
                bits = ((1 << chunk) - 1) & (sp8[srcBit >> 3] >> srcOff);
            }
            srcBit += chunk;
            dstBit += chunk;
            w->buf[dstByte] = w->buf[dstByte] | (bits << dstOff);
            remaining -= chunk;
        }
        w->writePos += 0x200;
    }
}
