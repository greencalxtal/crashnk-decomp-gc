// Engine unit .text 0x80147C6C..0x80147DD4: three string walkers (retail names
// unknown, they keep their fn_ symbols; 3 functions, 360 bytes). Each one sums a
// per-character advance taken from a virtual of the object (this):
//   fn_80147C6C: signed char string, slot 0x58, returns an int sum.
//   fn_80147CD8: signed char string, slot 0x5C, returns a float sum (starts at 0.0f).
//   fn_80147D58: unsigned 16-bit string, slot 0x5C, returns a float sum (starts at 0.0f).
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Matching: all three functions reproduce the retail bytes (adopt_unit MATCH).
//
// The view classes put the slots at their retail offsets: slot n sits at
// 8 + 4n (see ig/ig_vtable.h), so 20 dummies come first and 0x58 / 0x5C follow.
// The slot 0x5C takes a signed char in igCharAdvanceVt and an int in
// igWideAdvanceVt: the argument type decides the extsb and the instruction order.
// The 0.0f start value is the retail constant lbl_801E7F98 (a rodata float of
// the auto rodata unit), read with the same lis/lfs pair.

#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

extern "C" float lbl_801E7F98;

class igCharAdvanceVt {
public:
    IG_MWCC_VT_HEADER();
    virtual void v0x008();
    virtual void v0x00C();
    virtual void v0x010();
    virtual void v0x014();
    virtual void v0x018();
    virtual void v0x01C();
    virtual void v0x020();
    virtual void v0x024();
    virtual void v0x028();
    virtual void v0x02C();
    virtual void v0x030();
    virtual void v0x034();
    virtual void v0x038();
    virtual void v0x03C();
    virtual void v0x040();
    virtual void v0x044();
    virtual void v0x048();
    virtual void v0x04C();
    virtual void v0x050();
    virtual void v0x054();
    virtual int v0x058(signed char c);
    virtual float v0x05C(signed char c);
};

/* Same object, slot 0x5C taken with an unsigned 16-bit character. */
class igWideAdvanceVt {
public:
    IG_MWCC_VT_HEADER();
    virtual void v0x008();
    virtual void v0x00C();
    virtual void v0x010();
    virtual void v0x014();
    virtual void v0x018();
    virtual void v0x01C();
    virtual void v0x020();
    virtual void v0x024();
    virtual void v0x028();
    virtual void v0x02C();
    virtual void v0x030();
    virtual void v0x034();
    virtual void v0x038();
    virtual void v0x03C();
    virtual void v0x040();
    virtual void v0x044();
    virtual void v0x048();
    virtual void v0x04C();
    virtual void v0x050();
    virtual void v0x054();
    virtual void v0x058();
    virtual float v0x05C(int c);
};

extern "C" int fn_80147C6C(igCharAdvanceVt* self, const char* s) {
    int sum = 0;
    while (*s != 0) {
        sum += self->v0x058((signed char)*s);
        s++;
    }
    return sum;
}

extern "C" float fn_80147CD8(igCharAdvanceVt* self, const char* s) {
    float sum = lbl_801E7F98;
    while (*s != 0) {
        sum += self->v0x05C((signed char)*s);
        s++;
    }
    return sum;
}

extern "C" float fn_80147D58(igWideAdvanceVt* self, const unsigned short* s) {
    float sum = lbl_801E7F98;
    while (*s != 0) {
        sum += self->v0x05C(*s);
        s++;
    }
    return sum;
}
