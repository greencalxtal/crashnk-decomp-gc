// REL unit .text 0x973E4..0x97CC8 (kart physics, cold).
//   fn_1_973E4 (0x4E8) reads 3 bytes from a bit stream -> 3 floats (v * 100/255,
//                      v * 10/255, v * 10/255); a read that does not fit yields 0
//   fn_1_978CC (0x120) sets the id at +0x3A0, registers it (99DF4 / 99E58) and
//                      looks up two handles in the table at lbl_1_bss_2C318+4
//   fn_1_979EC (0x224) field initialiser of a ~0x1CC-byte object
//   fn_1_97C10 (0xB8)  removes every entry equal to self from the lists of its
//                      vtable-enumerated children
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): retail inlines a generic
// "copy n bits through a byte-swapped stack temporary" routine for the three
// byte reads; here the byte is assembled directly (endian-neutral).
//
// Flags (cflags_rel, GC/2.7): -O4 -inline auto -fp hardware -lang c++ ...

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))

struct Pair {
    u32 a;
    u32 b;
};

extern "C" {
void fn_1_99DF4(s32 a, s32 b, void* c);
void fn_1_99E58(s32 a, s32 b, void* c);
s32 fn_1_196CF0(u32 a, s32 b, s32 c);
u8 fn_8005A5AC(s32 obj, s32 type);
Pair* fn_1_97CE0(u32* self, Pair* pos);
extern s32 lbl_1_bss_1FE10;
extern s32 lbl_1_bss_2049C;
extern s32 lbl_1_bss_4A0F8;
extern s32 lbl_1_bss_4A100;
extern u8* lbl_1_bss_2C318;
extern f32 lbl_1_bss_68C50[4];
}

// Reader stream (+4 buffer, +0xC position in bits, +0x10 capacity in bits).
struct RStream {
    u8 pad0[4];
    u8* buf;
    u8 pad1[4];
    u32 pos;
    u32 size;
};

static inline u32 rbyte(RStream* s) {
    u32 p = s->pos;
    if (p + 8 > s->size) {
        return 0;
    }
    u32 i = p >> 3;
    u32 sh = p & 7;
    u32 v = s->buf[i] >> sh;
    if (sh) {
        v |= s->buf[i + 1] << (8 - sh);
    }
    s->pos = p + 8;
    return v & 0xFF;
}

extern "C" void fn_1_973E4(f32* out, RStream* s) {
    out[0] = (f32)rbyte(s) * 0.39215687f + 0.0f;
    out[1] = (f32)rbyte(s) * 0.039215688f + 0.0f;
    out[2] = (f32)rbyte(s) * 0.039215688f + 0.0f;
}

extern "C" void fn_1_978CC(void* self, s32 id) {
    S32(self, 0x3A0) = id;
    if (U8(self, 0x3A4) != 0) {
        fn_1_99DF4(lbl_1_bss_2049C, S32(self, 0x3A0), (u8*)self + 0x50);
    } else {
        fn_1_99E58(lbl_1_bss_2049C, S32(self, 0x3A0), (u8*)self + 0x50);
    }
    S32(self, 0xA8) = 0;
    S32(self, 0xAC) = 0;
    u32 tbl = *(u32*)(lbl_1_bss_2C318 + 4);
    if (tbl != 0) {
        s32 h = fn_1_196CF0(tbl, lbl_1_bss_4A100, 0);
        if (h == 0 || fn_8005A5AC(h, lbl_1_bss_4A100) == 0) {
            h = 0;
        }
        S32(self, 0xA8) = h;
        h = fn_1_196CF0(tbl, lbl_1_bss_4A0F8, 0);
        if (h == 0 || fn_8005A5AC(h, lbl_1_bss_4A0F8) == 0) {
            h = 0;
        }
        S32(self, 0xAC) = h;
    }
}

