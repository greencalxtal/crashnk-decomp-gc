// REL unit .text 0x1EC3E4..0x1ECB94: meta field registration of
// vvRemovableInfo, the create-read-delete of its 0x238-byte class and the
// deleting destructor chain of that class (flag > 0 frees the object).
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58F4C;
extern char lbl_1_data_2B4A8[];
extern char lbl_80218264[];
extern char lbl_80216578[];
extern char lbl_8021DCA8[];
void* fn_1_1ECB94(void* self);
void* fn_1_1EC4C0(u8* self, short flag);
void* fn_1_1EC584(u8* self, short flag);
void* fn_1_1EC648(u8* self, short flag);
}

// Release the counted handle member at self + off.
#define drop(self, off)                                  \
    if ((self) + (off) != 0) {                           \
        Rt* o = *(Rt**)((self) + (off));                 \
        if (o) {                                         \
            o->rc = o->rc - 1;                           \
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o); \
        }                                                \
    }

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1EC3E4() {
    void* m = loadSlot(&lbl_1_bss_58F4C);
    char* str = lbl_1_data_2A5F0;
    s32 idx = ((s32 (*)(void*))fn_80056B18)(m);
    fn_800566BC(m, str + 0x648, 1);
    fn_80056738(m, str + 0x658, str + 0x65C, str + 0x660, idx);
}
#pragma opt_propagation reset

extern "C" u32 fn_1_1EC45C() {
    u8* obj = (u8*)__nw__8igObjectFUlP12igMemoryPool(0x238, 0);
    if (obj != 0) obj = (u8*)fn_1_1ECB94(obj);
    u32 value = *(u32*)(obj + lbl_802329D0->off);
    fn_1_1EC4C0(obj, 1);
    return value;
}

extern "C" void* fn_1_1EC4C0(u8* self, short flag) {
    if (self != 0) {
        *(char**)self = lbl_1_data_2B4A8;
        drop(self, 0x234);
        drop(self, 0x230);
        fn_1_1EC584(self, 0);
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}

extern "C" void* fn_1_1EC584(u8* self, short flag) {
    if (self != 0) {
        *(char**)self = lbl_80218264;
        drop(self, 0x224);
        drop(self, 0x1D8);
        fn_1_1EC648(self, 0);
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}

extern "C" void* fn_1_1EC648(u8* self, short flag) {
    if (self != 0) {
        *(char**)self = lbl_80216578;
        drop(self, 0x150);
        drop(self, 0x10C);
        drop(self, 0x108);
        drop(self, 0x104);
        drop(self, 0x100);
        drop(self, 0xFC);
        drop(self, 0xF8);
        drop(self, 0xF4);
        drop(self, 0xF0);
        drop(self, 0xEC);
        drop(self, 0xE8);
        drop(self, 0x60);
        drop(self, 0x5C);
        drop(self, 0x58);
        drop(self, 0x54);
        drop(self, 0x50);
        drop(self, 0x4C);
        drop(self, 0x48);
        drop(self, 0x44);
        drop(self, 0x40);
        drop(self, 0x3C);
        drop(self, 0x38);
        drop(self, 0x34);
        drop(self, 0x24);
        drop(self, 0x20);
        if (self != 0) {
            *(char**)self = lbl_8021DCA8;
            drop(self, 0x1C);
        }
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
