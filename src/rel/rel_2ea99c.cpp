// REL unit .text 0x2EA99C..0x2ED2C4 (tu_2ea99c).
//
// qhull bookkeeping: statistics registration and clearing, set/memory helpers
// and the qh_* drivers that walk facets and vertices. The global state lives
// in lbl_1_bss_673E0 (qhT) and lbl_1_bss_67F78 (qhstat).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern char lbl_1_bss_673E0[];
extern char lbl_1_bss_67F78[];
extern f32 lbl_1_bss_68AFC;
extern f32 __float_max;

// qhT at lbl_1_bss_673E0.
#define H_S32(o) (*(s32*)(lbl_1_bss_673E0 + (o)))
#define H_U32(o) (*(u32*)(lbl_1_bss_673E0 + (o)))
#define H_F32(o) (*(f32*)(lbl_1_bss_673E0 + (o)))
#define H_PTR(o) (*(void**)(lbl_1_bss_673E0 + (o)))
#define H_U8(o) (*(u8*)(lbl_1_bss_673E0 + (o)))
#define H_U16(o) (*(u16*)(lbl_1_bss_673E0 + (o)))

// qhstat at lbl_1_bss_67F78.
#define S_S32(o) (*(s32*)(lbl_1_bss_67F78 + (o)))
#define S_U32(o) (*(u32*)(lbl_1_bss_67F78 + (o)))
#define S_F32(o) (*(f32*)(lbl_1_bss_67F78 + (o)))
#define S_PTR(o) (*(void**)(lbl_1_bss_67F78 + (o)))
#define S_U8(o) (*(u8*)(lbl_1_bss_67F78 + (o)))
#define S_S16(o) (*(s16*)(lbl_1_bss_67F78 + (o)))

extern char lbl_1_rodata_25898[];
extern char lbl_1_rodata_258C0[];
extern char lbl_1_rodata_258D8[];
extern char lbl_1_rodata_258F8[];
extern char lbl_1_rodata_25924[];
extern char lbl_1_rodata_2594C[];
extern char lbl_1_rodata_25974[];
extern char lbl_1_rodata_25990[];
extern char lbl_1_rodata_259B0[];
extern char lbl_1_rodata_259D0[];
extern char lbl_1_rodata_25A04[];
extern char lbl_1_rodata_25A2C[];
extern char lbl_1_rodata_24AB8[];
extern char lbl_1_rodata_24AD4[];
extern char lbl_1_rodata_24B04[];
extern char lbl_1_rodata_24B20[];
extern char lbl_1_rodata_24B3C[];
extern char lbl_1_rodata_24B4C[];
extern char lbl_1_rodata_24B74[];
extern char lbl_1_rodata_24B9C[];
extern char lbl_1_rodata_24BBC[];
extern char lbl_1_rodata_24BD4[];
extern char lbl_1_rodata_24BEC[];
extern char lbl_1_rodata_24C14[];
extern char lbl_1_rodata_24C34[];
extern char lbl_1_rodata_24C58[];
extern char lbl_1_rodata_24C84[];
extern char lbl_1_rodata_24CA0[];
extern char lbl_1_rodata_24CD0[];
extern char lbl_1_rodata_24D08[];
extern char lbl_1_rodata_24D38[];
extern char lbl_1_rodata_24D54[];
extern char lbl_1_rodata_24D7C[];
extern char lbl_1_rodata_24DA0[];
extern char lbl_1_rodata_24DCC[];
extern char lbl_1_rodata_24DF8[];
extern char lbl_1_rodata_24E14[];
extern char lbl_1_rodata_24E3C[];
extern char lbl_1_rodata_24E68[];
extern char lbl_1_rodata_24E94[];
extern char lbl_1_rodata_24EC0[];
extern char lbl_1_rodata_24EF0[];
extern char lbl_1_rodata_24EFC[];
extern char lbl_1_rodata_24F34[];
extern char lbl_1_rodata_24F64[];
extern char lbl_1_rodata_24F8C[];
extern char lbl_1_rodata_24FAC[];
extern char lbl_1_rodata_24FC8[];
extern char lbl_1_rodata_24FF4[];
extern char lbl_1_rodata_25020[];
extern char lbl_1_rodata_25044[];
extern char lbl_1_rodata_2507C[];
extern char lbl_1_rodata_250A4[];
extern char lbl_1_rodata_250D4[];
extern char lbl_1_rodata_250F8[];
extern char lbl_1_rodata_2511C[];
extern char lbl_1_rodata_25138[];
extern char lbl_1_rodata_25154[];
extern char lbl_1_rodata_25174[];
extern char lbl_1_rodata_25194[];
extern char lbl_1_rodata_251C8[];
extern char lbl_1_rodata_251E8[];
extern char lbl_1_rodata_25210[];
extern char lbl_1_rodata_25230[];
extern char lbl_1_rodata_25248[];
extern char lbl_1_rodata_2525C[];
extern char lbl_1_rodata_2528C[];
extern char lbl_1_rodata_25298[];
extern char lbl_1_rodata_252CC[];
extern char lbl_1_rodata_252F0[];
extern char lbl_1_rodata_2531C[];
extern char lbl_1_rodata_2533C[];
extern char lbl_1_rodata_25380[];
extern char lbl_1_rodata_253B8[];
extern char lbl_1_rodata_253DC[];
extern char lbl_1_rodata_25404[];
extern char lbl_1_rodata_25438[];
extern char lbl_1_rodata_2544C[];
extern char lbl_1_rodata_25474[];
extern char lbl_1_rodata_254A4[];
extern char lbl_1_rodata_254BC[];
extern char lbl_1_rodata_254CC[];
extern char lbl_1_rodata_254EC[];
extern char lbl_1_rodata_25500[];
extern char lbl_1_rodata_25528[];
extern char lbl_1_rodata_25544[];
extern char lbl_1_rodata_25578[];
extern char lbl_1_rodata_255A0[];
extern char lbl_1_rodata_255D4[];
extern char lbl_1_rodata_255F8[];
extern char lbl_1_rodata_25614[];
extern char lbl_1_rodata_25634[];
extern char lbl_1_rodata_25664[];
extern char lbl_1_rodata_25690[];
extern char lbl_1_rodata_256C8[];
extern char lbl_1_rodata_256F0[];
extern char lbl_1_rodata_25718[];
extern char lbl_1_rodata_25740[];
extern char lbl_1_rodata_25764[];
extern char lbl_1_rodata_25788[];
extern char lbl_1_rodata_257B8[];
extern char lbl_1_rodata_257D8[];
extern char lbl_1_rodata_25800[];
extern char lbl_1_rodata_25834[];
extern char lbl_1_rodata_25854[];
extern char lbl_1_rodata_25878[];
extern char lbl_1_rodata_25A54[];
extern char lbl_1_rodata_25A8C[];
extern char lbl_1_rodata_25AA4[];
extern char lbl_1_rodata_25AD0[];
extern char lbl_1_rodata_25AE4[];
extern char lbl_1_rodata_25AF8[];
extern char lbl_1_rodata_25B0C[];
extern char lbl_1_rodata_25B24[];
extern char lbl_1_rodata_25B3C[];
extern char lbl_1_rodata_25B54[];
extern char lbl_1_rodata_25B74[];
extern char lbl_1_rodata_25B8C[];
extern char lbl_1_rodata_25BB4[];
extern char lbl_1_rodata_25BE4[];
extern char lbl_1_rodata_25C1C[];
extern char lbl_1_rodata_25C2C[];
extern char lbl_1_rodata_25C50[];
extern char lbl_1_rodata_25C80[];
extern char lbl_1_rodata_25CAC[];
extern char lbl_1_rodata_25CC4[];
extern char lbl_1_rodata_25CD8[];
extern char lbl_1_rodata_25CFC[];
extern char lbl_1_rodata_25D14[];
extern char lbl_1_rodata_25D34[];
extern char lbl_1_rodata_25D58[];
extern char lbl_1_rodata_25D8C[];
extern char lbl_1_rodata_25DB0[];
extern char lbl_1_rodata_25DBC[];
extern char lbl_1_rodata_25DE0[];
extern char lbl_1_rodata_25E04[];
extern char lbl_1_rodata_25E2C[];
extern char lbl_1_rodata_25E54[];
extern char lbl_1_rodata_25E70[];
extern char lbl_1_rodata_25E88[];
extern char lbl_1_rodata_25EA4[];
extern char lbl_1_rodata_25EB8[];
extern char lbl_1_rodata_25EE4[];
extern char lbl_1_rodata_25F10[];
extern char lbl_1_rodata_25F44[];
extern char lbl_1_rodata_25F6C[];
extern char lbl_1_rodata_25F94[];
extern char lbl_1_rodata_25FC4[];
extern char lbl_1_rodata_25FD8[];
extern char lbl_1_rodata_25FFC[];
extern char lbl_1_rodata_26024[];
extern char lbl_1_rodata_2604C[];
extern char lbl_1_rodata_2606C[];
extern char lbl_1_rodata_26080[];
extern char lbl_1_rodata_260A0[];
extern char lbl_1_rodata_260BC[];
extern char lbl_1_rodata_260E8[];
extern char lbl_1_rodata_26118[];
extern char lbl_1_rodata_26134[];
extern char lbl_1_rodata_26158[];
extern char lbl_1_rodata_26174[];
extern char lbl_1_rodata_2619C[];
extern char lbl_1_rodata_261B8[];
extern char lbl_1_rodata_261E0[];
extern char lbl_1_rodata_261FC[];
extern char lbl_1_rodata_26224[];
extern char lbl_1_rodata_26248[];
extern char lbl_1_rodata_26264[];
extern char lbl_1_rodata_26280[];
extern char lbl_1_rodata_2629C[];
extern char lbl_1_rodata_262B8[];
extern char lbl_1_rodata_262E0[];
extern char lbl_1_rodata_2630C[];
extern char lbl_1_rodata_26344[];
extern char lbl_1_rodata_26380[];
extern char lbl_1_rodata_263BC[];
extern char lbl_1_rodata_263D4[];
extern char lbl_1_rodata_263EC[];
extern char lbl_1_rodata_26404[];
extern char lbl_1_rodata_2641C[];
extern char lbl_1_rodata_26450[];
extern char lbl_1_rodata_2647C[];
extern char lbl_1_rodata_264AC[];
extern char lbl_1_rodata_264DC[];
extern char lbl_1_rodata_26508[];
extern char lbl_1_rodata_26540[];
extern char lbl_1_rodata_26560[];
extern char lbl_1_rodata_26580[];
extern char lbl_1_rodata_26590[];
extern char lbl_1_rodata_265BC[];
extern char lbl_1_rodata_265E0[];
extern char lbl_1_rodata_2661C[];
extern char lbl_1_rodata_2664C[];
extern char lbl_1_rodata_26674[];
extern char lbl_1_rodata_266A0[];

