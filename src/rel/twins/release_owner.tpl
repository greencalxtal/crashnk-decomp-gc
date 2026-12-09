//@ reference: fn_1_1DAA48
// releases an owner object: its child, its item array, then the object itself
// when the flag asks for it
#include "rel/twins.h"
extern "C" void ${s1}(void* self);
extern "C" void ${s2}(void* p);
extern "C" void ${s3}(void* p);
extern "C" void* ${name}(void* self, short flags) {
    if (self != 0) {
        ${s1}((Owner*)self);
        if (((Owner*)self)->items != 0) ${s2}(((Owner*)self)->items);
        if (flags > 0) ${s3}(self);
    }
    return self;
}
