// Engine unit .text 0x80021D3C..0x80021EB0: element visitor loops over the list at
// self+0x34, calling one virtual method of each element (3 functions).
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

class Vt88_fn_80021D3C {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31)
#undef V
    virtual void target(void* a, void* b);
};

extern "C" void fn_80021D3C(void* self, void* a, void* b) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        ((Vt88_fn_80021D3C*)((Owner*)self)->list->data[i])->target(a, b);
}

class Vt90_fn_80021DB8 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33)
#undef V
    virtual void target(void* a, void* b);
};

extern "C" void fn_80021DB8(void* self, void* a, void* b) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        ((Vt90_fn_80021DB8*)((Owner*)self)->list->data[i])->target(a, b);
}

class Vt94_fn_80021E34 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34)
#undef V
    virtual void target(void* a, void* b);
};

extern "C" void fn_80021E34(void* self, void* a, void* b) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        ((Vt94_fn_80021E34*)((Owner*)self)->list->data[i])->target(a, b);
}
