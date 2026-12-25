// REL unit .text 0x1C444C..0x1C4D6C (from tu_1c444c).
//
// fn_1_1C444C(pool90, value): like rel_1c3dd8 (zero table entries at +0x90
//   equal to value, trim trailing zeros by +0x94 count), then
//   fn_8004F544(pool90, value, r5..r10) (incoming args pass through).
// fn_1_1C44F8(self): slot64(self+0x14, self+0x8).
// fn_1_1C4530(self): release self+0x18 (and clear if it was set); slot64
//   (self+0x14, 0); release+clear self+0x8; release+clear self+0x14.
// fn_1_1C4604(self): fn_800A6E3C(*(self+0x14)+0x110, self+0x1C);
//   fn_800FD04C(*(self+0x14), self+0x5C); slot70(*(self+0x14));
//   slot58(*(self+0x14), *(self+0xC)); r = slot6C(*(self+0x14)); if r
//   addref r; release self+0x18; self+0x18 = r.
// fn_1_1C46D0(self): slot2B0(self+0x8, 2); fn_800A66FC(&sp8) twice;
//   slot31C(self+0x8, 0, self+0x1C); slot31C(...,1,self+0x5C);
//   slot330(self+0x8, 2, &sp8); slot31C(...,2,&sp8); if *56B98:
//   slot50/slot54(*56B98, self+0x8), slot54(self+0x18, self+0x8),
//   slot58(*56B98, self+0x8), slot5C(*56B98, self+0x14); else just
//   slot54(self+0x18, self+0x8).
// fn_1_1C483C(self, arg): obj=self+0x8; count = obj+0x1C ? *(obj+0x1C+8) : 0;
//   for i<count: fn_8011302C(&sp8, obj, count-i-1); release sp8;
//   fn_80112E94(obj, arg).
// fn_1_1C48E8(self, obj, flag, unused, timeHi, timeLo, mode): start =
//   slot5C(*80233CF8, obj); slotEC(obj, (u32)start, high(start+time),
//   low(start+time)); self+0x94 (byte) = flag; if mode==0x402 or
//   (mode==0x403 and stored+0x70 signed <= 0): t = slotF8(obj); dur = t;
//   if self+0x68: dur = min(t, (slotF0(old)+slotF8(old))-start) signed;
//   if dur > 0: self+0x98 = 1.0f/(f32)dur; store start at +0x70/+0x74;
//   fn_800AAAA8(self+0x84, self+0x20); fn_800A6EFC(self+0x20, self+0x78);
//   else store -1/-1. Otherwise store -1/-1. Tail: addref obj; release
//   old self+0x68; self+0x68 = obj. (r6 entry register is never read.)
// fn_1_1C4B50(self, unused, curHi, curLo): obj=self+0x68; if !obj return;
//   if stored+0x70/+0x74 both -1: fade=1.0f else fade = clamp01(
//   self+0x98 * (f32)(cur-stored)); if self+0x94 byte: cur -= 2*slotF0(obj)
//   + slotF8(obj); if fade==1.0f: store -1/-1; slot50(obj, self+0x20);
//   return. Else t2=2*fade-fade*fade; slot50(obj, &sp34);
//   fn_800A6EFC(&sp34, &sp28); fn_800AAAA8(&sp18, &sp34);
//   sp28 = (1-t2)*self+0x78vec + t2*sp28; fn_800AB260(&sp8, self+0x84,
//   &sp18, t2, scaled z/y/x, 1-t2); fn_800A76F8(self+0x20, &sp8);
//   fn_800A6EE0(self+0x20, &sp28).
//
// EQUIVALENT (docs/EQUIVALENT.md): same calls, arguments, offsets and
// stores as retail (checked against the disassembly, including the
// pass-through r4 to slot5C and the r4/r5/r6 slotEC registers); the
// 64-bit time arithmetic is written with s64 values and GC/2.7
// schedules/registers it differently (W9 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef unsigned long long u64;
typedef long long s64;

struct RefObj {
    u32 pad0;   // 0x00
    u32 refs;   // 0x04
};

struct Pool90 {
    char pad0[0x90];
    u32* f90;  // 0x90
    s32 f94;   // 0x94
};

struct Self {
    char pad0[8];    // 0x00
    void* f08;       // 0x08
    u32 f0C;         // 0x0C
    char pad10[4];   // 0x10
    void* f14;       // 0x14
    void* f18;       // 0x18
};

struct Self48 {
    char pad0[0x20];
    char f20[0x48];  // 0x20..0x67
    void* f68;       // 0x68
    char pad6C[4];
    u32 f70;         // 0x70
    u32 f74;         // 0x74
    f32 f78;         // 0x78
    f32 f7C;         // 0x7C
    f32 f80;         // 0x80
    char f84[0x10];  // 0x84..0x93
    u8 f94;          // 0x94
    char pad95[3];
    f32 f98;         // 0x98
};

