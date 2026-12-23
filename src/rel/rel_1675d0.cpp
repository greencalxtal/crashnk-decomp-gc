// REL unit .text 0x1675D0..0x167664: round arg1 up to a multiple of
// the block size from slot 0xA4 (fn_1_1675D0) and the block count
// itself (fn_1_16761C), both unsigned divisions.
// Names are placeholders: only offsets and callees are verified from
// the retail code.
typedef unsigned long u32;
typedef signed long s32;

typedef u32 (*Rel1675D0SlotA4)(void*);

extern "C" s32 fn_1_1675D0(void* self, s32 arg1) {
    void** vt = *(void***)((char*)self + 4);
    u32 block = ((Rel1675D0SlotA4)vt[0xA4 / 4])(self);
    return (s32)((((block - 1) + (u32)arg1) / block) * block);
}

extern "C" u32 fn_1_16761C(void* self, s32 arg1) {
    void** vt = *(void***)((char*)self + 4);
    u32 block = ((Rel1675D0SlotA4)vt[0xA4 / 4])(self);
    return ((block - 1) + (u32)arg1) / block;
}
