// REL unit .text 0x165A98..0x165BB8: gatekeeper over the virtual
// interface whose vtable pointer sits at self+4. Slot 0xB4 (a byte
// result) zero -> slot 0xD0(self, 4) and return 0. Slot 0xB8 nonzero
// -> slot 0xD0(self, 0x10) and return 0. Slot 0x88 below the limit
// argument and slot 0x8C at least 1 -> slot 0xD0(self, 0xB) and
// return 0. Otherwise slot 0x34(self, arg1, 6) is returned.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

typedef u8 (*Rel165A98SlotB4)(void*);
typedef u8 (*Rel165A98SlotB8)(void*);
typedef u32 (*Rel165A98Slot88)(void*);
typedef u32 (*Rel165A98Slot8C)(void*);
typedef void (*Rel165A98SlotD0)(void*, s32);
typedef s32 (*Rel165A98Slot34)(void*, s32, s32);

#define REL165A98_VT(self) (*(void***)((char*)self + 4))

extern "C" s32 fn_1_165A98(void* self, s32 arg1, u32 arg2) {
    if (((Rel165A98SlotB4)REL165A98_VT(self)[0xB4 / 4])(self) == 0) {
        ((Rel165A98SlotD0)REL165A98_VT(self)[0xD0 / 4])(self, 4);
        return 0;
    }
    if (((Rel165A98SlotB8)REL165A98_VT(self)[0xB8 / 4])(self) != 0) {
        ((Rel165A98SlotD0)REL165A98_VT(self)[0xD0 / 4])(self, 0x10);
        return 0;
    }
    if (((Rel165A98Slot88)REL165A98_VT(self)[0x88 / 4])(self) < arg2
        && ((Rel165A98Slot8C)REL165A98_VT(self)[0x8C / 4])(self) >= 1) {
        ((Rel165A98SlotD0)REL165A98_VT(self)[0xD0 / 4])(self, 0xB);
        return 0;
    }
    return ((Rel165A98Slot34)REL165A98_VT(self)[0x34 / 4])(self, arg1, 6);
}