extern "C" {

void fn_1_2EAEEC(void);





void fn_1_2EC0B4(void);




}

// Clears z[1..0xDB] of the statistics arrays (index 0 is unused).
extern "C" void fn_1_2EAEEC(void) {
    s32 i = 0xDB;
    do {
        *(u8*)(lbl_1_bss_67F78 + 0xA51 + i) = 0;
        i--;
    } while (i != 0);
}

static inline void stat_add(u8 id) {
    s32 n = S_S32(0xB50);
    S_S32(0xB50) = n + 1;
    *(u8*)(lbl_1_bss_67F78 + 0x36C + n) = id;
}

// One statistic: name pointer, short and byte tables, then the print list.
// The tables are indexed by the statistic id (name base 0x454, short base
// 0x7C0, byte base 0x976).
static inline void stat_reg(s32 id, void* name, s16 sv, u8 bv) {
    S_PTR(0x454 + id * 4) = name;
    S_S16(0x7C0 + id * 2) = sv;
    S_U8(0x976 + id) = bv;
    stat_add((u8)id);
}

// Registers the twelve "distance test" statistics: name pointer, id -1 and
// the enabled byte, plus the id in the print list.
extern "C" void fn_1_2EC0B4(void) {
    stat_add(0xA3);
    S_PTR(0x6E0) = lbl_1_rodata_25898;
    S_S16(0x906) = -1;
    S_U8(0xA19) = 1;
    stat_add(0xC5);
    S_PTR(0x768) = lbl_1_rodata_258C0;
    S_S16(0x94A) = -1;
    S_U8(0xA3B) = 1;
    stat_add(0xA2);
    S_PTR(0x6DC) = lbl_1_rodata_258D8;
    S_S16(0x904) = -1;
    S_U8(0xA18) = 1;
    stat_add(0x30);
    S_PTR(0x514) = lbl_1_rodata_258F8;
    S_S16(0x820) = -1;
    S_U8(0x9A6) = 1;
    stat_add(0x31);
    S_PTR(0x518) = lbl_1_rodata_25924;
    S_S16(0x822) = -1;
    S_U8(0x9A7) = 1;
    stat_add(0x32);
    S_PTR(0x51C) = lbl_1_rodata_2594C;
    S_S16(0x824) = -1;
    S_U8(0x9A8) = 1;
    stat_add(0x33);
    S_PTR(0x520) = lbl_1_rodata_25974;
    S_S16(0x826) = -1;
    S_U8(0x9A9) = 1;
    stat_add(0x35);
    S_PTR(0x528) = lbl_1_rodata_25990;
    S_S16(0x82A) = -1;
    S_U8(0x9AB) = 1;
    stat_add(0x34);
    S_PTR(0x524) = lbl_1_rodata_259B0;
    S_S16(0x828) = -1;
    S_U8(0x9AA) = 1;
    stat_add(0xC4);
    S_PTR(0x764) = lbl_1_rodata_259D0;
    S_S16(0x948) = -1;
    S_U8(0xA3A) = 1;
    stat_add(0x9E);
    S_PTR(0x6CC) = lbl_1_rodata_25A04;
    S_S16(0x8FC) = -1;
    S_U8(0xA14) = 1;
    stat_add(0x13);
    S_PTR(0x4A0) = lbl_1_rodata_25A2C;
    S_S16(0x7E6) = -1;
    S_U8(0x989) = 1;
}

