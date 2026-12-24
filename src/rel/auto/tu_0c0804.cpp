// REL unit .text 0xC0804..0xC1530 (auto/tu_0c0804: 2 functions, the rest of
// the range is other units).
//
// fn_1_C0804 serialises a parameter block into a bit stream: a 22-bit flag
// word, then per set flag one "changed" bit from the value word, then the
// payload for flags 3, 8 and 21 (21 also carries a float delta).
// fn_1_C1010 is a dispatch on the field id (0..21): it stores the field's
// value, marks the id in the flag word and calls fn_1_C1584 for the bit.
//
// Retail writes a field only if the whole field fits in the stream
// (pos + n <= cap). Bits go LSB first; the retail byte-swapped copies produce
// that order, so the C does not depend on the byte order of the host.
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
typedef float f32;

struct Stream {
    u8 pad0[4];
    u8* buf;     // 0x04
    u32 cap;     // 0x08, bits
    u8 pad0C[4];
    u32 pos;     // 0x10, bits
};

struct ObjSub {  // object +0x80
    u8 pad0[8];
    u32 f8;
    u32 fC;
};

struct Obj {
    u8 pad0[0x38];
    u32 f38;
    u8 pad3C[0x78 - 0x3C];
    void* f78;
    u8 pad7C[4];
    ObjSub* f80;
    u8 pad84[0x90 - 0x84];
    s32 f90;
};

struct Param {
    u8 pad0[4];
    Obj* owner;   // 0x04
    u32 flags;    // 0x08, bit per field id
    u32 bits;     // 0x0C
    u32 f10;
    u32 f14;
    s32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u8 pad28[4];
    u32 f2C;
    u8 pad30[8];
    u32 f38;
    s32 f3C;
    u32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    u32 f60;
    u32 f64;
    u8 f68;
    u8 pad69[7];
    f32 f70;
    f32 f74;
    f32 f78;
    u8 f7C;
    u8 pad7D[3];
    u32 f80;
    u32 f84;
};

