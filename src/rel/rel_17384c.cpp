// REL unit .text 0x17384C..0x17461C: network join handling over bit streams
// (game event block reader and join request reply).
// Stream values are little-endian bit fields; built byte by byte, so the code
// does not depend on host byte order.

typedef unsigned char u8;
typedef unsigned int u32;

struct Stream {
    void* x00;
    u8* data;  // 0x04
    u32 size;  // 0x08 capacity in bits
    u32 pos;   // 0x0C
    u32 end;   // 0x10
};

struct SimSocket;
struct Address;

// Object returned by the factory; its vtable pointer sits at +4.
struct Block {
    u32 x00;
    virtual void v08();
    virtual void read(Stream* s);  // 0x0C
};

struct Factory {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual Block* create(int type);       // 0x20
    virtual void handle(Block* block);     // 0x24
};

struct Pool {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 bytes);  // 0x1C
};

struct Node {
    Node* next;    // 0x00
    Node* prev;    // 0x04
    void* client;  // 0x08
};

struct ListOwner {
    u8 pad00[8];
    Node* head;  // 0x08 used
    Node* free;  // 0x0C
    u8 pad10[4];
    int count;     // 0x14
    int capacity;  // 0x18
};

struct Holder {
    u32 x00;
    ListOwner* list;  // 0x04
};

struct Settings {
    u8 pad00[0x18];
    void* x18;
};

struct Server {
    Pool* pool;  // 0x00
    u8 x04;      // 0x04
    u8 pad05[3];
    Factory* factory;  // 0x08
    Holder* clients;   // 0x0C
    u32 bufferSize;    // 0x10
    u8 pad14[0x19];
    u8 x2D;
    u8 pad2E[2];
    Settings* settings;  // 0x30
    u8 pad34[0x18];
    void* x4C;
};

struct Globals {
    u8 x000[0x18];
    Stream* out;  // 0x18
    u8 x01C[0x9E8 - 0x1C];
    u32 time;  // 0x9E8
};

extern "C" {
extern Globals* lbl_1_bss_49064;
void fn_1_16B4CC(void* p);
bool fn_1_16E3E8(SimSocket* self, void* data, u32 length, u32 arg, Address* addr, u8 flag);
void* fn_1_16FEA0(void* mem, Pool* pool, Address* addr, SimSocket* socket, u32 bits, int n,
                  void* arg);
void fn_1_170B24(void* a, void* b, u8 c, int d);
bool fn_1_17851C(void* box, Stream* in);
void fn_1_1787BC(void* self, Stream* out);
}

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
        u32 s = srcBit & 7;
        u32 d = dstBit & 7;
        u32 chunk = 8 - s;
        if (n < chunk)
            chunk = n;
        if (8 - d < chunk)
            chunk = 8 - d;
        if (chunk == 8)
            dst[dstBit >> 3] = 0;
        else
            dst[dstBit >> 3] &= ~(((1 << chunk) - 1) << d);
        u8 bits;
        if (chunk == 8)
            bits = src[srcBit >> 3];
        else
            bits = ((1 << chunk) - 1) & (src[srcBit >> 3] >> s);
        dst[dstBit >> 3] |= bits << d;
        srcBit += chunk;
        dstBit += chunk;
        n -= chunk;
    }
}

// Write `n` bits of `value` at bit position `at`, without bounds check.
static inline void putBits(Stream* s, u32 at, u32 value, u32 n) {
    u8 buf[4];
    buf[0] = value;
    buf[1] = value >> 8;
    buf[2] = value >> 16;
    buf[3] = value >> 24;
    copyBits(s->data, at, buf, 0, n);
}

static inline void writeValue(Stream* s, u32 value, u32 n) {
    if (s->end + n <= s->size) {
        putBits(s, s->end, value, n);
        s->end += n;
    }
}

static inline u32 readValue(Stream* s, u32 n) {
    u8 buf[4];
    buf[0] = buf[1] = buf[2] = buf[3] = 0;
    if (s->pos + n > s->end)
        return 0;
    copyBits(buf, 0, s->data, s->pos, n);
    s->pos += n;
    return buf[0] | (buf[1] << 8) | (buf[2] << 16) | ((u32)buf[3] << 24);
}

static inline void alignEnd(Stream* s) {
    u32 off = s->end & 7;
    if (off != 0) {
        u32 aligned = s->end + (8 - off);
        if (aligned <= s->size)
            s->end = aligned;
    }
}

extern "C" {

// Read one typed block: 16-bit length in bits, 8-bit type, payload. Unknown
// types are skipped.
void fn_1_17384C(Server* self, Stream* in) {
    u32 length = readValue(in, 16);
    u32 type = readValue(in, 8);
    Block* block = self->factory->create((u8)type);
    if (block == 0) {
        u32 next = in->pos + length;
        if (next <= in->size)
            in->pos = next;
    } else {
        block->read(in);
        self->factory->handle(block);
    }
}

// Accept a new client if there is room; otherwise send the "refused" packet
// three times. `in` is the bit reader holding the two words fn_1_17851C checks.
void fn_1_173BA8(Server* self, Stream* in, SimSocket* socket, Address* addr) {
    if (self->x04 && self->clients->list->capacity != self->clients->list->count) {
        if (!fn_1_17851C(self->x4C, in))
            return;

        Pool* pool = self->pool;
        u32 bits = self->bufferSize * 8;
        void* arg = self->settings->x18;
        void* client = pool->alloc(0xB4);
        if (client != 0)
            client = fn_1_16FEA0(client, pool, addr, socket, bits, 4, arg);

        ListOwner* list = self->clients->list;
        Node* node = list->free;
        list->free = node->next;
        list->free->prev = node->prev;
        list->free->prev->next = list->free;
        node->client = client;
        node->next = list->head;
        node->prev = list->head->prev;
        list->head->prev->next = node;
        list->head->prev = node;
        list->head = node;
        list->count++;

        Stream* out = lbl_1_bss_49064->out;
        fn_1_16B4CC(out);
        writeValue(out, 2, 8);
        fn_1_1787BC(self->x4C, out);
        alignEnd(out);
        fn_1_170B24(client, out, self->x2D, 0);
    } else {
        u32 time = lbl_1_bss_49064->time;
        Stream* out = lbl_1_bss_49064->out;
        for (int i = 0; i < 3; i++) {
            fn_1_16B4CC(out);
            writeValue(out, 3, 8);
            writeValue(out, 0, 8);
            alignEnd(out);
            // header fields, patched in place after the reserved 32 bits
            putBits(out, out->pos + 0x20, time, 24);
            putBits(out, out->pos + 0x38, 0xFF, 7);
            putBits(out, out->pos + 0x3F, 0, 1);
            putBits(out, out->pos + 0x40, 0, 16);
            u32 length = out->end - out->pos;
            fn_1_16E3E8(socket, out->data + (out->pos >> 3),
                        (length >> 3) + ((length & 7) ? 1 : 0), out->size >> 3, addr, 0);
        }
    }
}
}