// Registers the second statistics group (memory, sets, merges, output). The
// first append records the group start index in +0xB58.
extern "C" void fn_1_2EAF1C(void) {
    S_S32(0xB58) = S_S32(0xB50);
    stat_add(0x42);
    S_PTR(0x55C) = lbl_1_rodata_24AB8;
    S_S16(0x844) = -1;
    S_U8(0x9B8) = 0;
    stat_add(0xB2);
    S_PTR(0x71C) = lbl_1_rodata_24AD4;
    S_S16(0x924) = -1;
    S_U8(0xA28) = 1;
    stat_add(0xB3);
    S_PTR(0x720) = lbl_1_rodata_24B04;
    S_S16(0x926) = 0xB2;
    S_U8(0xA29) = 6;
    stat_add(0xB4);
    S_PTR(0x724) = lbl_1_rodata_24B20;
    S_S16(0x928) = -1;
    S_U8(0xA2A) = 7;
    stat_add(0xB8);
    S_PTR(0x734) = lbl_1_rodata_24B3C;
    S_S16(0x930) = -1;
    S_U8(0xA2E) = 1;
    stat_add(0xB9);
    S_PTR(0x738) = lbl_1_rodata_24B4C;
    S_S16(0x932) = 0xB8;
    S_U8(0xA2F) = 6;
    stat_add(0xBA);
    S_PTR(0x73C) = lbl_1_rodata_24B74;
    S_S16(0x934) = -1;
    S_U8(0xA30) = 7;
    stat_add(0xBB);
    S_PTR(0x740) = lbl_1_rodata_24B9C;
    S_S16(0x936) = -1;
    S_U8(0xA31) = 1;
    stat_add(0xBC);
    S_PTR(0x744) = lbl_1_rodata_24BBC;
    S_S16(0x938) = 0xBB;
    S_U8(0xA32) = 6;
    stat_add(0xBD);
    S_PTR(0x748) = lbl_1_rodata_24BD4;
    S_S16(0x93A) = -1;
    S_U8(0xA33) = 7;
    stat_add(0xB5);
    S_PTR(0x728) = lbl_1_rodata_24BEC;
    S_S16(0x92A) = -1;
    S_U8(0xA2B) = 1;
    stat_add(0xB6);
    S_PTR(0x72C) = lbl_1_rodata_24BBC;
    S_S16(0x92C) = 0xB5;
    S_U8(0xA2C) = 6;
    stat_add(0xB7);
    S_PTR(0x730) = lbl_1_rodata_24BD4;
    S_S16(0x92E) = -1;
    S_U8(0xA2D) = 7;
    stat_add(0x43);
    S_PTR(0x560) = lbl_1_rodata_24C14;
    S_S16(0x846) = -1;
    S_U8(0x9B9) = 0;
    stat_add(0xC9);
    S_PTR(0x778) = lbl_1_rodata_24C34;
    S_S16(0x952) = -1;
    S_U8(0xA3F) = 1;
    stat_add(0xCB);
    S_PTR(0x780) = lbl_1_rodata_24C58;
    S_S16(0x956) = 0xC9;
    S_U8(0xA41) = 2;
    stat_add(0xCA);
    S_PTR(0x77C) = lbl_1_rodata_24C84;
    S_S16(0x954) = -1;
    S_U8(0xA40) = 3;
    stat_add(0xCE);
    S_PTR(0x78C) = lbl_1_rodata_24CA0;
    S_S16(0x95C) = -1;
    S_U8(0xA44) = 1;
    stat_add(0xCD);
    S_PTR(0x788) = lbl_1_rodata_24CD0;
    S_S16(0x95A) = -1;
    S_U8(0xA43) = 1;
    stat_add(0xCC);
    S_PTR(0x784) = lbl_1_rodata_24D08;
    S_S16(0x958) = -1;
    S_U8(0xA42) = 1;
}

// Registers the third statistics group (facets, vertices, sets).
extern "C" void fn_1_2EB26C(void) {
    stat_add(0x3F);
    S_PTR(0x550) = lbl_1_rodata_24D38;
    S_S16(0x83E) = -1;
    S_U8(0x9B5) = 0;
    stat_add(0xAF);
    S_PTR(0x710) = lbl_1_rodata_24D54;
    S_S16(0x91E) = -1;
    S_U8(0xA25) = 1;
    stat_add(0xAE);
    S_PTR(0x70C) = lbl_1_rodata_24D7C;
    S_S16(0x91C) = -1;
    S_U8(0xA24) = 1;
    stat_add(0xAD);
    S_PTR(0x708) = lbl_1_rodata_24DA0;
    S_S16(0x91A) = -1;
    S_U8(0xA23) = 1;
    stat_add(0x54);
    S_PTR(0x5A4) = lbl_1_rodata_24DCC;
    S_S16(0x868) = -1;
    S_U8(0x9CA) = 1;
    stat_add(0x4A);
    S_PTR(0x57C) = lbl_1_rodata_24DF8;
    S_S16(0x854) = -1;
    S_U8(0x9C0) = 1;
    stat_add(0x2C);
    S_PTR(0x504) = lbl_1_rodata_24E14;
    S_S16(0x818) = -1;
    S_U8(0x9A2) = 1;
    stat_add(0x45);
    S_PTR(0x568) = lbl_1_rodata_24E3C;
    S_S16(0x84A) = -1;
    S_U8(0x9BB) = 1;
    stat_add(0x44);
    S_PTR(0x564) = lbl_1_rodata_24E68;
    S_S16(0x848) = -1;
    S_U8(0x9BA) = 1;
    stat_add(0x2B);
    S_PTR(0x500) = lbl_1_rodata_24E94;
    S_S16(0x816) = -1;
    S_U8(0x9A1) = 1;
    stat_add(0xAB);
    S_PTR(0x700) = lbl_1_rodata_24EC0;
    S_S16(0x916) = -1;
    S_U8(0xA21) = 1;
    stat_add(0xAC);
    S_PTR(0x704) = lbl_1_rodata_24EF0;
    S_S16(0x918) = -1;
    S_U8(0xA22) = 1;
    stat_add(0x68);
    S_PTR(0x5F4) = lbl_1_rodata_24EFC;
    S_S16(0x890) = -1;
    S_U8(0x9DE) = 1;
    stat_add(0x66);
    S_PTR(0x5EC) = lbl_1_rodata_24F34;
    S_S16(0x88C) = -1;
    S_U8(0x9DC) = 1;
    stat_add(0x65);
    S_PTR(0x5E8) = lbl_1_rodata_24F64;
    S_S16(0x88A) = -1;
    S_U8(0x9DB) = 1;
    stat_add(0x69);
    S_PTR(0x5F8) = lbl_1_rodata_24F8C;
    S_S16(0x892) = 0x65;
    S_U8(0x9DF) = 2;
    stat_add(0x67);
    S_PTR(0x5F0) = lbl_1_rodata_24FAC;
    S_S16(0x88E) = -1;
    S_U8(0x9DD) = 3;
    stat_add(0xD1);
    S_PTR(0x798) = 0;
    S_S16(0x962) = -1;
    S_U8(0xA47) = 1;
    stat_add(0xD2);
    S_PTR(0x79C) = lbl_1_rodata_24FC8;
    S_S16(0x964) = 0xD1;
    S_U8(0xA48) = 2;
    stat_add(0xD3);
    S_PTR(0x7A0) = lbl_1_rodata_24FF4;
    S_S16(0x966) = -1;
    S_U8(0xA49) = 3;
    stat_add(0x41);
    S_PTR(0x558) = lbl_1_rodata_25020;
    S_S16(0x842) = -1;
    S_U8(0x9B7) = 0;
    stat_add(0x71);
    S_PTR(0x618) = lbl_1_rodata_25044;
    S_S16(0x8A2) = -1;
    S_U8(0x9E7) = 2;
    stat_add(0x74);
    S_PTR(0x624) = lbl_1_rodata_2507C;
    S_S16(0x8A8) = -1;
    S_U8(0x9EA) = 2;
    stat_add(0x72);
    S_PTR(0x61C) = lbl_1_rodata_250A4;
    S_S16(0x8A4) = -1;
    S_U8(0x9E8) = 2;
    stat_add(0x73);
    S_PTR(0x620) = lbl_1_rodata_250D4;
    S_S16(0x8A6) = -1;
    S_U8(0x9E9) = 2;
}

