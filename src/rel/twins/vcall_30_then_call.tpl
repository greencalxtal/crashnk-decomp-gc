//@ reference: fn_1_B79AC
// calls virtual slot +0x30, then ${s1} with the object
#include "rel/twins.h"
extern "C" void ${s1}(void* p);
extern "C" void ${name}(TwinOwnedAction12* p) {
    p->v10();
    ${s1}(p);
}
