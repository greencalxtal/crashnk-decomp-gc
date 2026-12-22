// REL unit .text 0x16E18C..0x16ED68.
//
// Datagram socket wrapper with a link simulator. When the simulator is
// enabled (+0x20), packets sent or received go through a ring buffer first,
// stamped with a delivery time (latency, jitter, bandwidth); outages and
// duplicates are drawn from the random generator at +0x24. When it is
// disabled the calls go straight to the socket.
//
//   fn_1_16E18C  receive          fn_1_16E860  queue a packet
//   fn_1_16E3E8  send             fn_1_16EB4C  delivery time
//   fn_1_16E650  flush due sends  fn_1_16EC08  in an outage?
//                                 fn_1_16ED14  duplicate this packet?
//
// Names are descriptive: only offsets and call targets come from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Address;

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
double fn_80082208(double x);  // log
void fn_1_1789D0(Address* addr);
}

struct Address {
    u32 host;  // 0x00
    u16 port;  // 0x04

    Address() { fn_1_1789D0(this); }
};

struct Packet {
    u32 time;      // 0x00
    u32 length;    // 0x04
    u32 arg;       // 0x08
    Address addr;  // 0x0C
    u8 flag;       // 0x14

    void set(u32 t, u32 len, u32 a, u32 host, u16 port, u8 f) {
        time = t;
        length = len;
        arg = a;
        addr.host = host;
        addr.port = port;
        flag = f;
    }
};

struct Block {
    void* allocator;  // 0x00
    u8* data;         // 0x04
    u32 size;         // 0x08
};

struct Ring {
    void* allocator;  // 0x00
    Block* block;     // 0x04
    u32 readPos;      // 0x08
    u32 writePos;     // 0x0C

    u32 used() {
        if (writePos >= readPos) {
            return writePos - readPos;
        }
        return block->size - readPos + writePos;
    }

    void peek(void* dst, u32 count) {
        u32 first = block->size - readPos;
        if (first > count) {
            first = count;
        }
        memcpy(dst, block->data + readPos, first);
        u32 pos = readPos + first;
        if (pos >= block->size) {
            pos = 0;
        }
        count -= first;
        if (count != 0) {
            memcpy((u8*)dst + first, block->data + pos, count);
        }
    }

    void skip(u32 count) { readPos = (readPos + count) % block->size; }

    void write(const void* src, u32 count) {
        u32 first = block->size - writePos;
        if (first > count) {
            first = count;
        }
        memcpy(block->data + writePos, src, first);
        writePos += first;
        if (writePos >= block->size) {
            writePos = 0;
        }
        count -= first;
        if (count != 0) {
            memcpy(block->data + writePos, (const u8*)src + first, count);
            writePos += count;
        }
    }
};

struct PacketQueue {
    void* allocator;  // 0x00
    Ring* ring;       // 0x04

    void put(Packet* packet, const void* data) {
        ring->write(packet, sizeof(Packet));
        ring->write(data, packet->length);
    }

    // Takes the first packet if it is due.
    bool get(u32 now, Packet* packet, void* data) {
        if (ring->used() == 0) {
            return false;
        }
        ring->peek(packet, sizeof(Packet));
        if (packet->time <= now) {
            ring->skip(sizeof(Packet));
            ring->peek(data, packet->length);
            ring->skip(packet->length);
            return true;
        }
        return false;
    }
};

struct Socket {
    u32 field_00;  // 0x00

    // The vtable pointer is at +4.
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual u32 receive(void* data, u32 size, Address* addr);                      // 0x14
    virtual bool send(void* data, u32 length, u32 arg, Address* addr, u8 flag);  // 0x18
};

struct Random {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual float next(float range);  // 0x20

    u8 pad04[8];
};

struct SimSocket {
    void* allocator;        // 0x00
    Socket* socket;         // 0x04
    u32 latency;            // 0x08
    int jitter;             // 0x0C
    u32 bandwidth;          // 0x10
    float outageChance;     // 0x14
    int outageTime;         // 0x18
    float duplicateChance;  // 0x1C
    u8 enabled;             // 0x20
    Random random;          // 0x24
    u8 inOutage;            // 0x30
    u32 outageEnd;          // 0x34
    u32 field_38;           // 0x38
    PacketQueue* received;  // 0x3C
    PacketQueue* sent;      // 0x40
    void* sendBuffer;       // 0x44
};

