// Engine unit .text 0x8001E8F0..0x8001E968: calls a visitor on every element of
// a list, then releases the owner (1 function). Flags: cflags_engine in
// configure.py (GC/2.7).

struct List {
    char _00[8];
    void** data;
    int count;
};

extern "C" void fn_80046340(void* list, void* item);

extern "C" void fn_8001E8F0(void* self, void (*visitor)(void*)) {
    for (int i = 0; i < (*(List**)((char*)self + 0x18))->count; i++)
        visitor((*(List**)((char*)self + 0x18))->data[i]);
    fn_80046340(*(void**)((char*)self + 0x2C), (void*)visitor);
}
