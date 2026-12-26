//@ reference: fn_1_23D1B8
// runs ${s1}, then ${s3} with self and the address of ${s2}
#include "rel/twins.h"
extern "C" char ${s2};
extern "C" void ${s1}(void*);
extern "C" void ${s3}(void* self, void* data);
extern "C" void ${name}(void* self) {
    ${s1}(self);
    ${s3}(self, &${s2});
}
