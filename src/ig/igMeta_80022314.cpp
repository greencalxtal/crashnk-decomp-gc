// Engine unit .text 0x80022314..0x80022394: element visitor loops over the list at
// self+0x34, calling one virtual method of each element (1 functions).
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

class VtB8_80022314 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43)
#undef V
    virtual int target(void*);
};

extern "C" int fn_80022314(void* self, void* a) {
    int total = 0;
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        total += ((VtB8_80022314*)((Owner*)self)->list->data[i])->target(a);
    return total;
}
