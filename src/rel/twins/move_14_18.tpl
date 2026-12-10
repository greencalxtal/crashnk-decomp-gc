//@ reference: fn_1_77C70
// copies the word at +0x18 to +0x14
#include "rel/twins.h"
extern "C" void ${name}(TwinMove14_18* s) {
    s->f14 = s->f18;
}
