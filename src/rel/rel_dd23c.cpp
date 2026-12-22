// REL unit .text 0xDD23C..0xDD348 (weapons: item/effect destructor, whole auto
// unit tu_0dd23c).
//
// fn_1_DD23C: null guard, +0x4 vtable lbl_1_data_123C0, then
//   - if +0x24 != -1 and the object at lbl_1_bss_43CDC->0x294 has bit 1 of +0x8
//     set: fn_1_103308() and +0x24 = -1;
//   - if +0x18: release it through fn_1_61130 or fn_1_611CC (selected by the
//     +0x8 object's +0xA1 byte) with +0x14 and 0, then if fn_1_6BF4C(+0x14, 1)
//     is false set the +0x60 byte of *(+0x14); +0x18 = 0;
//   - fn_1_CF9D4(self, 0);
//   - virtual call slot 0x2C on self.
//
// Names are retail symbols; only offsets and call targets are read from
// build/GCNE7D/main_rel/asm/auto/tu_0dd23c.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;

struct VtblDD {
    u8 pad0[0x2C];
    void (*fn2C)(void* self, void* obj);  // 0x2C
};

struct ObjDD {
    void* f0;       // 0x00
    void* f4;       // 0x04
    void* f8;       // 0x08
    u8 padC[0x8];   // 0x0C
    void* f14;      // 0x14
    void* f18;      // 0x18
    u8 pad1C[0x8];  // 0x1C
    s32 f24;        // 0x24
};

struct WorldDD {
    u8 pad0[0x294];
    void* f294;  // 0x294
};

extern "C" {

extern char lbl_1_data_123C0[];
extern WorldDD* lbl_1_bss_43CDC;

void fn_1_103308(WorldDD* mgr, s32 id);
void fn_1_61130(void* a, void* b, u32 c);
void fn_1_611CC(void* a, void* b, u32 c);
u8 fn_1_6BF4C(void* a, u32 b);
void fn_1_CF9D4(void* self, u32 a);

void fn_1_DD23C(ObjDD* self) {
    if (self != 0) {
        self->f4 = lbl_1_data_123C0;
        s32 id = self->f24;
        if (id != -1) {
            void* obj = lbl_1_bss_43CDC->f294;
            u32 flag = 0;
            if (obj != 0 && (*(u32*)((u8*)obj + 8) & 2) != 0) {
                flag = 1;
            }
            if ((u8)flag != 0) {
                fn_1_103308(lbl_1_bss_43CDC, self->f24);
                self->f24 = -1;
            }
        }
        if (self->f18 != 0) {
            if (*(u8*)((u8*)self->f8 + 0xA1) != 0) {
                fn_1_61130(self->f18, self->f14, 0);
            } else {
                fn_1_611CC(self->f18, self->f14, 0);
            }
            if (fn_1_6BF4C(self->f14, 1) == 0) {
                void* obj = *(void**)self->f14;
                *(u8*)((u8*)obj + 0x60) = 1;
            }
            self->f18 = 0;
        }
        fn_1_CF9D4(self, 0);
    }
    (*(VtblDD**)self->f0)->fn2C(self->f0, self);
}

}  // extern "C"
