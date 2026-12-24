// Engine unit .text 0x800BEBC0..0x800BEFBC: texture state toggle and the lookup
// of the pixel conversion function between two formats.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef void (*Convert)();

extern "C" {
void fn_800BF094();
void fn_800BF0F0();
void fn_800BF13C();
void fn_800BF18C();
void fn_800BF1FC();
void fn_800BF280();
void fn_800BF2EC();
void fn_800BF328();
void fn_800BF360();
void fn_800BF394();
void fn_800BF3C8();
void fn_800BF41C();
void fn_800BF458();
void fn_800BF4B0();
void fn_800BF4C4();
void fn_800BF51C();
void fn_800BF55C();
void fn_800BF588();
void fn_800BF5B8();
void fn_800BF5E4();
void fn_800BF624();
void fn_800BF644();
void fn_800BF684();
void fn_800BF6BC();
void fn_800BF6E4();
void fn_800CCD74();
void fn_800CCDC8();
void fn_800CCDF0();
void fn_800CCE18();
}

// Toggles the state at +0x18 between 0x64 and 0x67; 0 for any other state.
extern "C" igS32 fn_800BEBC0(void* self) {
    igU32* state = (igU32*)((char*)self + 0x18);
    igS32 ok = 1;
    if (*state == 0x64)
        *state = 0x67;
    else if (*state == 0x67)
        *state = 0x64;
    else
        ok = 0;
    return ok;
}

// Returns the converter from format `from` to format `to`, 0 if there is none.
extern "C" Convert fn_800BEBFC(void* self, igS32 state, igS32 from, igS32 to) {
    if (state != 0x67)
        return 0;
    switch (from) {
    case 0x10001:
        switch (to) {
        case 0x10000:
            return fn_800CCE18;
        }
        break;
    case 0x10000:
        switch (to) {
        case 0x10001:
            return fn_800CCD74;
        case 7:
            return fn_800BF094;
        case 0x10000:
            return 0;
        }
        break;
    case 8:
        switch (to) {
        case 7:
            return fn_800BF0F0;
        case 8:
            return 0;
        case 12:
            return fn_800BF3C8;
        }
        break;
    case 12:
        switch (to) {
        case 7:
            return fn_800BF4B0;
        case 8:
            return 0;
        }
        break;
    case 10:
        switch (to) {
        case 5:
            return fn_800BF13C;
        case 10:
            return 0;
        }
        break;
    case 9:
        switch (to) {
        case 7:
            return fn_800BF18C;
        case 9:
            return 0;
        case 12:
            return fn_800BF1FC;
        }
        break;
    case 5:
        switch (to) {
        case 7:
            return fn_800BF280;
        case 8:
            return fn_800BF2EC;
        case 12:
            return fn_800BF41C;
        case 10:
        case 22:
            return fn_800BF328;
        }
        break;
    case 7:
        switch (to) {
        case 5:
            return fn_800BF360;
        case 8:
            return fn_800BF394;
        case 9:
            return fn_800BF4C4;
        case 12:
        case 21:
            return fn_800BF458;
        }
        break;
    case 0:
        switch (to) {
        case 1:
            return fn_800CCDF0;
        case 0x10000:
            return fn_800BF6BC;
        }
        break;
    case 1:
        switch (to) {
        case 0:
            return fn_800CCDC8;
        case 1:
            return 0;
        case 0x10000:
            return fn_800BF6E4;
        case 0x10001:
            return fn_800BF684;
        }
        break;
    case 3:
        switch (to) {
        case 7:
            return fn_800BF588;
        case 2:
            return fn_800BF55C;
        case 0x10000:
            return fn_800BF5B8;
        case 0x10001:
            return fn_800BF5E4;
        case 3:
            return 0;
        }
        break;
    case 2:
        switch (to) {
        case 3:
            return fn_800BF51C;
        case 0x10000:
            return fn_800BF624;
        case 0x10001:
            return fn_800BF644;
        }
        break;
    }
    return 0;
}
