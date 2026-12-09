// Engine unit .text 0x8001F760..0x8001F7BC: grows a list when full and
// dispatches an insert (1 function). Flags: cflags_engine in configure.py
// (GC/2.7).

struct List {
    char _00[8];
    int count;
};

class VirtualTarget {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25)
#undef V
    virtual void insert(void* item);
};

extern "C" void fn_800281F0(List* list, int index, int size);

extern "C" void fn_8001F760(void* self) {
    List* list = *(List**)((char*)self + 0x10);
    int index = *(int*)((char*)self + 0x8);
    if (index >= list->count)
        fn_800281F0(list, index, 4);
    ((VirtualTarget*)self)->insert(*(void**)((char*)self + 0xC));
}
