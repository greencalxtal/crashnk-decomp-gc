// REL unit .text 0x1ECB94..0x1ECCF0: constructors of the 0x238-byte class
// (see rel_1ec3e4.cpp for its destructor chain).
#include "rel/vv_scene.h"

extern "C" {
extern char lbl_1_data_2B4A8[];
extern char lbl_80218264[];
extern char lbl_80216578[];
extern char lbl_8021DCA8[];
void fn_800A66FC(void* p);
u8* fn_1_1ECBDC(u8* self);
}

#define word(off) (*(u32*)(self + (off)))
#define vtab(t) (*(char**)self = (t))

static inline void initBase(u8* self) {
    __ct__8igObjectFv(self);
    vtab(lbl_8021DCA8);
    word(0x1C) = 0;
    vtab(lbl_80216578);
    word(0x20) = 0;
    word(0x24) = 0;
    word(0x34) = 0;
    word(0x38) = 0;
    word(0x3C) = 0;
    word(0x40) = 0;
    word(0x44) = 0;
    word(0x48) = 0;
    word(0x4C) = 0;
    word(0x50) = 0;
    word(0x54) = 0;
    word(0x58) = 0;
    word(0x5C) = 0;
    word(0x60) = 0;
    fn_800A66FC(self + 0x64);
    fn_800A66FC(self + 0xA4);
    word(0xE8) = 0;
    word(0xEC) = 0;
    word(0xF0) = 0;
    word(0xF4) = 0;
    word(0xF8) = 0;
    word(0xFC) = 0;
    word(0x100) = 0;
    word(0x104) = 0;
    word(0x108) = 0;
    word(0x10C) = 0;
    fn_800A66FC(self + 0x110);
    word(0x150) = 0;
    fn_800A66FC(self + 0x158);
    fn_800A66FC(self + 0x198);
}

extern "C" u8* fn_1_1ECB94(u8* self) {
    fn_1_1ECBDC(self);
    vtab(lbl_1_data_2B4A8);
    word(0x230) = 0;
    word(0x234) = 0;
    return self;
}

extern "C" u8* fn_1_1ECBDC(u8* self) {
    initBase(self);
    vtab(lbl_80218264);
    word(0x1D8) = 0;
    fn_800A66FC(self + 0x1DC);
    word(0x224) = 0;
    return self;
}
