// REL unit .text 0x51B40..0x53088 (front end, network setup): the network
// object of kind 5 that carries the local players' input. fn_1_51D48 samples
// the controllers every frame, fn_1_521A0 (vtable slot 0x14) writes the state
// to a bit stream and hands it to the local karts.
//
// Names are local placeholders: only offsets, constants, vtables and call
// targets are verified from retail (build/GCNE7D/main_rel/asm/auto/tu_051b40.s).

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

// Converts a value to the little-endian order of the bit stream.
static inline void toLittle(u32& v) {
#ifndef PORT
    u32 x = v;
    v = (x >> 24) + ((x >> 8) & 0xFF00) + ((x << 8) & 0xFF0000) + (x << 24);
#endif
}

static inline u32 min(u32 a, u32 b) { return a < b ? a : b; }

// Same writer as rel_1749c4.cpp.
struct BitStream {
    u8 pad00[4];
    u8* data;   // 0x04
    u32 cap;    // 0x08, in bits
    u32 start;  // 0x0C, in bits
    u32 pos;    // 0x10, in bits

    void copyBits(u32 dstPos, const u8* src, u32 srcPos, u32 left) {
        u32 n = left;
        if ((dstPos & 7) == 0 && (srcPos & 7) == 0) {
            srcPos >>= 3;
            dstPos >>= 3;
            for (u32 i = 0; i < n >> 3; i++) {
                data[dstPos++] = src[srcPos++];
            }
            dstPos <<= 3;
            srcPos <<= 3;
            left = n & 7;
        }
        while (left != 0) {
            u32 so = srcPos & 7;
            u32 d = dstPos & 7;
            u32 srcLeft = 8 - so;
            u32 dstLeft = 8 - d;
            u32 cnt = min(min(left, srcLeft), dstLeft);
            data[dstPos >> 3] = cnt == 8 ? 0 : data[dstPos >> 3] & ~(((1 << cnt) - 1) << d);
            data[dstPos >> 3] |=
                (cnt == 8 ? src[srcPos >> 3] : ((1 << cnt) - 1) & (src[srcPos >> 3] >> so)) << d;
            srcPos += cnt;
            dstPos += cnt;
            left -= cnt;
        }
    }

    void write(u32 value, u32 n) {
        int v = value;
        if (pos + n <= cap) {
            toLittle(*(u32*)&v);
            copyBits(pos, (const u8*)&v, 0, n);
            pos += n;
        }
    }

    void writeBit(u8 bit) {
        u32 p = pos;
        if (p + 1 <= cap) {
            pos = p + 1;
            if (bit) {
                data[p >> 3] |= 1 << (p & 7);
            } else {
                data[p >> 3] &= ~(1 << (p & 7));
            }
        }
    }
};

struct PlayerInput {
    f32 steer;  // 0x00, -1..1
    f32 pitch;  // 0x04, -1..1
    f32 x08;    // 0x08, 0..1
    f32 x0C;    // 0x0C, 0..1
    f32 x10;    // 0x10, 0..1
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
    u8 b18;
    u8 b19;
    u8 b1A;
    u8 b1B;

    void reset();
};

struct InputState {
    void* alloc;             // 0x00
    void* vtbl;              // 0x04
    u16 kind;                // 0x08
    u8 pad0A[2];
    PlayerInput players[4];  // 0x0C
    s32 forcedControl;       // 0x7C, control that always reads 1.0 (-1: none)
    u8 sequence;             // 0x80, 0..63
    u8 registered;           // 0x81
};

struct Session {
    u8 pad00[0x154];
    s32 localPlayers;  // 0x154
};

struct Manager950 {
    u8 pad00[4];
    u8 alive;  // 0x04
};

struct NetMode {
    u8 pad00[0x3C];
    u8 offline;  // 0x3C
};

struct Net84C0 {
    u8 pad00[4];
    NetMode* mode;  // 0x04
};

struct Pad {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual f32 read(s32 control);  // vtable +0x30
};

