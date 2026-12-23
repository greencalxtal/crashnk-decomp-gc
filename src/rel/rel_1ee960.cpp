// REL unit .text 0x1EE960-0x1EEAB0: fn_1_1EE960 (appends an arg object into the slot
// array at self+0x14 through its vtable slot 0x74) and fn_1_1EEA90 / fn_1_1EEAA0
// (identical: reset the counter at +0x10 and the flag at +0x244).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define FLD(p, off) (*(void**)((u8*)(p) + (off)))
#define FLDU(p, off) (*(u32*)((u8*)(p) + (off)))
#define VFN(o, off) (((void**)(*(void**)(o)))[(off) / 4])

typedef void (*VFn7)(void*, void*, void*, void*, void*, f32, f32);

extern "C" {
extern void* lbl_1_bss_58EC8;
extern const f32 lbl_1_rodata_173F0;
extern const f32 lbl_1_rodata_173F4;
u8 fn_8005A5AC(void* obj, void* meta);
void fn_800590E4(void* p);
}

static void addRef(void* p) {
    if (p) FLDU(p, 4) += 1;
}

static void release(void* p) {
    if (p && ((FLDU(p, 4) -= 1) & 0x7FFFFF) == 0) fn_800590E4(p);
}

extern "C" s32 fn_1_1EE960(void* self, void* arg) {
    void* obj = (arg && fn_8005A5AC(arg, lbl_1_bss_58EC8)) ? arg : 0;
    addRef(obj);
    if (!obj) return 0;
    u32 idx = FLDU(self, 0x10);
    void* el = FLD(self, 0x14 + idx * 4);
    ((VFn7)VFN(el, 0x74))(el, FLD(obj, 0x1c), FLD(obj, 0x20), FLD(obj, 0x14), FLD(obj, 0x18),
                          lbl_1_rodata_173F0, lbl_1_rodata_173F4);
    FLDU(self, 0x10) = FLDU(self, 0x10) + 1;
    release(obj);
    return 1;
}

extern "C" void fn_1_1EEA90(void* self) {
    FLDU(self, 0x10) = 0;
    FLDU(self, 0x244) = 0;
}

extern "C" void fn_1_1EEAA0(void* self) {
    FLDU(self, 0x10) = 0;
    FLDU(self, 0x244) = 0;
}
