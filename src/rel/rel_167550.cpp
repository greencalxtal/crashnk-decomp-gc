// REL unit .text 0x167550..0x1675C0: when slot 0xB4 of the interface
// at self+4 returns nonzero and CARDGetMemSize succeeds, returns the
// card size in bytes as (memsize & 0xFFF) << 17 truncated to u16;
// zero on either failure.
// Names are placeholders: only offsets and callees are verified from
// the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

extern "C" s32 CARDGetMemSize(s32 channel, u16* size);

typedef u8 (*Rel167550SlotB4)(void*);

extern "C" u16 fn_1_167550(void* self) {
    u16 size;
    if (((Rel167550SlotB4)(*(void***)((char*)self + 4))[0xB4 / 4])(self) == 0) {
        return 0;
    }
    if (CARDGetMemSize(*(s32*)((char*)self + 0xC), &size) != 0) {
        return 0;
    }
    return (u16)((size << 0x11) & 0xFFF00000);
}
