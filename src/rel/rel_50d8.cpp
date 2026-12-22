// REL unit .text 0x50D8..0x635C: the server-info block of the network shell.
//
// fn_1_50D8 stores five settings and two flags and republishes them;
// fn_1_5114 packs name, settings and flags into the bit stream at +0x3C and
// hands it to the session manager (lbl_1_bss_48F78) when the session is up;
// fn_1_5880 writes a length-prefixed string; fn_1_5BB8 decodes the streams of
// the up to 20 servers the manager knows into entries[]; fn_1_5B90 returns one
// of those entries.
//
// Stream format: values are LSB-first bits of the little-endian value.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct BitStream {
    void* owner;   // 0x00
    u8* data;      // 0x04
    u32 capacity;  // 0x08, in bits
    u32 readPos;   // 0x0C
    u32 writePos;  // 0x10, in bits; end of the data for a reader
};

struct ServerEntry {
    char name[0x10];  // 0x00
    u32 v10;          // 0x10
    u32 v14;          // 0x14
    u32 v18;          // 0x18
    u32 v1C;          // 0x1C
    u32 v20;          // 0x20
    u8 flag24;        // 0x24
    u8 flag25;        // 0x25
};

struct ServerInfo {
    void* owner;              // 0x00
    u8 active;                // 0x04
    u8 pad05[0x14 - 0x05];
    char name[0x10];          // 0x14
    u32 v24;                  // 0x24
    u32 v28;                  // 0x28
    u32 v2C;                  // 0x2C
    u32 v30;                  // 0x30
    u32 v34;                  // 0x34
    u8 flag38;                // 0x38
    u8 flag39;                // 0x39
    BitStream* stream;        // 0x3C
    ServerEntry entries[20];  // 0x40
    s32 count;                // 0x360
};

struct RemoteServer {
    u8 pad00[0x10];
    BitStream* stream;  // 0x10
};

extern "C" {
extern void* lbl_1_bss_48F78;
u32 strlen(const char* s);
void fn_1_169648(void* manager, BitStream* stream);
RemoteServer* fn_1_1697EC(void* manager, s32 index);
void fn_1_635C(BitStream* stream, char* dst, u32 maxLen);

void fn_1_5114(ServerInfo* self);
void fn_1_5880(BitStream* s, const char* str);
}

static inline u32 swap32(u32 v) {
#ifdef PORT
    return v;  // little-endian host: the value is already in stream order
#else
    return (v >> 24) + ((v >> 8) & 0xFF00) + ((v << 8) & 0xFF0000) + (v << 24);
#endif
}

static inline u32 umin(u32 a, u32 b) {
    return a < b ? a : b;
}

static inline void resetBits(BitStream* s) {
    s->writePos = 0;
    s->readPos = 0;
}

// Copies count bits from p into the stream at bit dst.
static inline void copyIn(BitStream* s, const u8* p, u32 dst, u32 count) {
    u32 left = count;
    u32 src = 0;
    if ((src & 7) == 0 && (dst & 7) == 0 && count >= 8) {
        u32 bytes = left >> 3;
        src >>= 3;
        dst >>= 3;
        left = count & 7;
        for (u32 i = 0; i < bytes; i++)
            s->data[dst++] = p[src++];
        dst <<= 3;
        src <<= 3;
    }
    while (left != 0) {
        u32 room = 8 - (src & 7);
        u32 n = 8 - (dst & 7);
        room = umin(left, room);
        n = umin(room, n);
        s->data[dst >> 3] =
            n == 8 ? 0 : s->data[dst >> 3] & ~(((1 << n) - 1) << (dst & 7));
        s->data[dst >> 3] |=
            (n == 8 ? p[src >> 3] : ((1 << n) - 1) & (p[src >> 3] >> (src & 7)))
            << (dst & 7);
        src += n;
        dst += n;
        left -= n;
    }
}

static inline void writeBits(BitStream* s, u32 value, u32 count) {
    u32 v = value;
    u32 pos = s->writePos;
    if (pos + count <= s->capacity) {
        v = swap32(v);
        copyIn(s, (const u8*)&v, pos, count);
        s->writePos += count;
    }
}