extern "C" {
extern char lbl_1_data_1D54[];
extern char lbl_1_data_1D70[];
extern char lbl_1_data_B250[];
extern Manager950* lbl_1_bss_950;
extern void* lbl_1_bss_7178;
extern Net84C0* lbl_1_bss_84C0;
extern Session* lbl_1_bss_B834;
extern void* lbl_1_bss_12C5C;
extern void* lbl_1_bss_48F78;
extern const f32 lbl_1_rodata_145F8;  // 0.0
extern const f32 lbl_1_rodata_145FC;  // 0.5
extern const f32 lbl_1_rodata_14600;  // 0.75
extern const f32 lbl_1_rodata_14604;  // 0.97
extern const f32 lbl_1_rodata_14608;  // 1.0
extern const f32 lbl_1_rodata_1460C;  // -1.0
extern const f32 lbl_1_rodata_14610;  // 127.5
extern const f32 lbl_1_rodata_14614;  // 255.0

void fn_80006E00(void* p);
void fn_80007024(void* array, void* ctor, void* dtor, u32 size, u32 count);
Pad* fn_1_20900(void* table, s32 index);
void* fn_1_4EDC8(void* list, s32 index);
void fn_1_59F38(void* kart, s32 player, PlayerInput* input, u8 sequence);
void fn_1_1699F4(void* net, s32 delay);
void fn_1_169A00(void* net, InputState* state);
void fn_1_169A24(void* net, InputState* state);

void fn_1_51C50(PlayerInput* self);
void fn_1_52128(InputState* self);
f32 fn_1_5213C(InputState* self, s32 player, s32 control);
}

inline void PlayerInput::reset() {
    x10 = lbl_1_rodata_145F8;
    x0C = lbl_1_rodata_145F8;
    x08 = lbl_1_rodata_145F8;
    pitch = lbl_1_rodata_145F8;
    steer = lbl_1_rodata_145F8;
    b18 = 0;
    b17 = 0;
    b16 = 0;
    b15 = 0;
    b14 = 0;
    b1B = 0;
    b1A = 0;
    b19 = 0;
}

static inline f32 absf(f32 x) { return x < lbl_1_rodata_145F8 ? -x : x; }

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// Maps lo..1 to 0..255.
static inline u32 quantize(f32 x, f32 lo, f32 scale) {
    return (u32)((MAX(MIN(x, lbl_1_rodata_14608), lo) - lo) * scale);
}

extern "C" InputState* fn_1_51B40(InputState* self, void* alloc) {
    self->alloc = alloc;
    self->vtbl = lbl_1_data_1D70;
    self->kind = 5;
    self->vtbl = lbl_1_data_1D54;
    self->vtbl = lbl_1_data_B250;
    fn_80007024(self->players, (void*)fn_1_51C50, 0, sizeof(PlayerInput), 4);
    self->sequence = 0;
    for (s32 i = 0; i < 4; i++) {
        self->players[i].x10 = lbl_1_rodata_145F8;
        self->players[i].x0C = lbl_1_rodata_145F8;
        self->players[i].x08 = lbl_1_rodata_145F8;
        self->players[i].pitch = lbl_1_rodata_145F8;
        self->players[i].steer = lbl_1_rodata_145F8;
        self->players[i].b18 = 0;
        self->players[i].b17 = 0;
        self->players[i].b16 = 0;
        self->players[i].b15 = 0;
        self->players[i].b14 = 0;
        self->players[i].b1B = 0;
        self->players[i].b1A = 0;
        self->players[i].b19 = 0;
    }
    fn_1_52128(self);
    return self;
}

extern "C" void fn_1_51C50(PlayerInput* self) {
    self->reset();
}

