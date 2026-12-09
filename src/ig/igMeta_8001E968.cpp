// Engine unit .text 0x8001E968..0x8001E9D8: calls every handler of a list with
// one argument (1 function). Flags: cflags_engine in configure.py (GC/2.7).

struct List {
    char _00[8];
    void** data;
    int count;
};

extern "C" void fn_8001E968(void* self, void* arg) {
    int count = (*(List**)((char*)self + 0x2C))->count;
    for (int i = 0; i < count; i++)
        ((void (*)(void*))(*(List**)((char*)self + 0x2C))->data[i])(arg);
}
