// REL unit .text 0x5A978..0x5AA48 (hot census function, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): fn_1_5A978 tracks an id at
// +0xC98 of the scene object (from its child at +8, field +0x24); when the id
// changes it records the old one at +0xC94, fires one event through
// fn_1_1031B8, and publishes the new id to the object at +4 of
// fn_1_392DC(lbl_1_bss_B834). Offsets and branch structure from the retail
// disassembly.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define P(p, off) ((void*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))

extern "C" s32 lbl_1_bss_43CDC;
extern "C" void* lbl_1_bss_B834;
extern "C" u8 lbl_1_data_B960;
extern "C" float lbl_1_rodata_1468C;
extern "C" float lbl_1_rodata_14690;
extern "C" void fn_1_1031B8(s32 a, void* b, s32 c, s32 d, s32 e, float f1, float f2);
extern "C" void* fn_1_392DC(s32 a, s32 index);

extern "C" void fn_1_5A978(void* self) {
    void* child = *(void**)P(self, 8);
    u32 id = U32(child, 0x24);
    u32 cur = U32(self, 0xC98);
    if (cur == id) {
        U32(self, 0xC94) = 0;
        return;
    }
    if (cur != 6) {
        U32(self, 0xC94) = id;
        if (*(s32*)P(self, 0x8B0) != -1) {
            fn_1_1031B8(lbl_1_bss_43CDC, &lbl_1_data_B960, 0, 0, 0,
                        lbl_1_rodata_1468C, lbl_1_rodata_14690);
        }
    }
    U32(self, 0xC98) = U32(child, 0x24);
    if (*(s32*)P(self, 0x8B0) != -1) {
        void* q = fn_1_392DC((s32)lbl_1_bss_B834, *(s32*)P(self, 0x8B0));
        U32(q, 4) = U32(child, 0x24);
    }
}
