// Engine unit .text 0x8005528C..0x800552AC: call wrapper.
#include "ig/ig_types.h"

extern "C" void fn_80054D68();

extern "C" void fn_8005528C() {
    fn_80054D68();
}
