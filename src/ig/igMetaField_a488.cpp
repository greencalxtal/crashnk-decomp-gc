// Engine unit .text 0x8005A488..0x8005A4DC: dispatches on a meta-field type.
#include "ig/ig_types.h"

extern "C" void fn_80059F58();
extern "C" void fn_8005A028();
extern "C" void fn_80059ECC();

extern "C" void fn_8005A488(void* self, void* unused, igS32 type) {
    switch (type) {
    case 1:
        fn_80059F58();
        break;
    case 0:
        fn_8005A028();
        break;
    case 2:
        fn_80059ECC();
        break;
    }
}
