// REL unit .text 0x6D24..0x6DD8: per-frame update of the boot object at
// lbl_1_bss_E78 (fn_1_6D24, 0xB4 bytes). It drains the pending-event queue,
// releases one resource, lets the two subsystems run their update when they
// are enabled and not suspended, and posts a completion message.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_006944.s).
//
// Flags (cflags_rel, GC/2.7).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct BootObj {
    u8 _00[4];
    void* _04;        // resource released every update
    u8 _08[0x5DC8 - 8];
    u8 _5DC8;         // running
    u8 _5DC9[0x5DCC - 0x5DC9];
    void* _5DCC;      // subsystem handle
    u8 _5DD0;         // suspended
    u8 _5DD1[0x5DD8 - 0x5DD1];
    u8 _5DD8;         // pending events
};

extern "C" {
void fn_1_138D9C(u32 size);
void fn_1_13B468(void* resource);
u8 fn_1_138CE8(void* handle);
void fn_1_7164(BootObj* self);
void fn_1_7228(BootObj* self);
void fn_1_73CC(BootObj* self);
}

extern "C" void fn_1_6D24(BootObj* self) {
    if (self->_5DD8 != 0) {
        while (self->_5DD8 != 0)
            fn_1_138D9C(0x10);
    }
    fn_1_13B468(self->_04);
    if (fn_1_138CE8(self->_5DCC) != 0) {
        if (self->_5DD0 == 0)
            fn_1_7164(self);
    }
    if (self->_5DC8 != 0 && self->_5DD0 == 0) {
        fn_1_7228(self);
        fn_1_73CC(self);
    }
    if (self->_5DC8 != 0)
        fn_1_138D9C(0x10);
}
