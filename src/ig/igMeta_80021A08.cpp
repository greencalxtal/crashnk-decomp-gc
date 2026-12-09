// Engine unit .text 0x80021A08..0x80021CC0: element visitor loops over the list at
// self+0x34, calling one virtual method of each element (6 functions).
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

class Vt64_fn_80021A08 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22)
#undef V
    virtual void target(void* a);
};

extern "C" void fn_80021A08(void* self, void* a) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        ((Vt64_fn_80021A08*)((Owner*)self)->list->data[i])->target(a);
}

class Vt6C_fn_80021A7C {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24)
#undef V
    virtual void target(void* a);
};

extern "C" void fn_80021A7C(void* self, void* a) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        ((Vt6C_fn_80021A7C*)((Owner*)self)->list->data[i])->target(a);
}

class Vt70_fn_80021AF0 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25)
#undef V
    virtual void target(void* a);
};

extern "C" void fn_80021AF0(void* self, void* a) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        ((Vt70_fn_80021AF0*)((Owner*)self)->list->data[i])->target(a);
}

class Vt74_fn_80021B64 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26)
#undef V
    virtual void target(void* a);
};

extern "C" void fn_80021B64(void* self, void* a) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        ((Vt74_fn_80021B64*)((Owner*)self)->list->data[i])->target(a);
}

class Vt78_fn_80021BD8 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27)
#undef V
    virtual void target(void* a);
};

extern "C" void fn_80021BD8(void* self, void* a) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        ((Vt78_fn_80021BD8*)((Owner*)self)->list->data[i])->target(a);
}

class Vt7C_fn_80021C4C {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28)
#undef V
    virtual void target(void* a);
};

extern "C" void fn_80021C4C(void* self, void* a) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        ((Vt7C_fn_80021C4C*)((Owner*)self)->list->data[i])->target(a);
}
