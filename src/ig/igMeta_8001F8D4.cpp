// Engine unit .text 0x8001F8D4..0x8001F90C: counts the empty entries of a list
// (1 function). Flags: cflags_engine in configure.py (GC/2.7).

struct List {
    char _00[8];
    int count;
    char _0C[4];
    void** data;
};

extern "C" int fn_8001F8D4(void* self) {
    List* list = *(List**)((char*)self + 0x10);
    int count = list->count;
    void** data = list->data;
    int empty = 0;
    for (int i = count; i > 0; i--) {
        if (*data == 0)
            empty++;
        data++;
    }
    return empty;
}
