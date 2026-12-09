// REL unit .text 0x1DD040..0x1DD080 (VV rendering: small predicate).
//
// The rest of the original TU stays in auto units. Only the immediates are
// verified from retail: the function returns whether its argument is one of
// three accepted values.

typedef signed long s32;

extern "C" {
bool fn_1_1DD040(s32 x) {
    return x == 2 || x == 3 || x == 0xE;
}
}