// Registers the fourth statistics group (ridges, coplanar sets, output).
extern "C" void fn_1_2EB680(void) {
    stat_add(0);
    S_PTR(0x454) = lbl_1_rodata_250F8;
    S_S16(0x7C0) = -1;
    S_U8(0x976) = 1;
    stat_add(2);
    S_PTR(0x45C) = lbl_1_rodata_2511C;
    S_S16(0x7C4) = 0;
    S_U8(0x978) = 6;
    stat_add(1);
    S_PTR(0x458) = lbl_1_rodata_25138;
    S_S16(0x7C2) = -1;
    S_U8(0x977) = 7;
    stat_add(0x19);
    S_PTR(0x4B8) = lbl_1_rodata_25154;
    S_S16(0x7F2) = -1;
    S_U8(0x98F) = 1;
    stat_add(0x1B);
    S_PTR(0x4C0) = lbl_1_rodata_2511C;
    S_S16(0x7F6) = 0x19;
    S_U8(0x991) = 6;
    stat_add(0x1A);
    S_PTR(0x4BC) = lbl_1_rodata_25138;
    S_S16(0x7F4) = -1;
    S_U8(0x990) = 7;
    stat_add(0x14);
    S_PTR(0x4A4) = lbl_1_rodata_25174;
    S_S16(0x7E8) = -1;
    S_U8(0x98A) = 1;
    stat_add(0x16);
    S_PTR(0x4AC) = lbl_1_rodata_2511C;
    S_S16(0x7EC) = 0x14;
    S_U8(0x98C) = 6;
    stat_add(0x15);
    S_PTR(0x4A8) = lbl_1_rodata_25138;
    S_S16(0x7EA) = -1;
    S_U8(0x98B) = 7;
    stat_add(0xB);
    S_PTR(0x480) = lbl_1_rodata_25194;
    S_S16(0x7D6) = -1;
    S_U8(0x981) = 1;
    stat_add(0xD);
    S_PTR(0x488) = lbl_1_rodata_2511C;
    S_S16(0x7DA) = 0xB;
    S_U8(0x983) = 6;
    stat_add(0xC);
    S_PTR(0x484) = lbl_1_rodata_25138;
    S_S16(0x7D8) = -1;
    S_U8(0x982) = 7;
    stat_add(0x27);
    S_PTR(0x4F0) = lbl_1_rodata_251C8;
    S_S16(0x80E) = -1;
    S_U8(0x99D) = 1;
    stat_add(0x29);
    S_PTR(0x4F8) = lbl_1_rodata_2511C;
    S_S16(0x812) = 0x27;
    S_U8(0x99F) = 6;
    stat_add(0x28);
    S_PTR(0x4F4) = lbl_1_rodata_25138;
    S_S16(0x810) = -1;
    S_U8(0x99E) = 7;
    stat_add(0x4C);
    S_PTR(0x584) = lbl_1_rodata_251E8;
    S_S16(0x858) = -1;
    S_U8(0x9C2) = 1;
    stat_add(0x4E);
    S_PTR(0x58C) = lbl_1_rodata_2511C;
    S_S16(0x85C) = 0x4C;
    S_U8(0x9C4) = 6;
    stat_add(0x4D);
    S_PTR(0x588) = lbl_1_rodata_25138;
    S_S16(0x85A) = -1;
    S_U8(0x9C3) = 7;
    stat_add(0x47);
    S_PTR(0x570) = lbl_1_rodata_25210;
    S_S16(0x84E) = -1;
    S_U8(0x9BD) = 1;
    stat_add(0x49);
    S_PTR(0x578) = lbl_1_rodata_2511C;
    S_S16(0x852) = 0x47;
    S_U8(0x9BF) = 6;
    stat_add(0x48);
    S_PTR(0x574) = lbl_1_rodata_25138;
    S_S16(0x850) = -1;
    S_U8(0x9BE) = 7;
}

