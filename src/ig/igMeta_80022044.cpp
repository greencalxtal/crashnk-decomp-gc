// Engine unit .text 0x80022044..0x80022314: element visitor loops over the list at
// self+0x34, calling one virtual method of each element (5 functions).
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

class VtA4_80022044 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38)
#undef V
    virtual int target(void*, void*);
};

extern "C" int fn_80022044(void* self, void* a, void* b) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        if (((VtA4_80022044*)((Owner*)self)->list->data[i])->target(a, b) != 0)
            return -1;
    return 0;
}

class VtA8_800220D4 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39)
#undef V
    virtual bool target(void*, void*);
};

extern "C" int fn_800220D4(void* self, void* a, void* b) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        if (!((VtA8_800220D4*)((Owner*)self)->list->data[i])->target(a, b))
            return 0;
    return 1;
}

class VtAC_80022164 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40)
#undef V
    virtual bool target(void*, void*);
};

extern "C" int fn_80022164(void* self, void* a, void* b) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        if (!((VtAC_80022164*)((Owner*)self)->list->data[i])->target(a, b))
            return 0;
    return 1;
}

class VtB0_800221F4 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41)
#undef V
    virtual bool target(void*, void*);
};

extern "C" int fn_800221F4(void* self, void* a, void* b) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        if (!((VtB0_800221F4*)((Owner*)self)->list->data[i])->target(a, b))
            return 0;
    return 1;
}

class VtB4_80022284 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41) V(42)
#undef V
    virtual bool target(void*, void*);
};

extern "C" int fn_80022284(void* self, void* a, void* b) {
    for (int i = 0; i < ((Owner*)self)->list->count; i++)
        if (!((VtB4_80022284*)((Owner*)self)->list->data[i])->target(a, b))
            return 0;
    return 1;
}
