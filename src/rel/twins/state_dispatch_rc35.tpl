//@ reference: fn_1_153C68
// state dispatch of a handle object: reads a state through a virtual call,
// releases the pending object when the handle has one, then for states 3 and 2
// allocates a 16-byte reference object through the context allocator, fills it
// (owner, vtable chain, target, refcount) and installs it on the context sink;
// state 3 installs refcount 35 and returns 35, state 2 refcount 36; -1 clears
// the sink (3 more copies).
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
            o[3] = (void*)35;
            o[1] = ${s2};
            o[1] = ${s3};
        }
        ctx->f8->f10 = o;
        return 35;
    }
    if (state == 2) {
        TwinStateAllocator* a = ctx->f0;
        TwinStateSink* s = ctx->f8;
        void** o = (void**)a->alloc(0x10);
        if (o != 0) {
            o[0] = a;
            o[1] = ${s1};
            o[2] = s;
            o[3] = (void*)36;
            o[1] = ${s2};
            o[1] = ${s4};
        }
        ctx->f8->f10 = o;
        return 36;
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
