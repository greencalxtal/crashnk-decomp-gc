// Engine unit .text 0x80023158..0x800231DC: find the first list element whose
// name test succeeds (1 function). Retail name unknown; it keeps its fn_
// symbol. Flags: cflags_engine in configure.py (GC/2.7).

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

extern "C" unsigned char fn_8005A5AC(void* item, void* name);

extern "C" void* fn_80023158(Owner* self, void* name) {
    for (int i = 0; i < self->list->count; i++) {
        if (fn_8005A5AC(self->list->data[i], name))
            return self->list->data[i];
    }
    return 0;
}
