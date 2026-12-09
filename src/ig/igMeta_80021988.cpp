// Engine unit .text 0x80021988..0x80021A08: largest element value of a list
// (1 function). Retail name unknown; it keeps its fn_ symbol.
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
#define V(n) virtual int v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21)
#undef V
    virtual int value();
};

extern "C" int fn_80021988(Owner* self) {
    int max = 0;
    for (int i = 0; i < self->list->count; i++) {
        int v = ((Element*)self->list->data[i])->value();
        if (v > max)
            max = v;
    }
    return max;
}
