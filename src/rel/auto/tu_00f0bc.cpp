// main_rel unit .text 0xF0BC-0xF31C
// Wrap a record of the track buffer in a bit stream and hand it to the listener.
#include "rel/bitstream.h"

extern "C" void* memset(void*, int, unsigned long);

struct ListenerBase {
    unsigned long f0;
};
struct Listener : ListenerBase {
    virtual void v08();
    virtual void read(BitStream* stream);
};

struct Player {
    BitAllocator* owner;
    void* buffer;
    Listener* handle;
};

extern "C" void fn_1_F0BC(Player* self, unsigned char* entry, int len) {
    BitAllocator* owner = self->owner;
    BitStream* stream = (BitStream*)owner->alloc(sizeof(BitStream));
    if (stream != 0) {
        stream->owner = owner;
        unsigned long size = len * 8 + 1;
        stream->size = size;
        if (size & 7) {
            size += 8 - (size & 7);
        }
        stream->data = (unsigned char*)owner->alloc(size >> 3);
        size = stream->size;
        if (size & 7) {
            size += 8 - (size & 7);
        }
        memset(stream->data, 0, size >> 3);
        stream->readPos = 0;
        stream->writePos = 0;
    }

    unsigned long bits = len * 8;
    unsigned long readPos = stream->readPos;
    if (stream->writePos + bits <= stream->size) {
        CopyBits(stream->data, stream->writePos, entry, 0, bits);
        stream->writePos += bits;
    }
    stream->readPos = readPos;

    self->handle->read(stream);

    if (stream != 0) {
        if (stream != 0) {
            stream->owner->release(stream->data);
        }
    }
    stream->owner->release(stream);
}
