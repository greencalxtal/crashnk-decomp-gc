#ifndef IG_VTABLE_H
#define IG_VTABLE_H

/* ============================================================================
 * include/ig/ig_vtable.h - generic view of an engine object vtable.
 *
 * The Alchemy vtables are long (hundreds of slots) and a source usually
 * calls one slot of a class. Instead of redeclaring the whole table per
 * unit, every slot up to 0x10C is declared here, named by its byte offset
 * from the vptr (slot n sits at 8 + 4n, as in ig_object.h). A call site
 * casts the object to igObjectVt and calls vXX; the class is never
 * instantiated, so no vtable is emitted.
 *
 * One argument of one word: enough for the calls seen so far. Add a
 * second class here (with its own arity) when a call needs another shape.
 * ========================================================================== */

#include "ig/ig_types.h"

/* mwcc's object vptr points at the first word of the vtable, whose first two
 * words are a header, so slot n sits at 8 + 4n. The host C++ ABI (Itanium, used
 * by g++ on every PORT target) makes the vptr point past two header words
 * (offset-to-top, typeinfo), so a view class of a mwcc vtable needs two dummy
 * virtuals first: its slot n is then read at 8 + 4n from the mwcc table.
 * Views here are never instantiated, so no host vtable is emitted from them. */
#ifdef PORT
#define IG_MWCC_VT_HEADER() \
    virtual void _mwcc_header0(); \
    virtual void _mwcc_header1()
#else
#define IG_MWCC_VT_HEADER()
#endif

class igObjectVt {
public:
    IG_MWCC_VT_HEADER();
    virtual void* v0x008(void* a);
    virtual void* v0x00C(void* a);
    virtual void* v0x010(void* a);
    virtual void* v0x014(void* a);
    virtual void* v0x018(void* a);
    virtual void* v0x01C(void* a);
    virtual void* v0x020(void* a);
    virtual void* v0x024(void* a);
    virtual void* v0x028(void* a);
    virtual void* v0x02C(void* a);
    virtual void* v0x030(void* a);
    virtual void* v0x034(void* a);
    virtual void* v0x038(void* a);
    virtual void* v0x03C(void* a);
    virtual void* v0x040(void* a);
    virtual void* v0x044(void* a);
    virtual void* v0x048(void* a);
    virtual void* v0x04C(void* a);
    virtual void* v0x050(void* a);
    virtual void* v0x054(void* a);
    virtual void* v0x058(void* a);
    virtual void* v0x05C(void* a);
    virtual void* v0x060(void* a);
    virtual void* v0x064(void* a);
    virtual void* v0x068(void* a);
    virtual void* v0x06C(void* a);
    virtual void* v0x070(void* a);
    virtual void* v0x074(void* a);
    virtual void* v0x078(void* a);
    virtual void* v0x07C(void* a);
    virtual void* v0x080(void* a);
    virtual void* v0x084(void* a);
    virtual void* v0x088(void* a);
    virtual void* v0x08C(void* a);
    virtual void* v0x090(void* a);
    virtual void* v0x094(void* a);
    virtual void* v0x098(void* a);
    virtual void* v0x09C(void* a);
    virtual void* v0x0A0(void* a);
    virtual void* v0x0A4(void* a);
    virtual void* v0x0A8(void* a);
    virtual void* v0x0AC(void* a);
    virtual void* v0x0B0(void* a);
    virtual void* v0x0B4(void* a);
    virtual void* v0x0B8(void* a);
    virtual void* v0x0BC(void* a);
    virtual void* v0x0C0(void* a);
    virtual void* v0x0C4(void* a);
    virtual void* v0x0C8(void* a);
    virtual void* v0x0CC(void* a);
    virtual void* v0x0D0(void* a);
    virtual void* v0x0D4(void* a);
    virtual void* v0x0D8(void* a);
    virtual void* v0x0DC(void* a);
    virtual void* v0x0E0(void* a);
    virtual void* v0x0E4(void* a);
    virtual void* v0x0E8(void* a);
    virtual void* v0x0EC(void* a);
    virtual void* v0x0F0(void* a);
    virtual void* v0x0F4(void* a);
    virtual void* v0x0F8(void* a);
    virtual void* v0x0FC(void* a);
    virtual void* v0x100(void* a);
    virtual void* v0x104(void* a);
    virtual void* v0x108(void* a);
    virtual void* v0x10C(void* a);
    virtual void* v0x110(void* a);
    virtual void* v0x114(void* a);
    virtual void* v0x118(void* a);
    virtual void* v0x11C(void* a);
    virtual void* v0x120(void* a);
    virtual void* v0x124(void* a);
    virtual void* v0x128(void* a);
    virtual void* v0x12C(void* a);
    virtual void* v0x130(void* a);
    virtual void* v0x134(void* a);
    virtual void* v0x138(void* a);
    virtual void* v0x13C(void* a);
};