// Registers the fifth statistics group (search, merges, output).
extern "C" void fn_1_2EB994(void) {
    stat_add(0x3E);
    S_PTR(0x54C) = lbl_1_rodata_25230;
    S_S16(0x83C) = -1;
    S_U8(0x9B4) = 0;
    stat_add(0xA9);
    S_PTR(0x6F8) = lbl_1_rodata_25248;
    S_S16(0x912) = -1;
    S_U8(0xA1F) = 1;
    stat_add(0x77);
    S_PTR(0x630) = lbl_1_rodata_2525C;
    S_S16(0x8AE) = 0xA9;
    S_U8(0x9ED) = 2;
    stat_add(0x78);
    S_PTR(0x634) = lbl_1_rodata_2528C;
    S_S16(0x8B0) = -1;
    S_U8(0x9EE) = 2;
    stat_add(0x7C);
    S_PTR(0x644) = lbl_1_rodata_25298;
    S_S16(0x8B8) = 0xA9;
    S_U8(0x9F2) = 2;
    stat_add(0x7D);
    S_PTR(0x648) = lbl_1_rodata_252CC;
    S_S16(0x8BA) = -1;
    S_U8(0x9F3) = 2;
    stat_add(0x79);
    S_PTR(0x638) = lbl_1_rodata_252F0;
    S_S16(0x8B2) = -1;
    S_U8(0x9EF) = 2;
    stat_add(0x7E);
    S_PTR(0x64C) = lbl_1_rodata_2531C;
    S_S16(0x8BC) = -1;
    S_U8(0x9F4) = 2;
    stat_add(0x6C);
    S_PTR(0x604) = lbl_1_rodata_2533C;
    S_S16(0x898) = -1;
    S_U8(0x9E2) = 7;
    stat_add(0x82);
    S_PTR(0x65C) = lbl_1_rodata_25380;
    S_S16(0x8C4) = -1;
    S_U8(0x9F8) = 8;
    stat_add(0xD9);
    S_PTR(0x7B8) = lbl_1_rodata_253B8;
    S_S16(0x972) = -1;
    S_U8(0xA4F) = 1;
    stat_add(0xDA);
    S_PTR(0x7BC) = lbl_1_rodata_253DC;
    S_S16(0x974) = -1;
    S_U8(0xA50) = 1;
    stat_add(0xC3);
    S_PTR(0x760) = lbl_1_rodata_25404;
    S_S16(0x946) = -1;
    S_U8(0xA39) = 1;
    stat_add(0x7F);
    S_PTR(0x650) = lbl_1_rodata_25438;
    S_S16(0x8BE) = -1;
    S_U8(0x9F5) = 1;
    stat_add(0x9C);
    S_PTR(0x6C4) = lbl_1_rodata_2544C;
    S_S16(0x8F8) = -1;
    S_U8(0xA12) = 1;
    stat_add(0x25);
    S_PTR(0x4E8) = lbl_1_rodata_25474;
    S_S16(0x80A) = -1;
    S_U8(0x99B) = 1;
    stat_add(0x24);
    S_PTR(0x4E4) = lbl_1_rodata_254A4;
    S_S16(0x808) = 0x25;
    S_U8(0x99A) = 2;
    stat_add(0x23);
    S_PTR(0x4E0) = lbl_1_rodata_254BC;
    S_S16(0x806) = -1;
    S_U8(0x999) = 3;
    stat_add(0x7A);
    S_PTR(0x63C) = lbl_1_rodata_254CC;
    S_S16(0x8B4) = -1;
    S_U8(0x9F0) = 1;
    stat_add(0x7B);
    S_PTR(0x640) = lbl_1_rodata_254EC;
    S_S16(0x8B6) = -1;
    S_U8(0x9F1) = 1;
    stat_add(0x76);
    S_PTR(0x62C) = lbl_1_rodata_25500;
    S_S16(0x8AC) = -1;
    S_U8(0x9EC) = 1;
    stat_add(0x80);
    S_PTR(0x654) = lbl_1_rodata_25528;
    S_S16(0x8C0) = -1;
    S_U8(0x9F6) = 1;
    stat_add(0x26);
    S_PTR(0x4EC) = lbl_1_rodata_25544;
    S_S16(0x80C) = -1;
    S_U8(0x99C) = 1;
    stat_add(0x2A);
    S_PTR(0x4FC) = lbl_1_rodata_25578;
    S_S16(0x814) = -1;
    S_U8(0x9A0) = 1;
    stat_add(0x75);
    S_PTR(0x628) = lbl_1_rodata_255A0;
    S_S16(0x8AA) = -1;
    S_U8(0x9EB) = 1;
    stat_add(0x86);
    S_PTR(0x66C) = lbl_1_rodata_255D4;
    S_S16(0x8CC) = -1;
    S_U8(0x9FC) = 1;
    stat_add(0xC0);
    S_PTR(0x754) = lbl_1_rodata_255F8;
    S_S16(0x940) = -1;
    S_U8(0xA36) = 2;
}

// Registers the sixth statistics group (memory, points, input).
extern "C" void fn_1_2EBE08(void) {
    stat_add(0x3C);
    S_PTR(0x544) = lbl_1_rodata_25614;
    S_S16(0x838) = -1;
    S_U8(0x9B2) = 0;
    stat_add(0x60);
    S_PTR(0x5D4) = lbl_1_rodata_25634;
    S_S16(0x880) = -1;
    S_U8(0x9D6) = 1;
    stat_add(0x63);
    S_PTR(0x5E0) = lbl_1_rodata_25664;
    S_S16(0x886) = 0x60;
    S_U8(0x9D9) = 1;
    stat_add(0x61);
    S_PTR(0x5D8) = lbl_1_rodata_25690;
    S_S16(0x882) = -1;
    S_U8(0x9D7) = 1;
    stat_add(0x62);
    S_PTR(0x5DC) = lbl_1_rodata_256C8;
    S_S16(0x884) = 0x61;
    S_U8(0x9D8) = 1;
    stat_add(0x4B);
    S_PTR(0x580) = lbl_1_rodata_256F0;
    S_S16(0x856) = -1;
    S_U8(0x9C1) = 1;
    stat_add(0x46);
    S_PTR(0x56C) = lbl_1_rodata_25718;
    S_S16(0x84C) = -1;
    S_U8(0x9BC) = 1;
    stat_add(0x3D);
    S_PTR(0x548) = lbl_1_rodata_25740;
    S_S16(0x83A) = -1;
    S_U8(0x9B3) = 0;
    stat_add(7);
    S_PTR(0x470) = lbl_1_rodata_25764;
    S_S16(0x7CE) = -1;
    S_U8(0x97D) = 1;
    stat_add(0xF);
    S_PTR(0x490) = lbl_1_rodata_25788;
    S_S16(0x7DE) = -1;
    S_U8(0x985) = 1;
    stat_add(0x10);
    S_PTR(0x494) = lbl_1_rodata_257B8;
    S_S16(0x7E0) = -1;
    S_U8(0x986) = 1;
    stat_add(0x11);
    S_PTR(0x498) = lbl_1_rodata_257D8;
    S_S16(0x7E2) = -1;
    S_U8(0x987) = 1;
    stat_add(0x37);
    S_PTR(0x530) = lbl_1_rodata_25800;
    S_S16(0x82E) = -1;
    S_U8(0x9AD) = 1;
    stat_add(0x1C);
    S_PTR(0x4C4) = lbl_1_rodata_25834;
    S_S16(0x7F8) = -1;
    S_U8(0x992) = 1;
    stat_add(0x1D);
    S_PTR(0x4C8) = lbl_1_rodata_25854;
    S_S16(0x7FA) = -1;
    S_U8(0x993) = 1;
    stat_add(0x18);
    S_PTR(0x4B4) = lbl_1_rodata_25878;
    S_S16(0x7F0) = -1;
    S_U8(0x98E) = 1;
}

