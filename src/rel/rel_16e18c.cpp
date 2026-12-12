// REL unit .text 0x16E18C..0x16ED98: ring-buffer packet IO over the
// singleton at lbl_1_bss_49064. fn_1_16E18C/fn_1_16E3E8/fn_1_16E650
// peek a 0x18-byte header from the ring at self->0x3C/self->0x40
// (wrapping reads), drop it when its timestamp word is past the
// singleton clock at +0x9E8, consume a payload of spC bytes, and
// dispatch through slot 0x18 of self+4. fn_1_16E860 pushes a header
// and payload into the ring (twice when fn_1_16ED14 says the timer
// at +0x24 has passed). fn_1_16EB4C/fn_1_16EC08/fn_1_16ED14 are the
// float timer helpers over the +0x24 sub-object (slot 0x20).
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed char s8;
typedef float f32;
typedef double f64;

extern "C" {
extern float lbl_1_rodata_169E8;
extern void* memcpy(void* dst, const void* src, u32 n);
extern f64 fn_80082208();
extern void fn_1_1789D0(void* out);
}

struct Rel16E18CBig {
    u8 pad0[0x9E8];
    u32 f9E8;
    u32 f9EC;
};

extern "C" Rel16E18CBig* lbl_1_bss_49064;

struct Rel16E18CRingBuf {
    u8* f4;
    u32 f8;
};

struct Rel16E18CRing {
    u8 pad0[4];
    Rel16E18CRingBuf* f4;
    u32 f8;
    u32 fC;
};

struct Rel16E18CRingHolder {
    u8 pad0[4];
    Rel16E18CRing* f4;
};

struct Rel16E18CHdr {
    u32 f0;
    u32 f4;
    s32 f8;
    s32 fC;
    u16 f10;
    s8 f12;
    u8 pad13[5];
};

struct Rel16E18CMgr {
    u8 pad0[4];
    void* f4;
    u8 pad8[0x18];
    u8 f20;
    u8 pad21[0x1B];
    Rel16E18CRingHolder* f3C;
    Rel16E18CRingHolder* f40;
    void* f44;
};

struct Rel16E18CTimer {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    u32 f10;
    f32 f14;
    s32 f18;
    f32 f1C;
    u8 pad20[4];
    void* f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u32 f34;
};

typedef f32 (*Rel16E18CSlot20)(void* obj, f32 arg);
typedef u32 (*Rel16E18CSlot14)(void* obj, void* arg);
typedef s32 (*Rel16E18CSlot18)(void* obj, void* out, u32 len, s32 a, void* pair, s8 flag);

#define REL16E18C_SLOT20(timer) \
    ((Rel16E18CSlot20)(*(void***)((char*)(timer) + 0x24))[0x20 / 4])((char*)(timer) + 0x24, lbl_1_rodata_169E8)

static inline u32 Rel16E18CAvailable(Rel16E18CRing* ring) {
    Rel16E18CRingBuf* buf = ring->f4;
    if (ring->fC >= ring->f8) {
        return ring->fC - ring->f8;
    }
    return ring->fC + (buf->f8 - ring->f8);
}

static inline void Rel16E18CCopyWrap(Rel16E18CRing* ring, void* dst, u32 len) {
    u32 n1 = ring->f4->f8 - ring->f8;
    if (n1 > len) {
        n1 = len;
    }
    memcpy(dst, ring->f4->f4 + ring->f8, n1);
    if ((len - n1) != 0) {
        u32 pos = ring->f8 + n1;
        if (pos >= ring->f4->f8) {
            pos = 0;
        }
        memcpy((u8*)dst + n1, ring->f4->f4 + pos, len - n1);
    }
}

#define REL16E18C_READPACKET(holder, now, hdr, out, result) do { \
    Rel16E18CRing* ring_ = (holder)->f4; \
    if (Rel16E18CAvailable(ring_) == 0) { (result) = 0; break; } \
    Rel16E18CCopyWrap(ring_, (hdr), 0x18); \
    if ((hdr)->f0 > (now)) { (result) = 0; break; } \
    ring_->f8 = (ring_->f8 + 0x18) % ring_->f4->f8; \
    Rel16E18CCopyWrap(ring_, (out), (hdr)->f4); \
    ring_->f8 = (ring_->f8 + (hdr)->f4) % ring_->f4->f8; \
    (result) = 1; \
} while (0)


static inline void Rel16E18CPush(Rel16E18CRingHolder* holder, const void* data, u32 len) {
    Rel16E18CRing* ring = holder->f4;
    u32 n1 = ring->f4->f8 - ring->fC;
    if (n1 > len) {
        n1 = len;
    }
    memcpy(ring->f4->f4 + ring->fC, data, n1);
    ring->fC += n1;
    if (ring->fC >= ring->f4->f8) {
        ring->fC = 0;
    }
    if ((len - n1) != 0) {
        memcpy(ring->f4->f4 + ring->fC, (const u8*)data + n1, len - n1);
        ring->fC += len - n1;
    }
}

typedef u32 (*Rel16E18CSlot14b)(void* obj, void* arg);
extern "C" u8 fn_1_16ED14(Rel16E18CTimer* timer);
extern "C" u32 fn_1_16EB4C(Rel16E18CTimer* timer, u32 arg1, u32 arg2);
extern "C" u8 fn_1_16EC08(Rel16E18CTimer* timer, u32 arg1);
extern "C" void fn_1_16E860(Rel16E18CMgr* mgr, Rel16E18CRingHolder* holder, u32 now, u32* arg3, u32 arg4, s32 arg5, void* arg6, s8 arg7);

