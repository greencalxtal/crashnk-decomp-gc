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

char* fn_1_1716EC(char* self, u16 id) {
    Node* it;
    Node* end;
    fn_1_16AFA4(&it, *(void**)(self + 0xB0));
    for (;;) {
        fn_1_16AF98(&end, *(void**)(self + 0xB0));
        if (it == end)
            return 0;
        if (id == *(u16*)(it->obj + 8))
            return it->obj;
        it = it->next;
    }
}

float fn_1_17176C(char* self, Vec3* p) {
    float best = lbl_1_rodata_169F8;
    Node* it;
    Node* end;
    fn_1_169C58(&it, *(void**)(self + 0xAC));
    for (;;) {
        fn_1_169C4C(&end, *(void**)(self + 0xAC));
        if (it == end)
            break;
        Vec3* q = (Vec3*)(it->obj + 0x10);
        float dx = q->x - p->x;
        float dy = q->y - p->y;
        float dz = q->z - p->z;
        float d = dx * dx + dy * dy + dz * dz;
        if (best < d)
            d = best;
        best = d;
        it = it->next;
    }
    return best;
}

void fn_1_171868(Channel* self, void* arg) {
    u32 now = lbl_1_bss_49064->time;
    u32 state = self->state;
    if ((state == 7 || state == 9) && now - self->stateTime > 1000)
        fn_1_171C30(self, state, arg);
    if (self->state == 10 && now - self->stateTime > 10000)
        fn_1_171950(self, arg);
}

void fn_1_171908(Channel* self) {
    fn_1_16E650(self->xC);
    fn_1_16A2B0((char*)self + 0x88, lbl_1_bss_49064->time);
}

void fn_1_171950(Channel* self, void* arg) {
    u32 now = lbl_1_bss_49064->time;
    fn_1_171C30(self, 7, arg);
    self->pingSent = now;
    self->bestRtt = 1000000000;
    self->samples = 0;
}

void fn_1_1719B0(Channel* self, int type, void* arg, Stream* in) {
    u32 now = lbl_1_bss_49064->time;
    u32 remote = 0;
    if (in->pos + 32 <= in->end) {
        u8 buf[4] = {0, 0, 0, 0};
        copyBits(buf, 0, in->data, in->pos, 32);
        remote = buf[0] | buf[1] << 8 | buf[2] << 16 | (u32)buf[3] << 24;
        in->pos += 32;
    }
    switch (type) {
    case 7:
        self->pingSent = now;
        fn_1_171C30(self, type + 1, arg);
        break;
    case 8:
    case 9: {
        u32 rtt = now - self->pingSent;
        if (rtt < self->bestRtt) {
            self->bestRtt = rtt;
            self->clockOffset = self->pingSent - (remote - (rtt >> 1));
        }
        fn_1_171C30(self, type + 1, arg);
        break;
    }
    case 10:
        self->state = 10;
        if (self->samples < 2) {
            fn_1_171C30(self, 7, arg);
            self->pingSent = now;
        }
        break;
    }
    if (type == 9 || type == 10) {
        self->samples++;
        if (self->samples >= 3) {
            self->samples = 0;
            self->bestRtt = 1000000000;
            self->synced = 1;
        }
    }
}

void fn_1_171C30(Channel* self, u32 type, void* arg) {
    Stream* out = lbl_1_bss_49064->out;
    u32 now = lbl_1_bss_49064->time;
    fn_1_16B4CC(out);
    writeValue(out, type, 8);
    writeValue(out, now, 32);
    if (out->end & 7) {
        u32 aligned = out->end + 8 - (out->end & 7);
        if (aligned <= out->size)
            out->end = aligned;
    }
    fn_1_170B24(self, out, arg, 1);
    self->state = type;
    self->stateTime = now;
}
}
