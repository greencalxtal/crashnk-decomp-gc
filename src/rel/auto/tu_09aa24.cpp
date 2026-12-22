// REL unit .text 0x9AA24..0x9AC88 (Kart physics): a constructor of a kart
// sub-object (vtable lbl_1_data_FCD0). It runs the base constructors, then
// removes the owner's kart-state entries from the manager's pointer list and
// resets two float fields. Offsets and call targets read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_09aa24.s). Param r4 is unused.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" {
extern u8 lbl_1_data_FCD0[];
extern f32 lbl_1_rodata_14BB8;
extern void* lbl_1_bss_60E68;
extern f32 lbl_1_bss_68C50[4];
extern u8 lbl_1_bss_68B90[];

void fn_1_2350BC(void*, s32);
void fn_1_235274(void*, void*, s32);
void fn_1_2921D8(void*, s32);
void fn_1_234B0C(void*);
void* fn_1_97CE0(void*, void*);
void fn_1_37C78(void*, f32*);
void fn_1_8B78C(void*, f32*);
void fn_1_2396A0(void*, void*, s32);
void fn_1_28FF3C(void*, void*);

#pragma opt_loop_invariants off
void fn_1_9AA24(void* self, void* unused, void* a2, void* a3) {
    fn_1_2350BC(self, 0xE);
    PTR(self, 0x00) = lbl_1_data_FCD0;
    PTR(self, 0x38) = a3;
    fn_1_235274(self, a2, 0);
    fn_1_2921D8(PTR(((void**)PTR(self, 0x2C))[S32(self, 0x30) - 1], 0x94), 0x8000);
    fn_1_234B0C(self);

    void* mgr = PTR(lbl_1_bss_60E68, 0x74);
    void* kart = PTR(*(void**)PTR(self, 0x2C), 0x94);
    for (s32 i = 0; i < S32(kart, 0x28C); i++) {
        void* item = ((void**)PTR(kart, 0x290))[i];
        s32 n = S32(mgr, 0x20);
        s32 idx = 0;
        for (;; idx++) {
            if (idx >= n) {
                idx = -1;
                break;
            }
            if (((void**)PTR(mgr, 0x1C))[idx] == item) break;
        }
        if (idx >= 0 && idx < n) {
            u32 key = mgr ? (u32)mgr + 8 : 0;
            u32* p = (u32*)PTR(item, 0x10);
            while (p < (u32*)((u8*)PTR(item, 0x10) + S32(item, 0x0C) * 8)) {
                if (*p == key) {
                    p = (u32*)fn_1_97CE0((u8*)item + 8, p);
                } else {
                    p += 2;
                }
            }
            S32(mgr, 0x20) = S32(mgr, 0x20) - 1;
            ((void**)PTR(mgr, 0x1C))[idx] = ((void**)PTR(mgr, 0x1C))[S32(mgr, 0x20)];
        }
    }

    f32 a[4] __attribute__((aligned(16)));
    a[0] = lbl_1_bss_68C50[0];
    a[1] = lbl_1_bss_68C50[1];
    a[2] = lbl_1_bss_68C50[2];
    a[3] = lbl_1_bss_68C50[3];
    fn_1_37C78(*(void**)PTR(self, 0x2C), a);
    f32 b[4] __attribute__((aligned(16)));
    b[0] = lbl_1_bss_68C50[0];
    b[1] = lbl_1_bss_68C50[1];
    b[2] = lbl_1_bss_68C50[2];
    b[3] = lbl_1_bss_68C50[3];
    fn_1_8B78C(*(void**)PTR(self, 0x2C), b);
    F32(PTR(*(void**)PTR(self, 0x2C), 0x94), 0x1B8) = lbl_1_rodata_14BB8;
    F32(PTR(*(void**)PTR(self, 0x2C), 0x94), 0x1B4) = lbl_1_rodata_14BB8;
    u8 buf[0x30] __attribute__((aligned(16)));
    fn_1_2396A0(buf, lbl_1_bss_68B90, 0x30);
    fn_1_28FF3C(PTR(*(void**)PTR(self, 0x2C), 0x94), buf);
}
}