extern "C" {
extern void* lbl_1_bss_56B98;
extern void* lbl_80233CF8;
extern f32 lbl_1_rodata_170F0;
extern f32 lbl_1_rodata_170F4;
extern f32 lbl_1_rodata_17128;

void fn_8004F544(void* self, void* ptr, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void fn_800590E4(void* p);
void fn_800A66FC(void* a);
void fn_800A6E3C(void* a, void* b);
void fn_800A6EE0(void* a, void* b);
void fn_800A6EFC(void* a, void* b);
void fn_800A76F8(void* a, void* b);
void fn_800AAAA8(void* a, void* b);
void fn_800AB260(void* a, void* b, void* c, f32 d, f32 e, f32 f, f32 g, f32 h);
void fn_800FD04C(void* a, void* b);
void fn_80112E94(void* a, void* b);
void fn_8011302C(void** a, void* b, s32 c);
}

static inline void refAdd(void* p) {
    if (p != 0) {
        ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
    }
}

static inline void refRelease(void* p) {
    if (p != 0) {
        RefObj* r = (RefObj*)p;
        r->refs = r->refs - 1;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void callSlotVV(void* obj, s32 slot, void* a) {
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[slot / 4])(obj, a);
}

static inline void callSlotVI(void* obj, s32 slot, s32 a) {
    void** vt = *(void***)obj;
    ((void (*)(void*, s32))vt[slot / 4])(obj, a);
}

static inline void callSlotVII(void* obj, s32 slot, s32 a, void* b) {
    void** vt = *(void***)obj;
    ((void (*)(void*, s32, void*))vt[slot / 4])(obj, a, b);
}

static inline void callSlotV(void* obj, s32 slot) {
    void** vt = *(void***)obj;
    ((void (*)(void*))vt[slot / 4])(obj);
}

static inline void* callSlotPtr(void* obj, s32 slot) {
    void** vt = *(void***)obj;
    return ((void* (*)(void*))vt[slot / 4])(obj);
}

static inline u64 callSlotU64(void* obj, s32 slot) {
    void** vt = *(void***)obj;
    return ((u64 (*)(void*))vt[slot / 4])(obj);
}

static inline void trimPool90(Pool90* self, u32 value) {
    s32 i;
    for (i = 0; i < self->f94; i++) {
        if (self->f90[i] == value) {
            self->f90[i] = 0;
        }
    }
    for (i = self->f94 - 1; i >= 0; i--) {
        if (self->f90[i] == 0) {
            continue;
        }
        self->f94 = i + 1;
        goto done;
    }
    self->f94 = 0;
done:
    ;
}

// r5..r10 are passed through untouched to fn_8004F544.
extern "C" void fn_1_1C444C(Pool90* self, u32 value, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    trimPool90(self, value);
    fn_8004F544(self, (void*)value, b, c, d, e, f, g);
}

extern "C" void fn_1_1C44F8(Self* self) {
    callSlotVV(self->f14, 0x64, self->f08);
}

extern "C" void fn_1_1C4530(Self* self) {
    if (self->f18 != 0) {
        refRelease(self->f18);
        self->f18 = 0;
    }
    callSlotVI(self->f14, 0x64, 0);
    if (self->f08 != 0) {
        refRelease(self->f08);
    }
    self->f08 = 0;
    if (self->f14 != 0) {
        refRelease(self->f14);
    }
    self->f14 = 0;
}

extern "C" void fn_1_1C4604(Self* self) {
    void* result;

    fn_800A6E3C((char*)self->f14 + 0x110, (char*)self + 0x1C);
    fn_800FD04C(self->f14, (char*)self + 0x5C);
    callSlotV(self->f14, 0x70);
    callSlotVV(self->f14, 0x58, (void*)self->f0C);
    result = callSlotPtr(self->f14, 0x6C);
    refAdd(result);
    refRelease(self->f18);
    self->f18 = result;
}

extern "C" void fn_1_1C46D0(Self* self) {
    char sp8[64];
    void* g;

    callSlotVI(self->f08, 0x2B0, 2);
    fn_800A66FC(sp8);
    fn_800A66FC(sp8);
    callSlotVII(self->f08, 0x31C, 0, (char*)self + 0x1C);
    callSlotVII(self->f08, 0x31C, 1, (char*)self + 0x5C);
    callSlotVII(self->f08, 0x330, 2, sp8);
    callSlotVII(self->f08, 0x31C, 2, sp8);
    g = lbl_1_bss_56B98;
    if (g != 0) {
        callSlotVV(g, 0x50, self->f08);
        callSlotVV(g, 0x54, self->f08);
        callSlotVV(self->f18, 0x54, self->f08);
        callSlotVV(g, 0x58, self->f08);
        callSlotVV(g, 0x5C, self->f14);
        return;
    }
    callSlotVV(self->f18, 0x54, self->f08);
}

extern "C" void fn_1_1C483C(void* self, void* arg) {
    void* obj = *(void**)((char*)self + 8);
    void* sub = *(void**)((char*)obj + 0x1C);
    s32 count = (sub != 0) ? *(s32*)((char*)sub + 8) : 0;
    s32 i;
    void* sp8;

    for (i = 0; i < count; i++) {
        sp8 = 0;
        fn_8011302C(&sp8, obj, (count - i) - 1);
        refRelease(sp8);
    }
    fn_80112E94(obj, arg);
}

extern "C" void fn_1_1C48E8(Self48* self, void* obj, u8 flag, s32 unused,
                            u32 timeHi, u32 timeLo, s32 mode) {
    u64 timeU = ((u64)timeHi << 32) | timeLo;
    u64 startU;
    u64 endU;
    s64 stored;
    s64 dur;
    s64 t;
    void* old;

    {
        void** vt = *(void***)lbl_80233CF8;
        startU = ((u64 (*)(void*, void*))vt[0x5C / 4])(lbl_80233CF8, obj);
    }
    endU = startU + timeU;
    {
        void** vt = *(void***)obj;
        ((void (*)(void*, u32, u32, u32))vt[0xEC / 4])(
            obj, (u32)startU, (u32)(endU >> 32), (u32)endU);
    }
    self->f94 = flag;
    stored = (s64)(((u64)self->f70 << 32) | self->f74);
    if (mode == 0x402 || (mode == 0x403 && stored <= 0)) {
        t = (s64)callSlotU64(obj, 0xF8);
        dur = t;
        if (self->f68 != 0) {
            s64 a = (s64)callSlotU64(self->f68, 0xF0);
            s64 b = (s64)callSlotU64(self->f68, 0xF8);
            s64 d = (a + b) - (s64)startU;
            s64 sel = (t < d) ? t : d;
            if (sel <= 0) {
                dur = 0;
            } else {
                dur = (t < d) ? t : d;
            }
        }
        if (dur > 0) {
            self->f98 = lbl_1_rodata_170F0 / (f32)dur;
            self->f74 = (u32)startU;
            self->f70 = (u32)(startU >> 32);
            fn_800AAAA8(self->f84, self->f20);
            fn_800A6EFC(self->f20, &self->f78);
        } else {
            self->f74 = 0xFFFFFFFF;
            self->f70 = 0xFFFFFFFF;
        }
    } else {
        self->f74 = 0xFFFFFFFF;
        self->f70 = 0xFFFFFFFF;
    }
    refAdd(obj);
    old = self->f68;
    refRelease(old);
    self->f68 = obj;
}

extern "C" void fn_1_1C4B50(Self48* self, s32 unused, u32 curHi, u32 curLo) {
    void* obj = self->f68;
    f32 fade;
    u64 curU;
    u64 adjU;

    if (obj == 0) {
        return;
    }
    curU = ((u64)curHi << 32) | curLo;
    if (((self->f70 ^ 0xFFFFFFFF) | (self->f74 ^ 0xFFFFFFFF)) == 0) {
        fade = lbl_1_rodata_170F0;
    } else {
        s64 stored = (s64)(((u64)self->f70 << 32) | self->f74);
        f32 tmp = self->f98 * (f32)((s64)curU - stored);
        f32 t = tmp;
        fade = lbl_1_rodata_170F4;
        if (t < lbl_1_rodata_170F0) {
            t = tmp;
        } else {
            t = lbl_1_rodata_170F0;
        }
        if (t > lbl_1_rodata_170F4) {
            fade = lbl_1_rodata_170F0;
            if (tmp < lbl_1_rodata_170F0) {
                fade = tmp;
            }
        }
    }
    adjU = curU;
    if (self->f94 != 0) {
        u64 a = callSlotU64(obj, 0xF0);
        u64 b = callSlotU64(obj, 0xF8);
        adjU = curU - ((a << 1) + b);
    }
    if (fade == lbl_1_rodata_170F0) {
        self->f74 = 0xFFFFFFFF;
        self->f70 = 0xFFFFFFFF;
        callSlotVV(obj, 0x50, self->f20);
        return;
    }
    {
        f32 sp34[3];
        f32 sp28[3];
        f32 sp18[3];
        f32 sp8[3];
        f32 t2 = lbl_1_rodata_17128 * fade - fade * fade;
        f32 scaled0;
        f32 scaled1;
        f32 scaled2;
        f32 inv;

        callSlotVV(obj, 0x50, sp34);
        fn_800A6EFC(sp34, sp28);
        fn_800AAAA8(sp18, sp34);
        scaled0 = sp28[0] * t2;
        scaled1 = sp28[1] * t2;
        scaled2 = sp28[2] * t2;
        inv = lbl_1_rodata_170F0 - t2;
        sp28[0] = inv * self->f78 + scaled0;
        sp28[1] = inv * self->f7C + scaled1;
        sp28[2] = inv * self->f80 + scaled2;
        fn_800AB260(sp8, self->f84, sp18, t2, scaled2, scaled1, scaled0, inv);
        fn_800A76F8(self->f20, sp8);
        fn_800A6EE0(self->f20, sp28);
    }
}
