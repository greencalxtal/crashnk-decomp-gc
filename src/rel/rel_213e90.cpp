// REL unit .text 0x213E90..0x213FE0: clones `source` in its own pool and
// returns the clone, or null when there is no clone or its slot +0x5C fails.
//
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

#include "ig/ig_object.h"

class Clone : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual bool v5C();
};

extern "C" {
void* fn_8005A8B4(void* object);
igRef<Clone> fn_8005A8D8(void* source, void* pool, int arg);

igRef<Clone> fn_1_213E90(void* source) {
    igRef<Clone> clone(fn_8005A8D8(source, fn_8005A8B4(source), 0));
    if (clone._p == 0 || !clone._p->v5C())
        return igRef<Clone>(0);
    return clone;
}
}
