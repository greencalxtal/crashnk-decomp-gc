// REL unit .text 0x17020C..0x171094 (split from auto/tu_16fea0): channel
// destructor, packet header read and packet header write + send.
// Header: type 8, time 24, sub 7, flag 1, ack 16 bits on read;
// stream values are little-endian bit fields, built byte by byte.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* p); // 0x2C
};

struct Node {
    Node* next;
    Node* prev;
};

struct List {
    Allocator* alloc;
    void* pool;  // 0x04
    Node* head;  // 0x08
    Node* tail;  // 0x0C
    u32 x10;
    s32 count;   // 0x14
};

struct Stream {
    Allocator* alloc;
    u8* data;
    u32 size; // capacity in bits
    u32 pos;  // cursor (read cursor, or start of payload)
    u32 end;  // write cursor in bits
};

struct Address {
    u32 x00;
};

struct SimSocket;
struct Stats;

struct Globals {
    u8 x000[0x9E8];
    u32 time;
};

struct Channel {
    u8 x00[4];
    Address addr;     // 0x04
    u8 x08[4];
    SimSocket* socket; // 0x0C
    u8 flag;          // 0x10
    u8 x11[3];
    u32 recvTime;     // 0x14
    u8 seq;           // 0x18
    u8 x19[3];
    u32 lastStamp;    // 0x1C
    u32 sendTime;     // 0x20
    u32 clockOffset;  // 0x24
    u8 synced;        // 0x28
    u8 x29[0x40 - 0x29];
    Stream* window[16]; // 0x40
    u16 next;         // 0x80
    u16 acked;        // 0x82
    u16 x84;          // 0x84
    u8 x86[2];
    u8 stats[0x10];   // 0x88
    u32 dropped;      // 0x98
    u8 x9C[0xAC - 0x9C];
    List* xAC;
    List* xB0;
};

extern "C" {
extern Globals* lbl_1_bss_49064;
void fn_1_16AFA4(Node**, List*);
void fn_1_16AF98(Node**, List*);
void fn_1_169C58(Node**, List*);
void fn_1_169C4C(Node**, List*);
void fn_1_16A238(void*, u32, u32, u32);
void fn_1_16A2A0(void*, u32, u32);
bool fn_1_16E3E8(SimSocket* self, void* data, u32 length, u32 arg, Address* addr, u8 flag);
void fn_80006E00(void* p);
}

// Moves a node to the free part of the list, before the tail.
static inline void unlink(List* list, Node* node) {
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = list->tail;
    node->prev = list->tail->prev;
    list->tail->prev->next = node;
    list->tail->prev = node;
    list->tail = node;
    list->count--;
}

// Same bit copy as rel_171094; retail also special-cases whole-byte chunks.
static inline void copyBits(u8* dst, u32 dstBit, const u8* src, u32 srcBit, u32 n) {
    if ((dstBit & 7) == 0 && (srcBit & 7) == 0) {
        u32 bytes = n >> 3;
        for (u32 i = 0; i < bytes; i++)
            dst[(dstBit >> 3) + i] = src[(srcBit >> 3) + i];
        dstBit += bytes * 8;
        srcBit += bytes * 8;
        n &= 7;
    }
    while (n != 0) {
        u32 d = dstBit & 7;
        u32 s = srcBit & 7;
        u32 spaceDst = 8 - d;
        u32 chunk = 8 - s;
        if (n < spaceDst)
            spaceDst = n;
        if (spaceDst < chunk)
            chunk = spaceDst;
        u32 idx = dstBit >> 3;
        if (chunk == 8)
            dst[idx] = 0;
        else
            dst[idx] &= ~(((1 << chunk) - 1) << d);
        u8 bits;
        if (chunk == 8)
            bits = src[srcBit >> 3];
        else
            bits = ((1 << chunk) - 1) & (src[srcBit >> 3] >> s);
        srcBit += chunk;
        dstBit += chunk;
        dst[idx] |= bits << d;
        n -= chunk;
    }
}

static inline u32 readValue(Stream* s, u32 n) {
    if (s->pos + n > s->end)
        return 0;
    u8 buf[4] = {0, 0, 0, 0};
    copyBits(buf, 0, s->data, s->pos, n);
    s->pos += n;
    return buf[0] | buf[1] << 8 | buf[2] << 16 | (u32)buf[3] << 24;
}

