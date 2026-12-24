#ifndef REL_BITSTREAM_H
#define REL_BITSTREAM_H

// Bit stream of the track recorder (0x14 bytes). Sizes and positions are in bits.
struct BitAllocator {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(unsigned long size);
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* p);
};

struct BitStream {
    BitAllocator* owner;
    unsigned char* data;
    unsigned long size;
    unsigned long readPos;
    unsigned long writePos;
};

// LSB-first bit copy, whole bytes first when both ends are byte aligned.
inline void CopyBits(unsigned char* const& dst, unsigned long dstBit, unsigned char* const& src,
                     unsigned long srcBit, unsigned long count) {
    unsigned long bytes = count >> 3;
    if ((dstBit & 7) == 0 && (srcBit & 7) == 0 && bytes != 0) {
        unsigned long di = dstBit >> 3;
        unsigned long si = srcBit >> 3;
        count &= 7;
        for (; bytes != 0; bytes--) {
            dst[di++] = src[si++];
        }
        dstBit = di << 3;
        srcBit = si << 3;
    }
    while (count != 0) {
        unsigned long dstOff = dstBit & 7;
        unsigned long srcOff = srcBit & 7;
        unsigned long room = 8 - dstOff;
        if (count < room) {
            room = count;
        }
        unsigned long n = 8 - srcOff;
        if (room < n) {
            n = room;
        }
        dst[dstBit >> 3] = n == 8 ? 0 : dst[dstBit >> 3] & ~(((1 << n) - 1) << dstOff);
        int v = n == 8 ? src[srcBit >> 3] : (src[srcBit >> 3] >> srcOff) & ((1 << n) - 1);
        dst[dstBit >> 3] |= v << dstOff;
        dstBit += n;
        srcBit += n;
        count -= n;
    }
}

#endif
