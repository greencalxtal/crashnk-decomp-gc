// REL unit .text 0x145170..0x145528: forwarding wrappers around the member
// object at +0x68 (its vtable pointer is at +0x4), plus the string helpers
// fn_1_145230 and fn_1_1452F4.
// Equivalent. The one-slot wrappers pass the caller's r4 through unchanged,
// so it is a parameter here.

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern "C" {
unsigned long strlen(const char *);
char *strcpy(char *, const char *);
void fn_1_13A2DC(u8 *buf, s32 n, const char *fmt, ...);
extern u8 lbl_1_data_1C830[];
}

static void *vfn(void *obj, u32 vtOff, u32 slot) {
    return *(void **)((u8 *)*(void **)((u8 *)obj + vtOff) + slot);
}

typedef s32 (*FnA)(void *, void *);
typedef s32 (*FnIdx)(void *, u32, u32, u32, u32);
typedef void (*FnBS)(void *, char *, u32);

static void *member(void *self) {
    return *(void **)((u8 *)self + 0x68);
}

extern "C" s32 fn_1_145170(void *self, void *a4) {
    void *m = member(self);
    return ((FnA)vfn(m, 4, 0xC))(m, a4);
}

extern "C" s32 fn_1_1451A0(void *self, void *a4) {
    void *m = member(self);
    return ((FnA)vfn(m, 4, 0x10))(m, a4);
}

extern "C" s32 fn_1_1451D0(void *self, void *a4) {
    void *m = member(self);
    return ((FnA)vfn(m, 4, 0x14))(m, a4);
}

extern "C" s32 fn_1_145200(void *self, void *a4) {
    void *m = member(self);
    return ((FnA)vfn(m, 4, 0x18))(m, a4);
}

// Turns each backslash-n pair in buf into a newline, closing the gap.
extern "C" void fn_1_145230(void *self, void *a4) {
    char *buf = (char *)a4;
    void *m = member(self);
    ((FnA)vfn(m, 4, 0x1C))(m, buf);
    for (u32 i = 0; buf[i] != 0; i++) {
        char *p = buf + i;
        if (*p == '\\' && p[1] == 'n') {
            *p = '\n';
            strcpy(p + 1, p + 2);
        }
    }
}

#ifdef PORT
// The retail wrapper is a tail call that leaves r5/r6 alone, so the caller's
// dst and size reach the target. x86 needs them as parameters to forward them.
typedef void *(*FnB4)(void *, void *, void *, void *);
extern "C" void *fn_1_1452C4(void *self, void *a4, void *a5, void *a6) {
    void *m = member(self);
    return ((FnB4)vfn(m, 4, 0x20))(m, a4, a5, a6);
}
#else
extern "C" s32 fn_1_1452C4(void *self, void *a4) {
    void *m = member(self);
    return ((FnA)vfn(m, 4, 0x20))(m, a4);
}
#endif

// Formats the member's value into the tail of buf, up to the room it leaves.
extern "C" void fn_1_1452F4(void *self, char *buf, u32 size) {
    void *m = member(self);
    ((FnBS)vfn(m, 4, 0x24))(m, buf, size);
    u32 N = *(u32 *)((u8 *)member(self) + 0xC);
    if (N <= 1) {
        return;
    }
    u32 r31 = ((N + 15) >> 4) + 1;
    u32 L = (u32)strlen(buf);
    u32 room = size - r31;
    u32 len = (L >= room) ? room : L;
    void *m2 = member(self);
    fn_1_13A2DC((u8 *)buf + len, (s32)r31, (const char *)lbl_1_data_1C830,
                *(u32 *)((u8 *)m2 + 0x10));
}

extern "C" s32 fn_1_1453A0(void *self, void *a4) {
    *(u32 *)((u8 *)self + 0x3C) = 0;
    void *m = member(self);
    return ((FnA)vfn(m, 4, 0x28))(m, a4);
}

extern "C" s32 fn_1_1453D8(void *self, void *a4) {
    *(u32 *)((u8 *)self + 0x3C) = 0;
    void *m = member(self);
    return ((FnA)vfn(m, 4, 0x2C))(m, a4);
}

// Appends one entry: the index is self's counter, then the caller's three args.
extern "C" s32 fn_1_145410(void *self, u32 a4, u32 a5, u32 a6) {
    u32 idx = *(u32 *)((u8 *)self + 0x3C);
    *(u32 *)((u8 *)self + 0x3C) = idx + 1;
    void *m = member(self);
    return ((FnIdx)vfn(m, 4, 0x30))(m, idx, a4, a5, a6);
}

extern "C" s32 fn_1_145464(void *self, u32 a4, u32 a5, u32 a6) {
    u32 idx = *(u32 *)((u8 *)self + 0x3C);
    *(u32 *)((u8 *)self + 0x3C) = idx + 1;
    void *m = member(self);
    return ((FnIdx)vfn(m, 4, 0x34))(m, idx, a4, a5, a6);
}

extern "C" s32 fn_1_1454B8(void *self, void *a4) {
    ((FnA)vfn(self, 4, 0x8C))(self, a4);
    *(u8 *)((u8 *)self + 0x40) = 1;
    void *p = *(void **)self;
    *(u32 *)((u8 *)self + 0x44) = (u32)((FnA)vfn(p, 0, 0x1C))(p, a4);
    *(void **)((u8 *)self + 0x48) = a4;
    return 1;
}
