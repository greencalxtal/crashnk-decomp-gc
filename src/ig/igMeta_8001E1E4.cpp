// Engine unit .text 0x8001E1E4..0x8001E258: release a slice of a list
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

struct Container {
    char _00[8];
    void** data;
};

struct Owner {
    char _00[0x28];
    Container* list;
};

extern "C" void fn_8004B0A8(void* p);

extern "C" void fn_8001E1E4(Owner* self, int start, int end) {
    for (int i = start; i < end; i++) {
        void* e = self->list->data[i];
        if (*(void**)((char*)e + 0x20))
            fn_8004B0A8(*(void**)((char*)e + 0x20));
        fn_8004B0A8(e);
    }
}
