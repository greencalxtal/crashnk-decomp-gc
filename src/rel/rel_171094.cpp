// REL unit .text 0x171094..0x171F68 (split from auto/tu_16fea0): reliable
// message window (16 entries) and clock-sync handshake over bit streams.
// Stream values are little-endian bit fields; built byte by byte, so the code
// does not depend on host byte order.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Stream {
    void* x00;
    u8* data;
    u32 size; // capacity in bits
    u32 pos;  // cursor (read cursor, or start of payload)
    u32 end;  // write cursor in bits
};

struct Vec3 {
    float x, y, z;
};

struct Node {
    Node* next;
    void* x04;
    char* obj;
};

struct Globals {
    u8 x000[0x18];
    Stream* out;
    u8 x01C[0x9E8 - 0x1C];
    u32 time;
};

struct Channel {
    u8 x00[0xC];
    void* xC;
    u8 x10[0x14];
    u32 clockOffset; // 0x24
    u8 synced;       // 0x28
    u32 pingSent;    // 0x2C
    u32 bestRtt;     // 0x30
    u32 samples;     // 0x34
    u32 state;       // 0x38
    u32 stateTime;   // 0x3C
    Stream* window[16]; // 0x40
    u16 next;        // 0x80
    u16 acked;       // 0x82
};

extern "C" {
extern Globals* lbl_1_bss_49064;
extern const float lbl_1_rodata_169F8;
void fn_1_16AFA4(Node**, void*);
void fn_1_16AF98(Node**, void*);
void fn_1_169C58(Node**, void*);
void fn_1_169C4C(Node**, void*);
void fn_1_16E650(void*);
void fn_1_16A2B0(void*, u32);
void fn_1_16B4CC(Stream*);
void fn_1_170B24(Channel*, Stream*, void*, int);
void fn_1_171950(Channel*, void*);
void fn_1_171C30(Channel*, u32, void*);
}

static void copyBits(u8* dst, u32 dstBit, const u8* src, u32 srcBit, u32 n) {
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
        u32 mask = (1 << chunk) - 1;
        u8 bits = (src[srcBit >> 3] >> s) & mask;
        dst[dstBit >> 3] = dst[dstBit >> 3] & ~(mask << d);
        dst[dstBit >> 3] |= bits << d;
        srcBit += chunk;
        dstBit += chunk;
        n -= chunk;
    }
}

static inline void writeValue(Stream* s, u32 value, u32 n) {
    u8 buf[4];
    buf[0] = value;
    buf[1] = value >> 8;
    buf[2] = value >> 16;
    buf[3] = value >> 24;
    if (s->end + n <= s->size) {
        copyBits(s->data, s->end, buf, 0, n);
        s->end += n;
    }
}

extern "C" {

void fn_1_171094(Channel* self, Stream* out) {
    for (int i = self->next; (u16)i != self->acked; i++) {
        Stream* msg = self->window[(u16)i % 16];
        writeValue(out, 11, 8);
        writeValue(out, (u16)i + 1, 16);
        u32 n = msg->end - msg->pos;
        writeValue(out, n, 16);
        n = msg->end - msg->pos;
        if (out->end + n <= out->size) {
            copyBits(out->data, out->end, msg->data, msg->pos, n);
            out->end += n;
        }
    }
}

int fn_1_171680(Channel* self) {
    Stream* msg = self->window[self->acked % 16];
    if (msg->end - msg->pos != 0) {
        if (self->acked == 0xFFFE)
            return 0;
        self->acked++;
        return self->next != self->acked;
    }
    return 1;
}

char* fn_1_1716EC(char* self, u16 id);

float fn_1_17176C(char* self, Vec3* p);

void fn_1_171868(Channel* self, void* arg);

void fn_1_171908(Channel* self);

void fn_1_171950(Channel* self, void* arg);

void fn_1_1719B0(Channel* self, int type, void* arg, Stream* in);

void fn_1_171C30(Channel* self, u32 type, void* arg);
}
