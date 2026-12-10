//@ reference: fn_1_151450
// deleting destructor of an object whose vtable word sits at +4: resets the
// vtable to the derived one, then to the base one while destroying the members
// at +0xC and +0x10 through their virtual destructors (slot +0xC), and frees
// the object when the flag is positive (6 more copies).
#include "rel/twins.h"
struct ${name}_member {
    void* pad0;
    virtual void v0();
    virtual void destroy();
};
extern void* ${s1}[];
extern void* ${s2}[];
extern "C" void ${s3}(void* ptr);
extern "C" void* ${name}(void* self, short flags) {
    if (self != 0) {
        ((void**)self)[1] = ${s1};
        if (self != 0) {
            ((void**)self)[1] = ${s2};
            ${name}_member* m = *(${name}_member**)((char*)self + 0xC);
            if (m != 0) {
                m->destroy();
            }
            ${name}_member* m2 = *(${name}_member**)((char*)self + 0x10);
            if (m2 != 0) {
                m2->destroy();
            }
        }
        if (flags > 0) {
            ${s3}(self);
        }
    }
    return self;
}
