#ifndef MAIN_TWINS_H
#define MAIN_TWINS_H

// Types shared by the DOL twin templates (src/ig/twins/*.tpl). They describe
// only what the retail instructions show (offsets and slots); names are
// placeholders, as in the units the templates come from. Keeping them local
// (instead of including ig/ig_twins.h) avoids clashing with the engine
// headers' declarations of the same helpers.

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned short u16;

// A meta object slot: only the "registered" flag at +0x24 is read.
struct TwinMetaObject {
    unsigned char _00[0x24];
    u32 _24;
};

// The engine class table (lbl_802335F0): registered class count at +0xC.
struct TwinClassTable {
    unsigned char _00[0xC];
    s32 count;
};

// An object whose class index is a short at +0x12.
struct TwinSingletonObject {
    unsigned char _00[0x12];
    u16 _12;
};

#endif