// Registers the seventh statistics group (input, halfspaces, output).
extern "C" void fn_1_2EC2BC(void) {
    stat_add(0x3B);
    S_PTR(0x540) = lbl_1_rodata_25A54;
    S_S16(0x836) = -1;
    S_U8(0x9B1) = 0;
    stat_add(0x2D);
    S_PTR(0x508) = lbl_1_rodata_25A8C;
    S_S16(0x81A) = -1;
    S_U8(0x9A3) = 2;
    stat_add(0x2E);
    S_PTR(0x50C) = lbl_1_rodata_25AA4;
    S_S16(0x81C) = -1;
    S_U8(0x9A4) = 3;
    stat_add(0x50);
    S_PTR(0x594) = lbl_1_rodata_25AD0;
    S_S16(0x860) = -1;
    S_U8(0x9C6) = 1;
    stat_add(0x52);
    S_PTR(0x59C) = lbl_1_rodata_25AE4;
    S_S16(0x864) = 0x50;
    S_U8(0x9C8) = 2;
    stat_add(0x51);
    S_PTR(0x598) = lbl_1_rodata_25AF8;
    S_S16(0x862) = -1;
    S_U8(0x9C7) = 3;
    stat_add(0x53);
    S_PTR(0x5A0) = lbl_1_rodata_25B0C;
    S_S16(0x866) = 0x50;
    S_U8(0x9C9) = 2;
    stat_add(0x59);
    S_PTR(0x5B8) = lbl_1_rodata_25B24;
    S_S16(0x872) = -1;
    S_U8(0x9CF) = 1;
    stat_add(0x5B);
    S_PTR(0x5C0) = lbl_1_rodata_25AE4;
    S_S16(0x876) = 0x59;
    S_U8(0x9D1) = 2;
    stat_add(0x5A);
    S_PTR(0x5BC) = lbl_1_rodata_25AF8;
    S_S16(0x874) = -1;
    S_U8(0x9D0) = 3;
    stat_add(0x5C);
    S_PTR(0x5C4) = lbl_1_rodata_25B3C;
    S_S16(0x878) = 0x59;
    S_U8(0x9D2) = 1;
    stat_add(0x5D);
    S_PTR(0x5C8) = lbl_1_rodata_25B54;
    S_S16(0x87A) = -1;
    S_U8(0x9D3) = 1;
    stat_add(0x55);
    S_PTR(0x5A8) = lbl_1_rodata_25B74;
    S_S16(0x86A) = -1;
    S_U8(0x9CB) = 1;
    stat_add(0x57);
    S_PTR(0x5B0) = lbl_1_rodata_25AE4;
    S_S16(0x86E) = 0x55;
    S_U8(0x9CD) = 2;
    stat_add(0x56);
    S_PTR(0x5AC) = lbl_1_rodata_25AF8;
    S_S16(0x86C) = -1;
    S_U8(0x9CC) = 3;
    stat_add(0x58);
    S_PTR(0x5B4) = lbl_1_rodata_25B3C;
    S_S16(0x870) = 0x55;
    S_U8(0x9CE) = 1;
    stat_add(0xA0);
    S_PTR(0x6D4) = lbl_1_rodata_25B8C;
    S_S16(0x900) = -1;
    S_U8(0xA16) = 1;
    stat_add(0x9D);
    S_PTR(0x6C8) = lbl_1_rodata_25BB4;
    S_S16(0x8FA) = -1;
    S_U8(0xA13) = 1;
    stat_add(0x9F);
    S_PTR(0x6D0) = lbl_1_rodata_25BE4;
    S_S16(0x8FE) = -1;
    S_U8(0xA15) = 1;
    stat_add(0xA1);
    S_PTR(0x6D8) = lbl_1_rodata_25C1C;
    S_S16(0x902) = -1;
    S_U8(0xA17) = 1;
    stat_add(0xA4);
    S_PTR(0x6E4) = lbl_1_rodata_25C2C;
    S_S16(0x908) = -1;
    S_U8(0xA1A) = 1;
    stat_add(0x1F);
    S_PTR(0x4D0) = lbl_1_rodata_25C50;
    S_S16(0x7FE) = -1;
    S_U8(0x995) = 1;
    stat_add(0x6B);
    S_PTR(0x600) = lbl_1_rodata_25C80;
    S_S16(0x896) = -1;
    S_U8(0x9E1) = 6;
}

