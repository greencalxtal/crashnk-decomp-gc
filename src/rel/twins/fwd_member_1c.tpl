//@ reference: fn_1_6C3DC
// forwards (self->[0]->[0x1C], self->[0], arg) to ${s1} (1 more copy).
#include "rel/twins.h"

extern "C" int ${s1}(void*, void*, void*);

extern "C" int ${name}(void* self, void* arg) {
    void* node = *(void**)self;
    return ${s1}(*(void**)((char*)node + 0x1C), node, arg);
}