static inline void writeBit(BitStream* s, u8 on) {
    u32 pos = s->writePos;
    if (pos + 1 <= s->capacity) {
        s->writePos = pos + 1;
        if (on)
            s->data[pos >> 3] |= 1 << (pos & 7);
        else
            s->data[pos >> 3] &= ~(1 << (pos & 7));
    }
}

// Copies count bits from the stream at bit src into p.
static inline void copyOut(BitStream* s, u8* p, u32 src, u32 count) {
    u32 left = count;
    u32 dst = 0;
    if ((src & 7) == 0 && (dst & 7) == 0 && count >= 8) {
        u32 bytes = left >> 3;
        src >>= 3;
        dst >>= 3;
        left = count & 7;
        for (u32 i = 0; i < bytes; i++)
            p[dst++] = s->data[src++];
        src <<= 3;
        dst <<= 3;
    }
    while (left != 0) {
        u32 room = 8 - (dst & 7);
        u32 n = 8 - (src & 7);
        room = umin(left, room);
        n = umin(room, n);
        p[dst >> 3] = n == 8 ? 0 : p[dst >> 3] & ~(((1 << n) - 1) << (dst & 7));
        p[dst >> 3] |= (n == 8 ? s->data[src >> 3]
                               : ((1 << n) - 1) & (s->data[src >> 3] >> (src & 7)))
                       << (dst & 7);
        dst += n;
        src += n;
        left -= n;
    }
}

static inline u32 readBits(BitStream* s, u32 count) {
    u32 pos = s->readPos;
    if (pos + count > s->writePos)
        return 0;
    u32 v = 0;
    copyOut(s, (u8*)&v, pos, count);
    s->readPos += count;
    v = swap32(v);
    return v;
}

static inline bool readBit(BitStream* s) {
    u32 pos = s->readPos;
    if (pos + 1 > s->writePos)
        return false;
    s->readPos = pos + 1;
    return ((1 << (pos & 7)) & s->data[pos >> 3]) != 0;
}

extern "C" {

void fn_1_50D8(ServerInfo* self, u32 a, u32 b, u32 c, u32 d, u32 e, u8 f, u8 g) {
    self->v24 = a;
    self->v28 = b;
    self->v2C = c;
    self->v30 = d;
    self->v34 = e;
    self->flag38 = f;
    self->flag39 = g;
    fn_1_5114(self);
}

void fn_1_5114(ServerInfo* self) {
    resetBits(self->stream);
    fn_1_5880(self->stream, self->name);
    writeBits(self->stream, self->v24, 4);
    writeBits(self->stream, self->v28, 4);
    writeBits(self->stream, self->v2C, 8);
    writeBits(self->stream, self->v30, 8);
    writeBits(self->stream, self->v34, 8);
    writeBit(self->stream, self->flag38);
    writeBit(self->stream, self->flag39);
    if (self->active)
        fn_1_169648(lbl_1_bss_48F78, self->stream);
}

void fn_1_5880(BitStream* s, const char* str) {
    u32 len = strlen(str);
    if (len >= 0xFFFF)
        len = 0xFFFE;
    writeBits(s, len, 16);
    for (u32 i = 0; i < len; i++)
        writeBits(s, (signed char)str[i], 8);
}

ServerEntry* fn_1_5B90(ServerInfo* self, s32 index) {
    if (index < self->count)
        return &self->entries[index];
    return 0;
}

void fn_1_5BB8(ServerInfo* self) {
    self->count = 0;
    if (self->active) {
        void* manager = lbl_1_bss_48F78;
        for (s32 i = 0; i < 20; i++) {
            RemoteServer* r = fn_1_1697EC(manager, i);
            if (r != 0) {
                u32 saved = r->stream->readPos;
                fn_1_635C(r->stream, self->entries[i].name, 0x10);
                self->entries[i].v10 = readBits(r->stream, 4);
                self->entries[i].v14 = readBits(r->stream, 4);
                self->entries[i].v18 = readBits(r->stream, 8);
                self->entries[i].v1C = readBits(r->stream, 8);
                self->entries[i].v20 = readBits(r->stream, 8);
                self->entries[i].flag24 = readBit(r->stream);
                self->entries[i].flag25 = readBit(r->stream);
                r->stream->readPos = saved;
                self->count++;
            }
        }
    }
}
}
