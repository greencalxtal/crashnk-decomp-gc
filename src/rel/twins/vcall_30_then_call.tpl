//@ reference: fn_1_B79AC
// calls virtual slot +0x30, then ${s1} with the object
#include "rel/twins.h"
extern "C" int ${s1}(void* p);
extern "C" int ${name}(TwinOwnedAction12* p) {
    p->v10();
    return ${s1}(p);
}
