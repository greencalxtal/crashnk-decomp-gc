// Engine unit .text 0x8001F9FC..0x8001FA4C: safe element accessor
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// The three range/pointer checks share one return-0 block (written as a
// single short-circuit condition); the returned element must not have a null
// predecessor unless it is the first one.

struct List {
    char _00[8];
    int count;
    char _0C[4];
    void** data;
};

struct Owner {
    char _00[0x10];
    List* list;
};

extern "C" void* fn_8001F9FC(Owner* self, int index) {
    if (index < 0 || index >= self->list->count || self->list->data == 0)
        return 0;
    void** e = self->list->data + index;
    if (index <= 0)
        return e;
    if (e[-1] == 0)
        return e;
    return 0;
}