static inline u8 readBit(Stream* s) {
    u32 p = s->pos;
    if (p + 1 > s->end)
        return 0;
    s->pos = p + 1;
    return ((1 << (p & 7)) & s->data[p >> 3]) != 0;
}

static inline void putValue(Stream* s, u32 offset, u32 value, u32 n) {
    u8 buf[4];
    buf[0] = value;
    buf[1] = value >> 8;
    buf[2] = value >> 16;
    buf[3] = value >> 24;
    copyBits(s->data, s->pos + offset, buf, 0, n);
}

extern "C" {

// Destructor. Retail releases the lists, streams and window entries without
// guarding the release call itself against null.
Channel* fn_1_17020C(Channel* self, short flag) {
    if (self != 0) {
        List* list = self->xB0;
        if (list != 0) {
            Node* it;
            Node* end;
            fn_1_16AFA4(&it, list);
            for (;;) {
                fn_1_16AF98(&end, list);
                if (it == end)
                    break;
                Node* check;
                fn_1_16AF98(&check, list);
                if (it != check) {
                    Node* node = it;
                    it = it->next;
                    if (node == list->head)
                        list->head = it;
                    unlink(list, node);
                }
            }
            list->alloc->release(list->pool);
        }
        list->alloc->release(list);

        list = self->xAC;
        if (list != 0) {
            Node* it;
            Node* end;
            fn_1_169C58(&it, list);
            for (;;) {
                fn_1_169C4C(&end, list);
                if (it == end)
                    break;
                Node* check;
                fn_1_169C4C(&check, list);
                if (it != check) {
                    Node* node = it;
                    it = it->next;
                    if (node == list->head)
                        list->head = it;
                    unlink(list, node);
                }
            }
            list->alloc->release(list->pool);
        }
        list->alloc->release(list);

        for (int i = 15; i >= 0; i--) {
            Stream* s = self->window[i];
            if (s != 0) {
                if (s != 0)
                    s->alloc->release(s->data);
            }
            s->alloc->release(s);
        }

        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}

// Reads the packet header. Returns the payload size in bits, or 0 when the
// packet is rejected (the stream is then emptied).
u32 fn_1_170480(Channel* self, Stream* in) {
    u32 now = lbl_1_bss_49064->time;
    self->recvTime = now;
    u32 bits = in->end - in->pos;
    if (readValue(in, 8) != 1) {
        in->end = 0;
        in->pos = 0;
        return 0;
    }
    u32 time = readValue(in, 24);
    if (self->synced)
        fn_1_16A238(self->stats, bits >> 3, now, time + self->clockOffset);
    u32 sub = readValue(in, 7);
    u32 stamp = (time << 8) | sub;
    u8 flag = readBit(in);
    u16 ack = readValue(in, 16);
    if (self->synced) {
        u32 last = self->lastStamp;
        if ((stamp <= last && last - stamp < 0x7FFFFFFF) ||
            (stamp > last && stamp - last > 0x7FFFFFFF)) {
            self->dropped++;
            in->end = 0;
            in->pos = 0;
            return 0;
        }
    }
    self->lastStamp = stamp;
    u16 next = self->next;
    if (ack > next)
        next = ack;
    self->next = next;
    self->flag = flag;
    return bits - 0x38;
}

// Fills the header of a queued packet and sends it, when it holds a payload,
// the last send is older than 2000 ticks or `force` is set.
void fn_1_170B24(Channel* self, Stream* out, u8 force, int arg) {
    u32 now = lbl_1_bss_49064->time;
    if (out->end - out->pos > 0x50 || now - self->sendTime > 2000 || force) {
        if (now != self->sendTime)
            self->seq = 0;
        putValue(out, 0x20, now, 24);
        putValue(out, 0x38, self->seq++, 7);
        putValue(out, 0x3F, force ? -1 : 0, 1);
        putValue(out, 0x40, self->x84, 16);
        u32 length = out->end - out->pos;
        u32 bytes = length >> 3;
        if (length & 7)
            bytes++;
        fn_1_16E3E8(self->socket, out->data + (out->pos >> 3), bytes, out->size >> 3,
                    &self->addr, arg);
        fn_1_16A2A0(self->stats, (out->end - out->pos) >> 3, now);
        self->sendTime = now;
    }
    out->end = 0;
    out->pos = 0;
}
}
