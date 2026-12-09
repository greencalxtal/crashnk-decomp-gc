// Engine unit .text 0x800225A8..0x8002261C: pass an argument to every element
// of a list (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

struct List {
    char _00[8];
    int count;
    char _0C[4];
    void** data;
};

struct Owner {
    char _00[0x34];
    List* list;
};

class Element {
public:
#define V(n) virtual void v##n(void*);
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23)
    V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35)
    V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
#undef V
    virtual void target(void*);
};

extern "C" void fn_800225A8(Owner* self, void* arg) {
    for (int i = 0; i < self->list->count; i++)
        ((Element*)self->list->data[i])->target(arg);
}
