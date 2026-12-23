// REL unit .text 0x144D74..0x145034: size and dispatch helpers on a
// virtual object (self's vtable pointer is at +0x4; the sub-object at +0x1C).
//   fn_1_144D74  total size over n entries; flag at +0x18 picks the layout
//   fn_1_144F24  forwards the result of slot 0x30 to the sub-object
//   fn_1_144F78  releases the current child and promotes the pending one
// Equivalent. The retail code passes r4 through unchanged to some slot calls;
// those calls take it as a parameter here.

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

static void *vfn(void *obj, u32 slot) {
    return *(void **)((u8 *)*(void **)((u8 *)obj + 4) + slot);
}

typedef s32 (*FnV)(void *);
typedef s32 (*FnI)(void *, s32);
typedef s32 (*FnPA)(void *, void *, u32);
typedef void (*FnRel)(void *, void *);

extern "C" s32 fn_1_144D74(void *self) {
    u8 *S = (u8 *)self;
    void *sub = *(void **)(S + 0x1C);
    s32 X = ((FnI)vfn(sub, 0x94))(sub, 1);
    s32 n = ((FnV)vfn(self, 0x54))(self);
    s32 total;
    if (S[0x18] != 0) {
        s32 acc = 0;
        for (s32 i = 0; i < n; i++) {
            acc += ((FnI)vfn(self, 0x58))(self, i);
            if (((FnI)vfn(self, 0x5C))(self, i) & 0xFF) {
                acc += 4;
            }
        }
        acc += 0x30 + (n - 1) * 0x28;
        s32 part = ((FnI)vfn(sub, 0x9C))(sub, acc);
        s32 tail = ((FnI)vfn(sub, 0x98))(sub, n);
        total = X + part + tail;
    } else {
        total = X;
        for (s32 i = 0; i < n; i++) {
            s32 len = ((FnI)vfn(self, 0x58))(self, i);
            if (((FnI)vfn(self, 0x5C))(self, i) & 0xFF) {
                len += 4;
            }
            total += ((FnI)vfn(sub, 0x9C))(sub, len);
        }
        total += ((FnI)vfn(sub, 0x98))(sub, n);
    }
    return total;
}

extern "C" s32 fn_1_144F24(void *self) {
    s32 v = ((FnV)vfn(self, 0x30))(self);
    void *sub = *(void **)((u8 *)self + 0x1C);
    return ((FnI)vfn(sub, 0xA0))(sub, v);
}

extern "C" s32 fn_1_144F78(void *self, void *a4) {
    u8 *S = (u8 *)self;
    void *obj = *(void **)(S + 0xC);
    if (obj == 0) {
        return 0;
    }
    s32 r31 = ((FnPA)vfn(obj, 0x10))(obj, a4, 0);
    if (*(void **)(S + 0x10) != 0) {
        ((FnRel)vfn(obj, 0xC))(obj, a4);
        *(void **)(S + 0xC) = *(void **)(S + 0x10);
        *(void **)(S + 0x10) = 0;
    }
    if (r31 != 0) {
        return r31;
    }
    obj = *(void **)(S + 0xC);
    ((FnRel)vfn(obj, 0xC))(obj, a4);
    *(void **)(S + 0xC) = 0;
    return 0;
}
