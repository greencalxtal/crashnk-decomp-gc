// REL unit .text 0x22E904..0x22E964 (fn_1_22E904, 96 B): calls the virtual at
// vtbl +0x2AC of arg, reads the pixel metrics with GXReadPixMetric and stores
// the second value at self +0xC. fn_1_22E964 is in rel/rel_22e964.cpp.
// Flags: cflags_rel (GC/2.7), see configure.py.

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct Ref {
    u8 _00[4];
    s32 rc;
};

extern "C" {
void GXReadPixMetric(u32* top_pixels_in, u32* top_pixels_out, u32* bot_pixels_in, u32* bot_pixels_out,
                     u32* clr_pixels_in, u32* copy_clks);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_1_22F150(void* self, void* arg);
void fn_800590E4(void* obj);
extern void* lbl_80239490;         // class meta (pointer)
}

static void addref(void* p) {
    ((Ref*)p)->rc += 1;
}

static void release(void* p) {
    Ref* r = (Ref*)p;
    r->rc -= 1;
    if (((u32)r->rc & 0x007FFFFFu) == 0) {
        fn_800590E4(p);
    }
}

/* Virtual slot 0x2AC of the vtable at object +0: 169 dummies (0x08..0x2A8), then get(). */
#define D(n) virtual void d##n();
struct V {
    IG_MWCC_VT_HEADER();
    D(00) D(01) D(02) D(03) D(04) D(05) D(06) D(07) D(08) D(09)
    D(10) D(11) D(12) D(13) D(14) D(15) D(16) D(17) D(18) D(19)
    D(20) D(21) D(22) D(23) D(24) D(25) D(26) D(27) D(28) D(29)
    D(30) D(31) D(32) D(33) D(34) D(35) D(36) D(37) D(38) D(39)
    D(40) D(41) D(42) D(43) D(44) D(45) D(46) D(47) D(48) D(49)
    D(50) D(51) D(52) D(53) D(54) D(55) D(56) D(57) D(58) D(59)
    D(60) D(61) D(62) D(63) D(64) D(65) D(66) D(67) D(68) D(69)
    D(70) D(71) D(72) D(73) D(74) D(75) D(76) D(77) D(78) D(79)
    D(80) D(81) D(82) D(83) D(84) D(85) D(86) D(87) D(88) D(89)
    D(90) D(91) D(92) D(93) D(94) D(95) D(96) D(97) D(98) D(99)
    D(100) D(101) D(102) D(103) D(104) D(105) D(106) D(107) D(108) D(109)
    D(110) D(111) D(112) D(113) D(114) D(115) D(116) D(117) D(118) D(119)
    D(120) D(121) D(122) D(123) D(124) D(125) D(126) D(127) D(128) D(129)
    D(130) D(131) D(132) D(133) D(134) D(135) D(136) D(137) D(138) D(139)
    D(140) D(141) D(142) D(143) D(144) D(145) D(146) D(147) D(148) D(149)
    D(150) D(151) D(152) D(153) D(154) D(155) D(156) D(157) D(158) D(159)
    D(160) D(161) D(162) D(163) D(164) D(165) D(166) D(167) D(168)
    virtual void get();
};
#undef D

extern "C" void fn_1_22E904(void* self, void* arg) {
    ((V*)arg)->get();

    u32 a, b, c, d, e, f;
    GXReadPixMetric(&a, &b, &c, &d, &e, &f);
    *(u32*)((u8*)self + 0xC) = b;
}

extern "C" void fn_1_22E964(void* self, void* arg);