/* Same table for calls that take no argument. */
class igObjectVt0 {
public:
    IG_MWCC_VT_HEADER();
    virtual void* v0x008();
    virtual void* v0x00C();
    virtual void* v0x010();
    virtual void* v0x014();
    virtual void* v0x018();
    virtual void* v0x01C();
    virtual void* v0x020();
    virtual void* v0x024();
    virtual void* v0x028();
    virtual void* v0x02C();
    virtual void* v0x030();
    virtual void* v0x034();
    virtual void* v0x038();
    virtual void* v0x03C();
    virtual void* v0x040();
    virtual void* v0x044();
    virtual void* v0x048();
    virtual void* v0x04C();
    virtual void* v0x050();
    virtual void* v0x054();
    virtual void* v0x058();
    virtual void* v0x05C();
    virtual void* v0x060();
    virtual void* v0x064();
    virtual void* v0x068();
    virtual void* v0x06C();
    virtual void* v0x070();
    virtual void* v0x074();
    virtual void* v0x078();
    virtual void* v0x07C();
    virtual void* v0x080();
    virtual void* v0x084();
    virtual void* v0x088();
    virtual void* v0x08C();
    virtual void* v0x090();
    virtual void* v0x094();
    virtual void* v0x098();
    virtual void* v0x09C();
    virtual void* v0x0A0();
    virtual void* v0x0A4();
    virtual void* v0x0A8();
    virtual void* v0x0AC();
    virtual void* v0x0B0();
    virtual void* v0x0B4();
    virtual void* v0x0B8();
    virtual void* v0x0BC();
    virtual void* v0x0C0();
    virtual void* v0x0C4();
    virtual void* v0x0C8();
    virtual void* v0x0CC();
    virtual void* v0x0D0();
    virtual void* v0x0D4();
    virtual void* v0x0D8();
    virtual void* v0x0DC();
    virtual void* v0x0E0();
    virtual void* v0x0E4();
    virtual void* v0x0E8();
    virtual void* v0x0EC();
    virtual void* v0x0F0();
    virtual void* v0x0F4();
    virtual void* v0x0F8();
    virtual void* v0x0FC();
    virtual void* v0x100();
    virtual void* v0x104();
    virtual void* v0x108();
    virtual void* v0x10C();
    virtual void* v0x110();
    virtual void* v0x114();
    virtual void* v0x118();
    virtual void* v0x11C();
    virtual void* v0x120();
    virtual void* v0x124();
    virtual void* v0x128();
    virtual void* v0x12C();
    virtual void* v0x130();
    virtual void* v0x134();
    virtual void* v0x138();
    virtual void* v0x13C();
    virtual void* v0x140();
};