extern "C" {

void fn_1_28194(void* stream, f32* data, u32 len, f32 a, f32 b);
s32 fn_1_53774(void* self);
void fn_1_573D4(void* self, s32 a);
u8 fn_1_5744C(void* self);
void fn_1_574AC(void* self, s32 a);
void fn_1_574B4(void* self, s32 a);
void* fn_1_7C30C(void* a, void* b, s32 c);
void fn_1_94828(void* self, s32 kind, u8 alt, u8 withArg);
void fn_1_AE61C(f32* out, void* arg);
void fn_1_AEDB0(void* self, void* p, s32 mode);
void fn_1_C1584(void* self, u32 bit, u8 on);
u8 fn_1_C15BC(void* self, s32 bit);
u8 fn_1_C15DC(void* self, s32 bit);
void fn_1_C1604(void* self, s32 bit, s32 v);

extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_1E0A4;

static u32 gv(u32 off) { return *(u32*)((u8*)lbl_1_bss_3ECE4 + off); }

// Writes the low n bits of value, LSB first, if they fit in the stream.
static void put_bits(Stream* s, u32 value, u32 n) {
    if (s->pos + n > s->cap) {
        return;
    }
    for (u32 i = 0; i < n; i++) {
        u32 p = s->pos + i;
        u8 mask = (u8)(1u << (p & 7));
        if ((value >> i) & 1) {
            s->buf[p >> 3] |= mask;
        } else {
            s->buf[p >> 3] &= (u8)~mask;
        }
    }
    s->pos += n;
}

// Float delta of the 0x70..0x78 vector against fn_1_AE61C's output.
static void put_delta(Stream* s, Param* h) {
    f32 out[3];
    fn_1_AE61C(out, *(void**)((u8*)lbl_1_bss_27C0 + 0x50));
    f32 d[3] = {h->f70 - out[0], h->f74 - out[1], h->f78 - out[2]};
    fn_1_28194(s, d, 0x10, -2500.0f, 2500.0f);
}

void fn_1_C0804(Param* h, Stream* s) {
    put_bits(s, h->flags, 0x16);
    put_bits(s, fn_1_53774(h->owner) != 0, 1);

    if (h->f80 != 0) {
        put_bits(s, 1, 1);
        put_bits(s, h->f80, 5);
        put_bits(s, h->f84, 2);
    } else {
        put_bits(s, 0, 1);
    }

    for (u32 k = 0; k < 0x16; k++) {
        if (!(h->flags & (1u << k))) {
            continue;
        }
        put_bits(s, (h->bits >> k) & 1, 1);
        switch (k) {
        case 21:
            put_bits(s, (u8)h->f7C != 0, 1);
            if ((u8)h->f7C == 0) {
                put_delta(s, h);
            }
            break;
        case 8:
            put_bits(s, h->f2C, 2);
            break;
        case 3:
            put_bits(s, (u8)h->f68 != 0, 1);
            break;
        }
    }
}

void fn_1_C1010(Param* h, u32 id, u8 sel, u32 val) {
    u8 hasBit = fn_1_C15BC(h, id);
    u8 hasBit2 = fn_1_C15DC(h, id);
    u8 hasUnk = fn_1_5744C(h->owner);
    u8 cfg = sel;
    u32 wrote = 0;
    Obj* o = h->owner;

    switch (id) {
    case 21:
        h->f64 = 0x1F40;
        wrote = 1;
        h->f7C = 0;
        break;
    case 19: {
        s32 v = 0x7D0;
        if (val != 0) {
            v = (s32)val;
        }
        if (hasBit == 0 || v > h->f5C) {
            h->f5C = v;
        }
        wrote = 1;
        break;
    }
    case 20:
        h->f60 = (val != 0) ? val : 0x1F4;
        wrote = 1;
        break;
    case 6:
        wrote = 1;
        break;
    case 0:
        h->f10 = 0x2EE0;
        wrote = 1;
        break;
    case 1:
        h->f14 = hasUnk != 0 ? gv(0x120) : gv(0x11C);
        wrote = 1;
        break;
    case 2: {
        s32 v = (s32)(hasUnk != 0 ? gv(0xF0) : gv(0xEC));
        if (hasBit == 0 || v > h->f18) {
            h->f18 = v;
        }
        wrote = 1;
        break;
    }
    case 7:
        wrote = 1;
        break;
    case 3:
        if (val & 1) {
            h->f68 = 1;
        } else {
            h->f68 = 0;
            fn_1_573D4(o, 1);
        }
        h->f1C = (cfg != 0) ? 0x2EE0 : 0x1F40;
        wrote = 1;
        break;
    case 4:
        h->f20 = 0x1F40;
        wrote = 1;
        break;
    case 5:
        h->f24 = 0x1F40;
        wrote = 1;
        if (fn_1_C15BC(h, 4) != 0) {
            fn_1_C1604(h, 4, 0);
        }
        break;
    case 9: {
        h->f38 = (hasUnk != 0) ? gv(0x1CC) : gv(0x1C8);
        wrote = 1;
        ObjSub* sub = o->f80;
        h->f80 = sub->f8;
        h->f84 = sub->fC;
        fn_1_AEDB0(sub, 0, 0);
        break;
    }
    case 10:
        if (hasBit != 0 && hasBit2 != 0) {
            s32 v = (s32)(cfg != 0 ? gv(0x20C) : gv(0x208));
            if (v > h->f3C) {
                h->f3C = v;
            }
            cfg = 1;
        } else if (cfg != 0) {
            h->f3C = gv(0x20C);
        } else {
            h->f3C = gv(0x208);
        }
        if (fn_1_C15BC(h, 0xB) != 0) {
            fn_1_C1604(h, 0xB, 0);
        }
        if (o->f90 > 0) {
            fn_1_574AC(o, 0);
        }
        wrote = 1;
        break;
    case 11:
        h->f40 = (cfg != 0) ? gv(0x234) : gv(0x230);
        wrote = 1;
        if (o->f38 & 2) {
            ObjSub* sub = o->f80;
            if (sub->f8 != 0) {
                fn_1_AEDB0(sub, fn_1_7C30C(lbl_1_bss_1E0A4, o, 0), 1);
            }
        }
        if (fn_1_C15BC(h, 0xA) != 0) {
            fn_1_C1604(h, 0xA, 0);
        }
        if (o->f90 > 0) {
            fn_1_574AC(o, 0);
        }
        break;
    case 12:
        wrote = 1;
        break;
    case 13:
        h->f44 = (s32)gv(0x24C);
        wrote = 1;
        break;
    case 14:
        h->f48 = (s32)gv(0x2A8);
        wrote = 1;
        break;
    case 15:
        h->f4C = (s32)gv(0x248);
        wrote = 1;
        break;
    case 16:
        h->f50 = (s32)gv(0x2C0);
        fn_1_574B4(o, h->f50);
        wrote = 1;
        break;
    case 17:
        h->f54 = (s32)gv(0x294);
        wrote = 1;
        break;
    case 18:
        h->f58 = (s32)gv(0x29C);
        wrote = 1;
        break;
    }

    if (wrote != 0) {
        if (id != 3 || h->f68 == 0) {
            fn_1_94828(o->f78, (s32)id, cfg, 0);
        }
        h->flags |= 1u << id;
        fn_1_C1584(h, id, cfg);
    }
}

}  // extern "C"
