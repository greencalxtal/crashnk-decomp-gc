// main_rel unit .text 0xED4C-0xEEF4
// Store the recorded bits of a stream as one record of the track buffer.
#include "rel/bitstream.h"

extern "C" unsigned long fn_1_E870(void* buffer, unsigned long size);

struct Recording {
    BitAllocator* owner;
    void* buffer;            // +4, big track buffer
    unsigned long startBit;  // +8
};

extern "C" void fn_1_ED4C(Recording* self, BitStream* stream) {
    unsigned long diff = stream->readPos - self->startBit;
    unsigned long bytes = (diff >> 3) + ((diff & 7) ? 1 : 0);
    unsigned char* dst = (unsigned char*)fn_1_E870(self->buffer, bytes);
    if (dst != 0) {
        stream->readPos = self->startBit;
        unsigned long bits = bytes * 8;
        if (stream->readPos + bits <= stream->writePos) {
            CopyBits(dst, 0, stream->data, stream->readPos, bits);
            stream->readPos += bits;
        }
    }
}