/* Two-argument variant. */
class igObjectVt2 {
public:
    IG_MWCC_VT_HEADER();
    virtual void* v0x008(void* a, void* b);
    virtual void* v0x00C(void* a, void* b);
    virtual void* v0x010(void* a, void* b);
    virtual void* v0x014(void* a, void* b);
    virtual void* v0x018(void* a, void* b);
    virtual void* v0x01C(void* a, void* b);
    virtual void* v0x020(void* a, void* b);
    virtual void* v0x024(void* a, void* b);
    virtual void* v0x028(void* a, void* b);
    virtual void* v0x02C(void* a, void* b);
    virtual void* v0x030(void* a, void* b);
    virtual void* v0x034(void* a, void* b);
    virtual void* v0x038(void* a, void* b);
    virtual void* v0x03C(void* a, void* b);
    virtual void* v0x040(void* a, void* b);
    virtual void* v0x044(void* a, void* b);
    virtual void* v0x048(void* a, void* b);
    virtual void* v0x04C(void* a, void* b);
    virtual void* v0x050(void* a, void* b);
    virtual void* v0x054(void* a, void* b);
    virtual void* v0x058(void* a, void* b);
    virtual void* v0x05C(void* a, void* b);
    virtual void* v0x060(void* a, void* b);
    virtual void* v0x064(void* a, void* b);
    virtual void* v0x068(void* a, void* b);
    virtual void* v0x06C(void* a, void* b);
    virtual void* v0x070(void* a, void* b);
    virtual void* v0x074(void* a, void* b);
    virtual void* v0x078(void* a, void* b);
    virtual void* v0x07C(void* a, void* b);
    virtual void* v0x080(void* a, void* b);
    virtual void* v0x084(void* a, void* b);
    virtual void* v0x088(void* a, void* b);
    virtual void* v0x08C(void* a, void* b);
    virtual void* v0x090(void* a, void* b);
    virtual void* v0x094(void* a, void* b);
    virtual void* v0x098(void* a, void* b);
    virtual void* v0x09C(void* a, void* b);
    virtual void* v0x0A0(void* a, void* b);
    virtual void* v0x0A4(void* a, void* b);
    virtual void* v0x0A8(void* a, void* b);
    virtual void* v0x0AC(void* a, void* b);
    virtual void* v0x0B0(void* a, void* b);
    virtual void* v0x0B4(void* a, void* b);
    virtual void* v0x0B8(void* a, void* b);
    virtual void* v0x0BC(void* a, void* b);
    virtual void* v0x0C0(void* a, void* b);
    virtual void* v0x0C4(void* a, void* b);
    virtual void* v0x0C8(void* a, void* b);
    virtual void* v0x0CC(void* a, void* b);
    virtual void* v0x0D0(void* a, void* b);
    virtual void* v0x0D4(void* a, void* b);
    virtual void* v0x0D8(void* a, void* b);
    virtual void* v0x0DC(void* a, void* b);
    virtual void* v0x0E0(void* a, void* b);
    virtual void* v0x0E4(void* a, void* b);
    virtual void* v0x0E8(void* a, void* b);
    virtual void* v0x0EC(void* a, void* b);
    virtual void* v0x0F0(void* a, void* b);
    virtual void* v0x0F4(void* a, void* b);
    virtual void* v0x0F8(void* a, void* b);
    virtual void* v0x0FC(void* a, void* b);
    virtual void* v0x100(void* a, void* b);
    virtual void* v0x104(void* a, void* b);
    virtual void* v0x108(void* a, void* b);
    virtual void* v0x10C(void* a, void* b);
    virtual void* v0x110(void* a, void* b);
    virtual void* v0x114(void* a, void* b);
    virtual void* v0x118(void* a, void* b);
    virtual void* v0x11C(void* a, void* b);
    virtual void* v0x120(void* a, void* b);
    virtual void* v0x124(void* a, void* b);
    virtual void* v0x128(void* a, void* b);
    virtual void* v0x12C(void* a, void* b);
    virtual void* v0x130(void* a, void* b);
    virtual void* v0x134(void* a, void* b);
    virtual void* v0x138(void* a, void* b);
    virtual void* v0x13C(void* a, void* b);
};

