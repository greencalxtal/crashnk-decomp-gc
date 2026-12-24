// ig unit .text 0x80146A34-0x80146AD8
#include "ig/ig_event_dispatch.h"

struct IgFallback {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58();
    virtual void v5C();
};

extern "C" void fn_80146A34(IgDispatcher* self, IgFallback* fallback) {
    bool handled = false;
    int count = self->receivers->list->count;
    for (int i = 0; i < count; i++) {
        handled = self->receivers->list->data[i]->v7C();
        if (handled)
            break;
    }
    if (!handled)
        fallback->v5C();
}
