//@ reference: fn_1_2353E8
// deleting destructor of a derived class whose base destructor is inlined:
// installs the derived vtable, runs the base destructor, and for a positive
// delete flag hands the object, the word at +4 and the object size (0, an
// empty class) to the deallocation function
#include "rel/twins.h"
extern "C" {
extern char ${s1};
extern char ${s2};
void ${s3}(void* object, void* field, s32 flags);

static inline void ${name}_base(void* self) {
    if (self != 0) {
        *(void**)self = &${s2};
    }
}

void* ${name}(void* self, short flags) {
    if (self != 0) {
        *(void**)self = &${s1};
        ${name}_base(self);
        if (flags > 0) {
            ${s3}(self, *(void**)((char*)self + 4), 0);
        }
    }
    return self;
}
}