struct Network {
    u8 pad000[0x9E8];
    u32 time;  // 0x9E8
};

extern "C" {
extern Network* lbl_1_bss_49064;

u32 fn_1_16E18C(SimSocket* self, void* data, u32 size, Address* addr);
bool fn_1_16E3E8(SimSocket* self, void* data, u32 length, u32 arg, Address* addr, u8 flag);
void fn_1_16E650(SimSocket* self);
void fn_1_16E860(SimSocket* self, PacketQueue* queue, u32 now, void* data, u32 length, u32 arg,
                 Address* addr, u8 flag);
u32 fn_1_16EB4C(SimSocket* self, u32 now, u32 length);
bool fn_1_16EC08(SimSocket* self, u32 now);
bool fn_1_16ED14(SimSocket* self);
}

u32 fn_1_16E18C(SimSocket* self, void* data, u32 size, Address* addr) {
    if (!self->enabled) {
        return self->socket->receive(data, size, addr);
    }
    u32 now = lbl_1_bss_49064->time;
    u32 length = self->socket->receive(data, size, addr);
    if (length != 0) {
        fn_1_16E860(self, self->received, now, data, length, size, addr, 0);
    }
    Packet packet;
    if (self->received->get(now, &packet, data)) {
        *addr = packet.addr;
        return packet.length;
    }
    return 0;
}

bool fn_1_16E3E8(SimSocket* self, void* data, u32 length, u32 arg, Address* addr, u8 flag) {
    if (!self->enabled) {
        return self->socket->send(data, length, arg, addr, flag);
    }
    u32 now = lbl_1_bss_49064->time;
    fn_1_16E860(self, self->sent, now, data, length, arg, addr, flag);
    Packet packet;
    while (self->sent->get(now, &packet, self->sendBuffer)) {
        if (!self->socket->send(self->sendBuffer, packet.length, packet.arg, &packet.addr,
                                packet.flag)) {
            return false;
        }
    }
    return true;
}

void fn_1_16E650(SimSocket* self) {
    if (self->enabled) {
        u32 now = lbl_1_bss_49064->time;
        Packet packet;
        while (self->sent->get(now, &packet, self->sendBuffer)) {
            self->socket->send(self->sendBuffer, packet.length, packet.arg, &packet.addr,
                               packet.flag);
        }
    }
}

void fn_1_16E860(SimSocket* self, PacketQueue* queue, u32 now, void* data, u32 length, u32 arg,
                 Address* addr, u8 flag) {
    if (!fn_1_16EC08(self, now)) {
        Packet packet;
        u32 time = fn_1_16EB4C(self, now, length);
        u32 host = addr->host;
        u16 port = addr->port;
        packet.set(time, length, arg, host, port, flag);
        queue->put(&packet, data);
        if (fn_1_16ED14(self)) {
            queue->put(&packet, data);
        }
    }
}

// Exponentially distributed value with the given mean.
static inline int randomExp(Random& random, float mean) {
    return (int)(-mean * (float)fn_80082208(random.next(1.0f)));
}

u32 fn_1_16EB4C(SimSocket* self, u32 now, u32 length) {
    u32 delay = self->latency + randomExp(self->random, self->jitter);
    delay += length / self->bandwidth;
    return now + delay;
}

bool fn_1_16EC08(SimSocket* self, u32 now) {
    if (self->inOutage) {
        if (now < self->outageEnd) {
            return true;
        }
        self->inOutage = false;
    }
    if (self->outageChance > self->random.next(1.0f)) {
        self->outageEnd = now + randomExp(self->random, self->outageTime);
        self->inOutage = true;
        return true;
    }
    return false;
}

bool fn_1_16ED14(SimSocket* self) {
    return self->duplicateChance > self->random.next(1.0f);
}