// Deleting destructor.
extern "C" InputState* fn_1_51C94(InputState* self, s16 flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_B250;
        if (self->registered && lbl_1_bss_950->alive) {
            fn_1_169A24(lbl_1_bss_48F78, self);
        }
        if (self != 0) {
            self->vtbl = lbl_1_data_1D54;
            if (self != 0) {
                self->vtbl = lbl_1_data_1D70;
            }
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_51D48(InputState* self) {
    Session* session = lbl_1_bss_B834;
    u8 changed = 0;
    for (s32 i = 0; i < session->localPlayers; i++) {
        f32 v08 = fn_1_5213C(self, i, 0);
        f32 v0C = fn_1_5213C(self, i, 0x19);
        f32 v10 = fn_1_5213C(self, i, 1);
        if (absf(v08 - self->players[i].x08) > lbl_1_rodata_145FC ||
            absf(v0C - self->players[i].x0C) > lbl_1_rodata_145FC ||
            absf(v10 - self->players[i].x10) > lbl_1_rodata_145FC) {
            changed = 1;
        }
        self->players[i].x08 = v08;
        self->players[i].x0C = v0C;
        self->players[i].x10 = v10;

        u8 b14 = fn_1_5213C(self, i, 6) > lbl_1_rodata_145F8;
        u8 b15 = fn_1_5213C(self, i, 0x1A) > lbl_1_rodata_145F8;
        if ((!self->players[i].b14 && b14) || (!self->players[i].b15 && b15)) {
            changed = 1;
        }
        self->players[i].b14 = b14;
        self->players[i].b15 = b15;

        u8 b16 = fn_1_5213C(self, i, 0xA) > lbl_1_rodata_145F8;
        if (!self->players[i].b16 && b16) {
            changed = 1;
        }
        self->players[i].b16 = b16;

        f32 left = fn_1_5213C(self, i, 3);
        f32 steer = fn_1_5213C(self, i, 2) - left;
        if (absf(steer - self->players[i].steer) > lbl_1_rodata_14600) {
            changed = 1;
        }
        self->players[i].steer = steer;

        self->players[i].pitch = fn_1_5213C(self, i, 4);
        self->players[i].pitch -= fn_1_5213C(self, i, 5);
        self->players[i].b17 = fn_1_5213C(self, i, 0x24) > lbl_1_rodata_14604;
        self->players[i].b18 = fn_1_5213C(self, i, 0x1F) > lbl_1_rodata_14604;
        self->players[i].b1B = fn_1_5213C(self, i, 0x21) > lbl_1_rodata_14604;
        self->players[i].b19 = fn_1_5213C(self, i, 0x25) > lbl_1_rodata_145FC;
        self->players[i].b1A = fn_1_5213C(self, i, 0x26) > lbl_1_rodata_145FC;
    }

    fn_1_1699F4(lbl_1_bss_48F78, changed ? 0x78 : 0x14);
    if (!self->registered && !lbl_1_bss_84C0->mode->offline) {
        fn_1_169A00(lbl_1_bss_48F78, self);
        self->registered = 1;
        self->sequence = (self->sequence + 1) % 64;
    }
}

extern "C" void fn_1_52128(InputState* self) {
    self->registered = 0;
    self->forcedControl = -1;
}

extern "C" f32 fn_1_5213C(InputState* self, s32 player, s32 control) {
    if (control == self->forcedControl) {
        return lbl_1_rodata_14608;
    }
    Pad* pad = fn_1_20900(lbl_1_bss_7178, player);
    return pad->read(control);
}

extern "C" void fn_1_521A0(InputState* self, BitStream* s) {
    Session* session = lbl_1_bss_B834;
    void* karts = lbl_1_bss_12C5C;
    s->write(self->sequence, 8);
    s->write(session->localPlayers, 8);
    for (s32 i = 0; i < session->localPlayers; i++) {
        s->write(quantize(self->players[i].steer, lbl_1_rodata_1460C, lbl_1_rodata_14610), 8);
        s->write(quantize(self->players[i].pitch, lbl_1_rodata_1460C, lbl_1_rodata_14610), 8);
        s->write(quantize(self->players[i].x08, lbl_1_rodata_145F8, lbl_1_rodata_14614), 8);
        s->write(quantize(self->players[i].x0C, lbl_1_rodata_145F8, lbl_1_rodata_14614), 8);
        s->write(quantize(self->players[i].x10, lbl_1_rodata_145F8, lbl_1_rodata_14614), 8);
        s->writeBit(self->players[i].b14);
        s->writeBit(self->players[i].b15);
        s->writeBit(self->players[i].b16);
        s->writeBit(self->players[i].b17);
        s->writeBit(self->players[i].b18);
        s->writeBit(self->players[i].b1B);
        s->writeBit(self->players[i].b19);
        s->writeBit(self->players[i].b1A);
        void* kart = fn_1_4EDC8(karts, i);
        if (kart != 0) {
            // Retail also passes the sequence in r6; fn_1_59F38 ignores it.
            fn_1_59F38(kart, i, &self->players[i], self->sequence);
        }
    }
}
