// REL unit .text 0x144B98..0x144C74: reset without the disk check, and the
// path-name helper fn_1_144BDC.
// Equivalent. fn_1_144BDC's self has its vtable pointer at +0x0 (unlike the
// +0x4 layout of the other classes in this file).

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern "C" {
void GXAbortFrame(void);
void VISetBlack(int black);
void VIFlush(void);
void VIWaitForRetrace(void);
void OSResetSystem(int reset, int mask, int force);
s32 fn_8003D81C(const char *a, const char *b);
s32 fn_1_14CF3C(void *ptr, void *self);
extern u8 lbl_1_data_1C828[];
extern u8 lbl_1_data_1C82C[];
}

extern "C" int fn_1_144B98(void) {
    GXAbortFrame();
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    OSResetSystem(1, 1, 1);
    return 1;
}

extern "C" s32 fn_1_144BDC(void *self, const char *name) {
    if (fn_8003D81C(name, (const char *)lbl_1_data_1C828) == 0) {
        // self->vt[0x1C](self, 0x140): allocate a 0x140-byte node
        typedef void *(*AllocFn)(void *, u32);
        void *vt = *(void **)self;
        AllocFn alloc = (AllocFn)(*(void **)((u8 *)vt + 0x1C));
        void *p = alloc(self, 0x140);
        if (p == 0) {
            return 0;
        }
        return fn_1_14CF3C(p, self);
    }
    fn_8003D81C(name, (const char *)lbl_1_data_1C82C);  // result unused
    return 0;
}
