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

class igObjectVt {
public:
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
};

#endif /* IG_VTABLE_H */