// Retail reads f7 (the 7th float argument slot) and stores it at +0x7C/+0x17C;
// the dummy floats f1..f6 only place the real argument in f7.
extern "C" void fn_1_979EC(void* o, f32, f32, f32, f32, f32, f32, f32 v) {
    S32(o, 0x40) = 1;
    F32(o, 0x10) = lbl_1_bss_68C50[0];
    F32(o, 0x14) = lbl_1_bss_68C50[1];
    F32(o, 0x18) = lbl_1_bss_68C50[2];
    F32(o, 0x1C) = lbl_1_bss_68C50[3];
    F32(o, 0x20) = lbl_1_bss_68C50[0];
    F32(o, 0x24) = lbl_1_bss_68C50[1];
    F32(o, 0x28) = lbl_1_bss_68C50[2];
    F32(o, 0x2C) = lbl_1_bss_68C50[3];
    F32(o, 0x30) = lbl_1_bss_68C50[0];
    F32(o, 0x34) = lbl_1_bss_68C50[1];
    F32(o, 0x38) = lbl_1_bss_68C50[2];
    F32(o, 0x3C) = lbl_1_bss_68C50[3];
    U8(o, 0x88) = 0;
    F32(o, 0x98) = 0.0f;
    F32(o, 0xA0) = lbl_1_bss_68C50[0];
    F32(o, 0xA4) = lbl_1_bss_68C50[1];
    F32(o, 0xA8) = lbl_1_bss_68C50[2];
    F32(o, 0xAC) = lbl_1_bss_68C50[3];
    U8(o, 0xB0) = 0;
    U8(o, 0xB1) = 0;
    F32(o, 0x94) = 0.0f;
    U8(o, 0xB8) = 0;
    F32(o, 0xB4) = 0.0f;
    F32(o, 0xBC) = 10000.0f;
    U8(o, 0x164) = 1;
    F32(o, 0x44) = 0.0f;
    F32(o, 0x48) = 0.0f;
    F32(o, 0x50) = 0.0f;
    F32(o, 0x4C) = 0.0f;
    F32(o, 0x54) = 0.0f;
    U8(o, 0x58) = 0;
    U8(o, 0x59) = 0;
    U8(o, 0x5A) = 0;
    U8(o, 0x5B) = 0;
    U8(o, 0x5C) = 0;
    U8(o, 0x5D) = 0;
    U8(o, 0x5E) = 0;
    U8(o, 0x5F) = 0;
    U8(o, 0x60) = 0;
    U8(o, 0x61) = 0;
    U8(o, 0x89) = 0;
    F32(o, 0xD0) = 0.0f;
    F32(o, 0xD4) = 0.0f;
    F32(o, 0xD8) = 0.0f;
    F32(o, 0xDC) = 0.0f;
    F32(o, 0x8C) = 0.0f;
    F32(o, 0xC0) = 1.0f;
    F32(o, 0xF0) = 0.0f;
    U8(o, 0xF4) = 0;
    U8(o, 0xF5) = 0;
    F32(o, 0xF8) = 0.0f;
    F32(o, 0x114) = 0.0f;
    F32(o, 0x118) = 0.0f;
    U8(o, 0x111) = 0;
    U8(o, 0x110) = 0;
    F32(o, 0xFC) = 0.0f;
    S32(o, 0x100) = 0;
    S32(o, 0x104) = 0;
    F32(o, 0x108) = 0.0f;
    F32(o, 0x10C) = 0.0f;
    F32(o, 0x148) = 0.0f;
    S32(o, 0x120) = 0xC;
    U8(o, 0x165) = 0;
    U8(o, 0x62) = 0;
    F32(o, 0x70) = 0.0f;
    F32(o, 0x74) = 0.0f;
    F32(o, 0x78) = 1.0f;
    F32(o, 0x7C) = v;
    S32(o, 0x80) = 0;
    S32(o, 0x84) = lbl_1_bss_1FE10 + 4;
    F32(o, 0x170) = 0.0f;
    F32(o, 0x174) = 0.0f;
    F32(o, 0x178) = 0.0f;
    F32(o, 0x17C) = v;
    F32(o, 0x184) = 0.0f;
    F32(o, 0x180) = 0.0f;
    F32(o, 0x188) = 0.0f;
    F32(o, 0x18C) = 0.0f;
    F32(o, 0x190) = 0.0f;
    F32(o, 0x194) = 0.0f;
    F32(o, 0x198) = 0.0f;
    S32(o, 0x19C) = 0;
    S32(o, 0x1A0) = 0;
    F32(o, 0x1A4) = 0.0f;
    S32(o, 0x90) = 0;
    F32(o, 0xE0) = 0.0f;
    F32(o, 0xE4) = 0.0f;
    U8(o, 0xEC) = 0;
    F32(o, 0xE8) = 0.0f;
    F32(o, 0x14C) = 0.0f;
    U8(o, 0x150) = 1;
    F32(o, 0x1B0) = 0.0f;
    S32(o, 0xC4) = -1;
    S32(o, 0xC8) = -1;
    S32(o, 0xCC) = -1;
    S32(o, 0x1B4) = 0;
    S32(o, 0x1B8) = 0;
    S32(o, 0x1BC) = 0;
    S32(o, 0x1C0) = 0;
    S32(o, 0x1C4) = 0;
    S32(o, 0x1C8) = 0;
}

// vtable slot 0x10: child count, slot 0x14: child at index.
struct Node {
    struct VT {
        void* pad[4];
        s32 (*count)(Node*);
        u8* (*child)(Node*, s32);
    } * vt;
};

extern "C" void fn_1_97C10(Node* self) {
    for (s32 i = 0; i < self->vt->count(self); i++) {
        u8* c = self->vt->child(self, i);
        if (c != 0) {
            Pair* p = *(Pair**)(c + 0x10);
            while (p < *(Pair**)(c + 0x10) + *(u32*)(c + 0xC)) {
                if (p->a == (u32)self) {
                    p = fn_1_97CE0((u32*)(c + 8), p);
                } else {
                    p++;
                }
            }
        }
    }
}