extern "C" u32 fn_1_16E18C(Rel16E18CMgr* self, u32* arg1, s32 arg2, void* arg3) {
    void* obj = self->f4;
    Rel16E18CHdr hdr;
    u32 now;
    u32 r;
    if (self->f20 == 0) {
        return ((Rel16E18CSlot14)(*(void***)((char*)obj + 4))[0x14 / 4])(obj, arg1);
    }
    now = lbl_1_bss_49064->f9E8;
    r = ((Rel16E18CSlot14b)(*(void***)((char*)obj + 4))[0x14 / 4])(obj, lbl_1_bss_49064);
    if (r != 0) {
        fn_1_16E860(self, self->f3C, now, arg1, r, arg2, arg3, 0);
    }
    fn_1_1789D0(&hdr.fC);
    s32 ok_;
    REL16E18C_READPACKET(self->f3C, now, &hdr, arg1, ok_);
    if (ok_ != 0) {
        *(s32*)arg3 = hdr.fC;
        *(u32*)((char*)arg3 + 4) = hdr.f10;
        return hdr.f4;
    }
    return 0;
}

extern "C" s32 fn_1_16E3E8(Rel16E18CMgr* self, void* arg1, u32* arg2, u32 arg3, s32 arg4, s32 arg5) {
    void* obj = self->f4;
    u32 now = lbl_1_bss_49064->f9E8;
    Rel16E18CHdr hdr;
    if (self->f20 == 0) {
        return ((Rel16E18CSlot18)(*(void***)((char*)obj + 4))[0x18 / 4])(obj, arg1, (u32)arg2, arg3, (void*)arg4, (s8)arg5);
    }
    fn_1_16E860(self, self->f40, now, (u32*)arg1, (u32)arg2, arg3, (void*)arg4, (s8)arg5);
    fn_1_1789D0(&hdr.fC);
    for (;;) {
        s32 ok_;
        REL16E18C_READPACKET(self->f40, now, &hdr, self->f44, ok_);
        if (ok_ == 0) {
            return 1;
        }
        if (((Rel16E18CSlot18)(*(void***)((char*)obj + 4))[0x18 / 4])(obj, self->f44, hdr.f4, hdr.f8, &hdr.fC, hdr.f12) == 0) {
            return 0;
        }
    }
}

extern "C" void fn_1_16E650(Rel16E18CMgr* self) {
    Rel16E18CHdr hdr;
    u32 now;
    if (self->f20 == 0) {
        return;
    }
    now = lbl_1_bss_49064->f9E8;
    fn_1_1789D0(&hdr.fC);
    for (;;) {
        void* obj;
        s32 ok_;
        REL16E18C_READPACKET(self->f40, now, &hdr, self->f44, ok_);
        if (ok_ == 0) {
            break;
        }
        obj = self->f4;
        ((Rel16E18CSlot18)(*(void***)((char*)obj + 4))[0x18 / 4])(obj, self->f44, hdr.f4, hdr.f8, &hdr.fC, hdr.f12);
    }
}

extern "C" void fn_1_16E860(Rel16E18CMgr* mgr, Rel16E18CRingHolder* holder, u32 now, u32* arg3, u32 arg4, s32 arg5, void* arg6, s8 arg7) {
    Rel16E18CHdr hdr;
    if (fn_1_16EC08((Rel16E18CTimer*)mgr, now) == 0) {
        fn_1_1789D0(&hdr.fC);
        hdr.f0 = fn_1_16EB4C((Rel16E18CTimer*)mgr, now, arg4);
        hdr.f4 = arg4;
        hdr.f8 = arg5;
        hdr.fC = *(s32*)arg6;
        hdr.f10 = *(u16*)((char*)arg6 + 4);
        hdr.f12 = arg7;
        Rel16E18CPush(holder, &hdr, 0x18);
        Rel16E18CPush(holder, arg3, arg4);
        if (fn_1_16ED14((Rel16E18CTimer*)mgr) != 0) {
            Rel16E18CPush(holder, &hdr, 0x18);
            Rel16E18CPush(holder, arg3, arg4);
        }
    }
}


extern "C" u32 fn_1_16EB4C(Rel16E18CTimer* timer, u32 arg1, u32 arg2) {
    f32 t = (f32)timer->fC;
    REL16E18C_SLOT20(timer);
    return arg1 + (timer->f8 + (s32)(-t * (f32)fn_80082208()) + (s32)(arg2 / timer->f10));
}

extern "C" u8 fn_1_16EC08(Rel16E18CTimer* timer, u32 arg1) {
    f32 ret;
    if (timer->f30 != 0) {
        if (arg1 < timer->f34) {
            return 1;
        }
        timer->f30 = 0;
    }
    ret = REL16E18C_SLOT20(timer);
    if (timer->f14 > ret) {
        f32 t = (f32)timer->f18;
        REL16E18C_SLOT20(timer);
        timer->f34 = arg1 + (s32)(-t * (f32)fn_80082208());
        timer->f30 = 1;
        return 1;
    }
    return 0;
}

extern "C" u8 fn_1_16ED14(Rel16E18CTimer* timer) {
    f32 ret = REL16E18C_SLOT20(timer);
    return (u8)(timer->f1C > ret);
}

