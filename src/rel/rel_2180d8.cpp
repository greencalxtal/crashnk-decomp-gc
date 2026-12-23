// REL unit .text 0x2180D8..0x218300 (was auto/tu_2180d8 before this hand unit).
//
// Three VV effect/sound message hooks. Each posts a 3-word {tag, arg, word}
// record to the queue at lbl_1_bss_5D550 + 0x3C through fn_1_216C1C.
//
// fn_1_2180D8: sets bit 0 of +0x18, bumps the counter at +0x04, formats the
// object's name into the message's name field (fn_1_2146F4) and posts tag 0
// with the object; returns 1.
// fn_1_218144: posts tag 1 with the argument.
// fn_1_218184: posts tag 4 with a scaled value when +0x0C bits 0/1 are set or
// the sub-object's byte +0x0C is nonzero; then posts tag 2 (state +0x24 == 1,
// with the value) or tag 3 (state == 2, argument only); returns whether +0x18
// bits 0/1 are set. The value is (unsigned)(16384 * (+0x10 * +0x14 * sub+0x10)).
//
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Sub {
    u8 pad00[0x0C];
    u8 f0C;   // 0x0C
    u8 pad0D[3];
    f32 f10;  // 0x10
};

struct Obj {
    u8 pad00[0x04];
    u32 f04;          // 0x04
    Sub* f08;         // 0x08
    u32 f0C;          // 0x0C
    f32 f10;          // 0x10
    f32 f14;          // 0x14
    u32 f18;          // 0x18
    const char* f1C;  // 0x1C
    u32 f20;          // 0x20
    s32 f24;          // 0x24
};

// Message record: tag 0/2/4 carry a word, tag 1/3 only the argument.
// fn_1_216C1C copies a whole Command (0x40C bytes, rel_216b88.cpp), so the
// record is padded to that size; tag/arg/word sit where Command's
// type/stream/body.arg are, and the name tail is never written by the hooks.
struct Msg {
    s32 tag;           // 0x00
    void* arg;         // 0x04
    u32 word;          // 0x08
    char name[0x400];  // 0x0C
};
typedef char msg_is_command_size[sizeof(Msg) == 0x40C ? 1 : -1];

extern "C" {
extern u8* lbl_1_bss_5D550;  // queue owner; the queue sits at +0x3C
extern f32 lbl_1_rodata_17830;
void fn_1_216C1C(void* queue, Msg* msg);
void fn_1_2146F4(Obj* self, char* out);
}

extern "C" int fn_1_2180D8(Obj* self, void* arg) {
    Msg msg;  // name tail (msg+0x0C, retail r1+0x14) is built by fn_1_2146F4

    self->f18 = (self->f18 & ~1u) | 1u;
    msg.tag = 0;
    msg.arg = arg;
    msg.word = (u32)self;
    self->f04 = self->f04 + 1;
    fn_1_2146F4(self, msg.name);
    fn_1_216C1C(lbl_1_bss_5D550 + 0x3C, &msg);
    return 1;
}

extern "C" void fn_1_218144(void*, void* arg) {
    Msg msg;  // retail also reserves a 0x420 frame here; mwcc drops the unused scratch

    msg.tag = 1;
    msg.arg = arg;
    fn_1_216C1C(lbl_1_bss_5D550 + 0x3C, &msg);
}

extern "C" int fn_1_218184(Obj* self, void* arg) {
    // Retail order: flags 0x1 then 0x2 of +0x0C, then the sub-object byte.
    s32 send = 1;
    if (!(self->f0C & 1)) {
        if (!(self->f0C & 2)) {
            if (self->f08->f0C == 0) {
                send = 0;
            }
        }
    }
    if (send) {
        Msg msg;
        f32 v = self->f10 * self->f14;
        v = v * self->f08->f10;
        msg.tag = 4;
        msg.arg = arg;
        msg.word = (u32)(lbl_1_rodata_17830 * v);
        fn_1_216C1C(lbl_1_bss_5D550 + 0x3C, &msg);
    }

    if (self->f24 == 1) {
        Msg msg;
        f32 v = self->f10 * self->f14;
        v = v * self->f08->f10;
        msg.tag = 2;
        msg.arg = arg;
        msg.word = (u32)(lbl_1_rodata_17830 * v);
        fn_1_216C1C(lbl_1_bss_5D550 + 0x3C, &msg);
    } else if (self->f24 == 2) {
        Msg msg;
        msg.tag = 3;
        msg.arg = arg;
        fn_1_216C1C(lbl_1_bss_5D550 + 0x3C, &msg);
    }

    s32 ret = 1;
    if (!(self->f18 & 1)) {
        if (!(self->f18 & 2)) {
            ret = 0;
        }
    }
    return ret;
}
