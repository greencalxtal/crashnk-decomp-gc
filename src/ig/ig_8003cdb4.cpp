// Engine unit .text 0x8003CDB4..0x8003CE44: elapsed time of a long timer in seconds.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" double lbl_801E6628[]; /* 1e9: nanoseconds per second */

class LongTimer : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual long long getNanoseconds(); /* +0x80 */
};

extern "C" double fn_8003CDB4(LongTimer* self) {
    long long t = self->getNanoseconds();
    double fraction = (double)(t % 1000000000) / lbl_801E6628[0];
    return (double)(t / 1000000000) + fraction;
}
