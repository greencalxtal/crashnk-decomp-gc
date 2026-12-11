//@ reference: fn_1_6C3DC
// forwards the node's +0x1C member through ${s1}
#include "rel/twins.h"
extern "C" void ${s1}(void*, void*, void*);
extern "C" void ${name}(void* self, void* arg) {
    void* node = *(void**)self;
    ${s1}(*(void**)((char*)node + 0x1C), node, arg);
}
