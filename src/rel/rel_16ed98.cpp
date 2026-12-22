// REL unit .text 0x16ED98..0x16F0E0.
//
// Constructor of the manager that fn_1_16F0E0 destroys: allocates an array of
// connection slots, each with a 512-bit stream, then one more stream that
// receives a copy of the unread bits of `initial`, and registers itself at
// lbl_1_bss_49064+8.
//
// Names are descriptive: only offsets and call targets come from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Address;

extern "C" {
void* memset(void* dst, int value, u32 n);
void fn_1_1789D0(Address* addr);
}

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // 0x1C
};

inline void* operator new(unsigned long size, Allocator* allocator) {
    return allocator->alloc(size);
}

struct Address {
    u32 host;  // 0x00
    u16 port;  // 0x04

    Address() { fn_1_1789D0(this); }
};

// Bit stream, least significant bit first; positions are in bits.
struct BitStream {
    Allocator* allocator;  // 0x00
    u8* data;              // 0x04
    u32 capacity;          // 0x08
    u32 readPos;           // 0x0C
    u32 writePos;          // 0x10

    BitStream(Allocator* a, u32 bits) {
        allocator = a;
        capacity = bits;
        data = (u8*)a->alloc(bits / 8);
        clear();
    }

    void clear() {
        u32 bits = capacity;
        u32 odd = bits & 7;
        if (odd != 0) {
            bits += 8 - odd;
        }
        memset(data, 0, bits >> 3);
        readPos = 0;
        writePos = 0;
    }

    void write(const u8* src, u32 from, u32 count) {
        if (writePos + count > capacity) {
            return;
        }
        u32 to = writePos;
        u32 left = count;
        u32 bytes = count >> 3;
        if ((to & 7) == 0 && (from & 7) == 0 && bytes != 0) {
            from >>= 3;
            to >>= 3;
            left = count & 7;
            for (; bytes != 0; bytes--) {
                data[to++] = src[from++];
            }
            to <<= 3;
            from <<= 3;
        }
        while (left != 0) {
            u32 fromBit = from & 7;
            u32 toBit = to & 7;
            u32 avail = 8 - fromBit;
            if (left < avail) {
                avail = left;
            }
            u32 n = 8 - toBit;
            if (avail < n) {
                n = avail;
            }
            u32 keep;
            if (n == 8) {
                keep = 0;
            } else {
                keep = data[to >> 3] & ~(((1 << n) - 1) << toBit);
            }
            data[to >> 3] = keep;
            u32 bits;
            if (n == 8) {
                bits = src[from >> 3];
            } else {
                bits = ((1 << n) - 1) & (src[from >> 3] >> fromBit);
            }
            data[to >> 3] |= bits << toBit;
            from += n;
            to += n;
            left -= n;
        }
        writePos += count;
    }

    void append(BitStream* other) {
        u32 pos = other->readPos;
        write(other->data + (pos >> 3), pos & 7, other->writePos - pos);
    }
};

struct Connection {
    Allocator* allocator;  // 0x00
    Address addr;          // 0x04
    u32 field_0C;          // 0x0C
    BitStream* stream;     // 0x10

    Connection(Allocator* a) : allocator(a) { stream = new (a) BitStream(a, 512); }
};

struct Slot {
    Connection* connection;  // 0x00
    u32 field_04;            // 0x04
    u8 used;                 // 0x08
};

struct Manager {
    Allocator* allocator;  // 0x00
    Slot* slots;           // 0x04
    u32 slotCount;         // 0x08
    BitStream* stream;     // 0x0C
    u8 field_10;           // 0x10
    u32 field_14;          // 0x14
};

struct Network {
    u8 pad00[8];
    Manager* manager;  // 0x08
};

extern "C" {
extern Network* lbl_1_bss_49064;
Manager* fn_1_16ED98(Manager* self, Allocator* allocator, u32 slotCount, BitStream* initial);
}

Manager* fn_1_16ED98(Manager* self, Allocator* allocator, u32 slotCount, BitStream* initial) {
    self->allocator = allocator;
    self->slotCount = slotCount;
    self->field_10 = 0;
    self->field_14 = 0;
    self->slots = (Slot*)allocator->alloc(slotCount * sizeof(Slot));
    for (u32 i = 0; i < self->slotCount; i++) {
        self->slots[i].connection = new (allocator) Connection(allocator);
        self->slots[i].used = 0;
    }
    self->stream = new (allocator) BitStream(allocator, 512);
    if (initial != 0) {
        self->stream->append(initial);
    }
    lbl_1_bss_49064->manager = self;
    return self;
}
