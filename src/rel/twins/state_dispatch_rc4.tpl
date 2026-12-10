//@ reference: fn_1_1533E8
// state dispatch of a handle object: reads a state through a virtual call,
// releases the pending object when the handle has one, then for states 3 and 2
// allocates a 16-byte reference object through the context allocator, fills it
// (owner, vtable chain, target, refcount) and installs it on the context sink;
// state 3 installs refcount 4 and returns 4, state 2 refcount 1; -1 clears the
// sink (3 more copies).
#include "rel/twins.h"
extern "C" void* ${s1}[];
extern "C" void* ${s2}[];
extern "C" void* ${s3}[];
extern "C" void* ${s4}[];
extern "C" int ${name}(TwinStateCtx* ctx) {
    u32 state;
    TwinStateHandle* h = ctx->f10;
    state = h->fC->get();
    if (h->f10 != 0) {
        h->fC->release();
        h->fC = h->f10;
        h->f10 = 0;
    }
    if (state == 3) {
        TwinStateAllocator* a = ctx->f0;
        TwinStateSink* s = ctx->f8;
        void** o = (void**)a->alloc(0x10);
        if (o != 0) {
            o[0] = a;
            o[1] = ${s1};
            o[2] = s;
            o[3] = (void*)4;
            o[1] = ${s2};
            o[1] = ${s3};
        }
        ctx->f8->f10 = o;
        return 4;
    }
    if (state == 2) {
        TwinStateAllocator* a = ctx->f0;
        TwinStateSink* s = ctx->f8;
        void** o = (void**)a->alloc(0x10);
        if (o != 0) {
            o[0] = a;
            o[1] = ${s1};
            o[2] = s;
            o[3] = (void*)1;
            o[1] = ${s2};
            o[1] = ${s4};
        }
        ctx->f8->f10 = o;
        return 1;
    }
    if (state == 0xFFFFFFFFu) {
        ctx->f8->f10 = 0;
        return -1;
    }
    if (state == 0xFFFFFFFFu) {
        ctx->f8->f10 = 0;
        return -1;
    }
    return state;
}
