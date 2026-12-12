// REL unit .text 0x29408C..0x29417C (Havok physics): frame flag update and a
// velocity accumulation over a body list.
//
// fn_1_29408C(self, u8 flag) stores the flag at +0xA4, asks the helper object
// at +0x80 (vtable slot 0x10) whether it is idle and sets +0xA5 when it is
// idle and the flag is set.
// fn_1_2940FC(self, vec*) walks the count at +0x30 / array at +0x34 and adds
// vec * body[+0x1B0] into the position at +0x80 for every body whose byte
// +0x18 has bit 0x20 set (extlwi/srawi/extsb bit test in retail).
// Read from build/GCNE7D/main_rel/asm/auto/tu_29408c.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, vtable slot,
// bit test and float stores; scheduling only.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" void fn_1_29408C(void* self, u8 flag) {
    B(self, 0xA4) = flag;
    void* helper = P(self, 0x80);
    s32 idle = 0;
    if (helper != 0) {
        void** vt = *(void***)helper;
        s32 r = ((s32 (*)(void*))vt[4])(helper);
        if (r == 0 && B(self, 0xA4) != 0)
            idle = 1;
    }
    B(self, 0xA5) = (u8)idle;
}

extern "C" void fn_1_2940FC(void* self, f32* vec) {
    f32 y = vec[1];
    f32 z = vec[2];
    f32 x = vec[0];
    u32* p = (u32*)W(self, 0x34);
    u32* end = (u32*)((u8*)p + 4 * W(self, 0x30));
    while (p != end) {
        void* body = (void*)*p;
        if ((B(body, 0x18) & 0x20) != 0) {
            f32 s = F(body, 0x1B0);
            F(body, 0x80) += s * x;
            F(body, 0x84) += s * y;
            F(body, 0x88) += s * z;
        }
        p++;
    }
}