// Registers the eighth statistics group (memory, vertices, facets).
extern "C" void fn_1_2EC664(void) {
    stat_add(0x40);
    S_PTR(0x554) = lbl_1_rodata_25CAC;
    S_S16(0x840) = -1;
    S_U8(0x9B6) = 0;
    stat_add(0xAA);
    S_PTR(0x6FC) = lbl_1_rodata_25CC4;
    S_S16(0x914) = -1;
    S_U8(0xA20) = 1;
    stat_add(0xB0);
    S_PTR(0x714) = lbl_1_rodata_25CD8;
    S_S16(0x920) = -1;
    S_U8(0xA26) = 1;
    stat_add(0xB1);
    S_PTR(0x718) = lbl_1_rodata_25CFC;
    S_S16(0x922) = -1;
    S_U8(0xA27) = 7;
    stat_add(0x6E);
    S_PTR(0x60C) = lbl_1_rodata_25D14;
    S_S16(0x89C) = -1;
    S_U8(0x9E4) = 3;
    stat_add(0xC8);
    S_PTR(0x774) = lbl_1_rodata_25D34;
    S_S16(0x950) = 0xAA;
    S_U8(0xA3E) = 1;
    stat_add(0x64);
    S_PTR(0x5E4) = lbl_1_rodata_25D58;
    S_S16(0x888) = 0xAA;
    S_U8(0x9DA) = 1;
    stat_add(0xD5);
    S_PTR(0x7A8) = lbl_1_rodata_25D8C;
    S_S16(0x96A) = 0xAA;
    S_U8(0xA4B) = 2;
    stat_add(0xD6);
    S_PTR(0x7AC) = lbl_1_rodata_25DB0;
    S_S16(0x96C) = -1;
    S_U8(0xA4C) = 3;
    stat_add(0xD7);
    S_PTR(0x7B0) = lbl_1_rodata_25DBC;
    S_S16(0x96E) = 0xAA;
    S_U8(0xA4D) = 2;
    stat_add(0xD8);
    S_PTR(0x7B4) = lbl_1_rodata_25DB0;
    S_S16(0x970) = -1;
    S_U8(0xA4E) = 3;
    stat_add(0xC2);
    S_PTR(0x75C) = lbl_1_rodata_25DE0;
    S_S16(0x944) = 0xAA;
    S_U8(0xA38) = 1;
    stat_add(0x89);
    S_PTR(0x678) = lbl_1_rodata_25E04;
    S_S16(0x8D2) = 0xAA;
    S_U8(0x9FF) = 2;
    stat_add(0x8A);
    S_PTR(0x67C) = lbl_1_rodata_25E2C;
    S_S16(0x8D4) = -1;
    S_U8(0xA00) = 3;
    stat_add(0x87);
    S_PTR(0x670) = lbl_1_rodata_25E54;
    S_S16(0x8CE) = 0xAA;
    S_U8(0x9FD) = 6;
    stat_add(0x88);
    S_PTR(0x674) = lbl_1_rodata_25E70;
    S_S16(0x8D0) = -1;
    S_U8(0x9FE) = 6;
    stat_add(0xA6);
    S_PTR(0x6EC) = lbl_1_rodata_25E88;
    S_S16(0x90C) = 0xA5;
    S_U8(0xA1C) = 6;
    stat_add(0xA7);
    S_PTR(0x6F0) = lbl_1_rodata_25E70;
    S_S16(0x90E) = -1;
    S_U8(0xA1D) = 6;
    stat_add(0xA5);
    S_PTR(0x6E8) = lbl_1_rodata_25EA4;
    S_S16(0x90A) = -1;
    S_U8(0xA1B) = 1;
    stat_add(0xBE);
    S_PTR(0x74C) = lbl_1_rodata_25EB8;
    S_S16(0x93C) = -1;
    S_U8(0xA34) = 1;
    stat_add(0x2F);
    S_PTR(0x510) = lbl_1_rodata_25EE4;
    S_S16(0x81E) = -1;
    S_U8(0x9A5) = 1;
    stat_add(0x8E);
    stat_add(0x93);
    S_PTR(0x68C) = lbl_1_rodata_25F10;
    S_S16(0x8DC) = -1;
    S_U8(0xA04) = 1;
    stat_add(0x91);
    S_PTR(0x6A0) = lbl_1_rodata_25F44;
    S_S16(0x8E6) = -1;
    S_U8(0xA09) = 1;
    stat_add(0x92);
    S_PTR(0x698) = lbl_1_rodata_25F6C;
    S_S16(0x8E2) = -1;
    S_U8(0xA07) = 1;
    stat_add(0x5F);
    S_PTR(0x69C) = lbl_1_rodata_25F94;
    S_S16(0x8E4) = -1;
    S_U8(0xA08) = 1;
    stat_add(0x9A);
    S_PTR(0x5D0) = lbl_1_rodata_25FC4;
    S_S16(0x87E) = -1;
    S_U8(0x9D5) = 1;
    stat_add(0x36);
    S_PTR(0x6BC) = lbl_1_rodata_25FD8;
    S_S16(0x8F4) = -1;
    S_U8(0xA10) = 1;
    stat_add(0xC1);
    S_PTR(0x52C) = lbl_1_rodata_25FFC;
    S_S16(0x82C) = -1;
    S_U8(0x9AC) = 1;
    stat_add(0x12);
    S_PTR(0x758) = lbl_1_rodata_26024;
    S_S16(0x942) = -1;
    S_U8(0xA37) = 1;
    S_PTR(0x49C) = lbl_1_rodata_2604C;
    S_S16(0x7E4) = 0xC1;
    S_U8(0x988) = 1;
}

// Registers the ninth statistics group (sets, memory, merges, output).
extern "C" void fn_1_2ECB40(void) {
    stat_reg(0x38, lbl_1_rodata_2606C, -1, 0);
    stat_reg(0xD4, lbl_1_rodata_26080, -1, 1);
    stat_reg(0x94, lbl_1_rodata_260A0, -1, 1);
    stat_reg(0x8F, lbl_1_rodata_260BC, -1, 1);
    stat_reg(0x90, lbl_1_rodata_260E8, -1, 1);
    stat_reg(0x98, lbl_1_rodata_26118, -1, 1);
    stat_reg(0x98, lbl_1_rodata_26134, 0x94, 2);
    stat_reg(0x6D, lbl_1_rodata_26158, -1, 3);
    stat_reg(0x97, lbl_1_rodata_26174, 0x94, 2);
    stat_reg(0x6A, lbl_1_rodata_2619C, -1, 3);
    stat_reg(0x99, lbl_1_rodata_261B8, 0x94, 2);
    stat_reg(0x6F, lbl_1_rodata_261E0, -1, 3);
    stat_reg(0x9B, lbl_1_rodata_261FC, 0xD4, 2);
    stat_reg(0x70, lbl_1_rodata_2619C, -1, 3);
    stat_reg(0x22, lbl_1_rodata_26224, -1, 6);
    stat_reg(0xC7, lbl_1_rodata_26248, -1, 1);
    stat_reg(0xBF, lbl_1_rodata_26264, -1, 1);
    stat_reg(0xC6, lbl_1_rodata_26280, -1, 1);
    stat_reg(0xA8, lbl_1_rodata_2629C, -1, 1);
    stat_reg(0x96, lbl_1_rodata_262B8, 0x94, 2);
    stat_reg(0x95, lbl_1_rodata_262E0, -1, 3);
    stat_reg(3, 0, -1, 1);
    stat_reg(4, lbl_1_rodata_2630C, 3, 6);
    stat_reg(5, lbl_1_rodata_26344, -1, 7);
    stat_reg(6, lbl_1_rodata_26380, -1, 8);
    stat_reg(8, lbl_1_rodata_263BC, -1, 6);
    stat_reg(9, lbl_1_rodata_263D4, -1, 7);
    stat_reg(0xA, lbl_1_rodata_263EC, -1, 8);
}

// Registers the tenth statistics group (output, memory, widths).
extern "C" void fn_1_2ECFC0(void) {
    stat_reg(0x39, lbl_1_rodata_26404, -1, 0);
    stat_reg(0x8B, 0, -1, 1);
    stat_reg(0x8C, lbl_1_rodata_2641C, 0x8B, 6);
    stat_reg(0x8D, lbl_1_rodata_26450, -1, 7);
    stat_reg(0xCF, lbl_1_rodata_2647C, -1, 7);
    stat_reg(0xD0, lbl_1_rodata_264AC, -1, 8);
    stat_reg(0x81, lbl_1_rodata_264DC, -1, 8);
    S_S32(0xB54) = S_S32(0xB50);
    stat_reg(0x3A, lbl_1_rodata_26508, -1, 0);
    stat_reg(0x21, lbl_1_rodata_26540, -1, 1);
    stat_reg(0x17, lbl_1_rodata_26560, -1, 1);
    stat_reg(0x4F, lbl_1_rodata_26580, -1, 1);
    stat_reg(0x1E, lbl_1_rodata_26590, -1, 1);
    stat_reg(0x20, lbl_1_rodata_265BC, -1, 1);
    stat_reg(0x83, lbl_1_rodata_265E0, -1, 1);
    stat_reg(0x85, lbl_1_rodata_2661C, -1, 1);
    stat_reg(0x0E, lbl_1_rodata_2664C, -1, 1);
    stat_reg(0x5E, lbl_1_rodata_26674, -1, 1);
    stat_reg(0x84, lbl_1_rodata_266A0, -1, 1);
}

extern "C" {
f32 fn_1_2BD21C(void* a, void* b);
void fn_1_2BE5E0(void* a, void* b, f32* out);
s32 fn_1_2E7D68(void* set);
}

