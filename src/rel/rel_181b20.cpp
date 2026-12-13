// REL unit .text 0x181B20..0x181B80 (fn_1_181B20): element accessor.
// The object holds a container pointer at +8 (count at its +8, items
// pointer at its +0x10) and an index at +0x10. returns the element's vtable slot result (64-bit), or 0 when out of range/null.
//
// EQUIVALENT: same calls, slot offsets and element load; GC/2.7 colours
// the index/count registers differently in the bounds check (and picks
// the shorter branch layout for the void form).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Container {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
};

struct Obj {
    u8 pad00[8];
    Container* cont;  // +0x08
    u8 pad0C[4];
    s32 index;        // +0x10
};

struct Elem {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual long long slot74();
};

extern "C" long long fn_1_181B20(Obj* obj) {
    Container* cont = obj->cont;
    s32 idx = obj->index;
    void* elem;
    if (idx >= cont->count || (elem = cont->items[idx]) == 0) {
        return 0;
    }
    return ((Elem*)elem)->slot74();
}
