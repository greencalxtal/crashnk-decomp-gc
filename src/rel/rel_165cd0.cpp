// REL unit .text 0x165CD0..0x165FE8: memory-card object helpers over
// the virtual interface whose vtable pointer sits at self+4.
// fn_1_165CD0 retries slot 0x78 until it returns 0 (success: return 1)
// or -1 (return 0). fn_1_165D30 allocates 0x118 bytes through slot
// 0x1C of the holder at *arg0 (vt at +0), constructs the result with
// fn_1_167684 when allocation succeeds, caches it in
// lbl_1_bss_48EE0 and returns it. fn_1_165D8C calls slot 0xCC(self,-1)
// then frees self through slot 0x2C of the allocator at self+0 and
// clears the cache. fn_1_165DEC/FN_1_165EA4 are the guarded open/close
// paths (slots 0xB4/0xB8/0x78/0xD0, CARDUnmount on close).
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern s32 lbl_1_bss_48EE0;
extern s32 CARDUnmount(s32 channel);
extern void* fn_1_167684(void* obj, void* holder);
}

struct Rel165CD0Obj {
    void* f0;        // 0x00 allocator holder
    void* vt;        // 0x04 vtable pointer
    u8 f8;           // 0x08
    u8 pad9[3];
    s32 fC;          // 0x0C
    s32 f10;         // 0x10
    u8 pad14[0x1C];
    s32 f30;         // 0x30
    s32 f34;         // 0x34
};

typedef s32 (*Rel165CD0Slot78)(void*);
typedef u8 (*Rel165CD0SlotB4)(void*);
typedef u8 (*Rel165CD0SlotB8)(void*);
typedef void (*Rel165CD0SlotD0)(void*, s32);
typedef void (*Rel165CD0SlotCC)(void*, s32);
typedef void (*Rel165CD0SlotD4)(void*);
typedef void* (*Rel165CD0Slot2C)(void*, void*);
typedef void* (*Rel165CD0Alloc1C)(void*, u32);

#define REL165CD0_VT(self) (*(void***)((char*)self + 4))

extern "C" s32 fn_1_165CD0(Rel165CD0Obj* self) {
    for (;;) {
        s32 r = ((Rel165CD0Slot78)REL165CD0_VT(self)[0x78 / 4])(self);
        if (r == 0) {
            return 1;
        }
        if (r == -1) {
            return 0;
        }
    }
}

extern "C" s32 fn_1_165D30(void* arg0) {
    void** vt = *(void***)arg0;
    void* r = ((Rel165CD0Alloc1C)vt[0x1C / 4])(arg0, 0x118);
    if (r != 0) {
        r = fn_1_167684(r, arg0);
    }
    lbl_1_bss_48EE0 = (s32)r;
    return (s32)r;
}

extern "C" void fn_1_165D8C(Rel165CD0Obj* self) {
    void** vt = *(void***)((char*)self + 4);
    ((Rel165CD0SlotCC)vt[0xCC / 4])(self, -1);
    void* alloc = self->f0;
    ((Rel165CD0Slot2C)(*(void***)alloc)[0x2C / 4])(alloc, self);
    lbl_1_bss_48EE0 = 0;
}

extern "C" s32 fn_1_165DEC(Rel165CD0Obj* self, s32 arg1, s32 arg2) {
    if (((Rel165CD0SlotB4)REL165CD0_VT(self)[0xB4 / 4])(self) != 0) {
        ((Rel165CD0Slot78)REL165CD0_VT(self)[0x78 / 4])(self);
        ((Rel165CD0SlotD0)REL165CD0_VT(self)[0xD0 / 4])(self, 3);
        return 0;
    }
    self->f30 = 2;
    self->f34 = 0;
    self->fC = arg1;
    self->f10 = arg2;
    if (self->f8 != 0) {
        return 1;
    }
    return fn_1_165CD0(self);
}

extern "C" s32 fn_1_165EA4(Rel165CD0Obj* self) {
    s32 r;
    if (((Rel165CD0SlotB4)REL165CD0_VT(self)[0xB4 / 4])(self) == 0) {
        ((Rel165CD0Slot78)REL165CD0_VT(self)[0x78 / 4])(self);
        ((Rel165CD0SlotD0)REL165CD0_VT(self)[0xD0 / 4])(self, 4);
        return 0;
    }
    if (((Rel165CD0SlotB8)REL165CD0_VT(self)[0xB8 / 4])(self) != 0) {
        ((Rel165CD0Slot78)REL165CD0_VT(self)[0x78 / 4])(self);
        ((Rel165CD0SlotD0)REL165CD0_VT(self)[0xD0 / 4])(self, 0x10);
        return 0;
    }
    if (((Rel165CD0Slot78)REL165CD0_VT(self)[0x78 / 4])(self) != 0) {
        ((Rel165CD0SlotD0)REL165CD0_VT(self)[0xD0 / 4])(self, 1);
        return 0;
    }
    r = CARDUnmount(self->fC);
    self->f30 = 0;
    self->fC = -1;
    self->f10 = -1;
    if (r == 0) {
        return 1;
    }
    ((Rel165CD0SlotD4)REL165CD0_VT(self)[0xD4 / 4])(self);
    return 0;
}
