// ig unit .text 0x80116154-0x80116178
// fn_80116154 takes a counted reference to the object at holder +0x10.

#include "ig/ig_object.h"

struct Holder10 {
    igU8 _00[0x10];
    igObject* object;
};

extern "C" void fn_80116154(igObject** out, Holder10* holder) {
    *out = holder->object;
    if (*out != 0)
        (*out)->addRef();
}