/* Three-argument variant. */
class igObjectVt3 {
public:
    IG_MWCC_VT_HEADER();
    virtual void* v0x008(void* a, void* b, void* c);
    virtual void* v0x00C(void* a, void* b, void* c);
    virtual void* v0x010(void* a, void* b, void* c);
    virtual void* v0x014(void* a, void* b, void* c);
    virtual void* v0x018(void* a, void* b, void* c);
    virtual void* v0x01C(void* a, void* b, void* c);
    virtual void* v0x020(void* a, void* b, void* c);
    virtual void* v0x024(void* a, void* b, void* c);
    virtual void* v0x028(void* a, void* b, void* c);
    virtual void* v0x02C(void* a, void* b, void* c);
    virtual void* v0x030(void* a, void* b, void* c);
    virtual void* v0x034(void* a, void* b, void* c);
    virtual void* v0x038(void* a, void* b, void* c);
    virtual void* v0x03C(void* a, void* b, void* c);
    virtual void* v0x040(void* a, void* b, void* c);
    virtual void* v0x044(void* a, void* b, void* c);
    virtual void* v0x048(void* a, void* b, void* c);
    virtual void* v0x04C(void* a, void* b, void* c);
    virtual void* v0x050(void* a, void* b, void* c);
    virtual void* v0x054(void* a, void* b, void* c);
    virtual void* v0x058(void* a, void* b, void* c);
    virtual void* v0x05C(void* a, void* b, void* c);
    virtual void* v0x060(void* a, void* b, void* c);
    virtual void* v0x064(void* a, void* b, void* c);
    virtual void* v0x068(void* a, void* b, void* c);
    virtual void* v0x06C(void* a, void* b, void* c);
    virtual void* v0x070(void* a, void* b, void* c);
    virtual void* v0x074(void* a, void* b, void* c);
    virtual void* v0x078(void* a, void* b, void* c);
    virtual void* v0x07C(void* a, void* b, void* c);
    virtual void* v0x080(void* a, void* b, void* c);
    virtual void* v0x084(void* a, void* b, void* c);
    virtual void* v0x088(void* a, void* b, void* c);
    virtual void* v0x08C(void* a, void* b, void* c);
    virtual void* v0x090(void* a, void* b, void* c);
    virtual void* v0x094(void* a, void* b, void* c);
    virtual void* v0x098(void* a, void* b, void* c);
    virtual void* v0x09C(void* a, void* b, void* c);
    virtual void* v0x0A0(void* a, void* b, void* c);
    virtual void* v0x0A4(void* a, void* b, void* c);
    virtual void* v0x0A8(void* a, void* b, void* c);
    virtual void* v0x0AC(void* a, void* b, void* c);
    virtual void* v0x0B0(void* a, void* b, void* c);
    virtual void* v0x0B4(void* a, void* b, void* c);
    virtual void* v0x0B8(void* a, void* b, void* c);
    virtual void* v0x0BC(void* a, void* b, void* c);
    virtual void* v0x0C0(void* a, void* b, void* c);
    virtual void* v0x0C4(void* a, void* b, void* c);
    virtual void* v0x0C8(void* a, void* b, void* c);
    virtual void* v0x0CC(void* a, void* b, void* c);
    virtual void* v0x0D0(void* a, void* b, void* c);
    virtual void* v0x0D4(void* a, void* b, void* c);
    virtual void* v0x0D8(void* a, void* b, void* c);
    virtual void* v0x0DC(void* a, void* b, void* c);
    virtual void* v0x0E0(void* a, void* b, void* c);
    virtual void* v0x0E4(void* a, void* b, void* c);
    virtual void* v0x0E8(void* a, void* b, void* c);
    virtual void* v0x0EC(void* a, void* b, void* c);
    virtual void* v0x0F0(void* a, void* b, void* c);
    virtual void* v0x0F4(void* a, void* b, void* c);
    virtual void* v0x0F8(void* a, void* b, void* c);
    virtual void* v0x0FC(void* a, void* b, void* c);
    virtual void* v0x100(void* a, void* b, void* c);
    virtual void* v0x104(void* a, void* b, void* c);
    virtual void* v0x108(void* a, void* b, void* c);
    virtual void* v0x10C(void* a, void* b, void* c);
    virtual void* v0x110(void* a, void* b, void* c);
    virtual void* v0x114(void* a, void* b, void* c);
    virtual void* v0x118(void* a, void* b, void* c);
    virtual void* v0x11C(void* a, void* b, void* c);
    virtual void* v0x120(void* a, void* b, void* c);
    virtual void* v0x124(void* a, void* b, void* c);
    virtual void* v0x128(void* a, void* b, void* c);
    virtual void* v0x12C(void* a, void* b, void* c);
    virtual void* v0x130(void* a, void* b, void* c);
    virtual void* v0x134(void* a, void* b, void* c);
    virtual void* v0x138(void* a, void* b, void* c);
    virtual void* v0x13C(void* a, void* b, void* c);
};

#endif /* IG_VTABLE_H */
