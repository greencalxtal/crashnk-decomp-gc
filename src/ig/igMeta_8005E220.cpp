// Engine unit .text 0x8005E220..0x8005E2AC: varargs forwarder.
#include "ig/ig_types.h"

extern "C" void fn_8005E2AC();

extern "C" void fn_8005E220(...) {
    fn_8005E2AC();
}