// qhull summary statistics: walks facets and vertices and fills the qhstat
// accumulators (sizes, neighbour distances, memory estimates).
extern "C" void fn_1_2EA99C(void) {
    s32 saved16C = H_S32(0x16C);
    s32 prod = H_S32(0x200) * H_S32(0xA0C);
    H_S32(0xB1C) = saved16C;
    H_S32(0x16C) = 0;
    S_S32(0x1C4) = 0;
    S_S32(0x1C8) = prod + 0x1694;
    S_S32(0x1CC) = 0;
    S_S32(0x1D0) = 0;
    S_S32(0xC) = 0;
    S_F32(0x10) = 0.0f;
    S_S32(0x260) = 0;
    S_S32(0x250) = 0;
    S_S32(0x25C) = 0;
    S_S32(0x264) = 0;
    S_S32(0x26C) = 0;
    S_S32(0x258) = 0;
    S_S32(0x254) = 0;
    S_S32(0x350) = H_S32(0xA50) -
        fn_1_2E7D68((void*)H_S32(0xAE4));
    u32 f7C = H_U32(0x7C);
    if ((f7C != 0 || H_U32(0x8) != 0 || H_F32(0xA80) < __float_max * 0.5f) &&
        S_F32(0x1B0) < H_F32(0xA88)) {
        S_F32(0x1B0) = H_F32(0xA88);
    }
    if (f7C != 0 && S_F32(0x208) > H_F32(0xA90)) {
        S_F32(0x208) = H_F32(0xA90);
    }
    void* f = H_PTR(0xA18);
    while (f != 0 && *(void**)((char*)f + 0x1C) != 0) {
        *(u8*)((char*)f + 0x3D) &= ~2;
        f = *(void**)((char*)f + 0x1C);
    }
    if (H_U32(0x30) != 0) {
        f = H_PTR(0xA18);
        while (f != 0 && *(void**)((char*)f + 0x1C) != 0) {
            if (((*(u8*)((char*)f + 0x3E) >> 6) & 1) != H_U32(0x1D0)) {
                *(u8*)((char*)f + 0x3D) |= 2;
            }
            f = *(void**)((char*)f + 0x1C);
        }
    }
    f = H_PTR(0xA18);
    while (f != 0 && *(void**)((char*)f + 0x1C) != 0) {
        char* facet = (char*)f;
        if (((*(u8*)(facet + 0x3D) >> 4) & 1) == 0 || H_U32(0xA94) == 0) {
            s32 n20 = fn_1_2E7D68(*(void**)(facet + 0x20));
            s32 n28 = fn_1_2E7D68(*(void**)(facet + 0x28));
            s32 n24 = fn_1_2E7D68(*(void**)(facet + 0x24));
            S_S32(0x250)++;
            S_S32(0x264) += n20;
            if (S_S32(0x1BC) < n20) S_S32(0x1BC) = n20;
            S_S32(0x25C) += n28;
            if (S_S32(0x1A8) < n28) S_S32(0x1A8) = n28;
            s32 n3C = ((u16)*(u16*)(facet + 0x3C) >> 7) & 0x1FF;
            S_S32(0x258) += n3C;
            if (S_S32(0x254) < n3C) S_S32(0x254) = n3C;
            if (((*(u8*)(facet + 0x3D) >> 2) & 1) == 0) {
                if (n20 == H_S32(0x1F8)) {
                    S_S32(0x240)++;
                } else {
                    S_S32(0x23C)++;
                }
            }
            if (n24 != 0) {
                S_S32(0x260) += n24;
                if (S_S32(0x1B4) < n24) S_S32(0x1B4) = n24;
            }
            S_S32(0x1C4) = H_S32(0xA0C) + (n28 + n20) * 4 + S_S32(0x1C4) + 0x50;
            if (*(void**)(facet + 0x24) != 0) {
                S_S32(0x1CC) = n24 * 4 +
                    ((u32)((u32)n24 * (u32)(((H_S32(0x1F8) - 1) * 4) + 0x18)) >> 1) +
                    S_S32(0x1CC) + 8;
            }
            if (*(void**)(facet + 0x2C) != 0) {
                S_S32(0x1C8) = fn_1_2E7D68(*(void**)(facet + 0x2C)) * 4 +
                               S_S32(0x1C8) + 8;
            }
            if (*(void**)(facet + 0x30) != 0) {
                S_S32(0x1C8) = fn_1_2E7D68(*(void**)(facet + 0x30)) * 4 +
                               S_S32(0x1C8) + 8;
            }
            u8 flags = *(u8*)(facet + 0x3D);
            if ((flags & 2) == 0) {
                *(u8*)(facet + 0x3D) = flags | 2;
                void** set = (void**)*(void**)(facet + 0x28);
                if (set != 0) {
                    for (void* nb = set[1]; nb != 0; nb = *++set) {
                        if (nb == (void*)1 || nb == (void*)2) continue;
                        char* neighbor = (char*)nb;
                        if ((*(u8*)(neighbor + 0x3D) & 2) != 0) continue;
                        if (*(void**)(facet + 0xC) == 0) continue;
                        if (*(void**)(neighbor + 0xC) == 0) continue;
                        f32 dist = fn_1_2BD21C(*(void**)(facet + 0xC),
                                              *(void**)(neighbor + 0xC));
                        f32 sum = S_F32(0x10) + dist;
                        f32 max = S_F32(0x14);
                        S_S32(0xC)++;
                        S_F32(0x10) = sum;
                        if (max < dist) S_F32(0x14) = dist;
                        if (S_F32(0x18) > dist) S_F32(0x18) = dist;
                    }
                }
                if (*(void**)(facet + 0xC) != 0) {
                    void** vset = (void**)*(void**)(facet + 0x20);
                    if (vset != 0) {
                        for (void* v = vset[1]; v != 0; v = *++vset) {
                            S_S32(0xD4)++;
                            f32 d;
                            fn_1_2BE5E0(*(void**)((char*)v + 8), facet, &d);
                            if (S_F32(0x33C) < d) S_F32(0x33C) = d;
                            if (S_F32(0x340) > d) S_F32(0x340) = d;
                        }
                    }
                }
            }
        }
        f = *(void**)((char*)f + 0x1C);
    }
    void* v = H_PTR(0xA40);
    while (v != 0 && *(void**)((char*)v + 0) != 0) {
        if ((*(u8*)((char*)v + 0x17) & 0x10) == 0) {
            S_S32(0x1D0) += 0x18;
            if (*(void**)((char*)v + 0xC) != 0) {
                s32 n = fn_1_2E7D68(*(void**)((char*)v + 0xC));
                S_S32(0x26C) += n;
                if (S_S32(0x1C0) < n) S_S32(0x1C0) = n;
                S_S32(0x1D0) = n * 4 + S_S32(0x1D0) + 0x18;
            }
        }
        v = *(void**)((char*)v + 0);
    }
    H_S32(0x16C) = H_S32(0xB1C);
}
