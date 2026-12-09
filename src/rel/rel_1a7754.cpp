// REL unit .text 0x1A7754..0x1A782C (GUI singleton helpers, from tu_1a4574).
//
// One predicate on a global singleton's state, and one teardown that releases
// a vtable-owned object and clears its global.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct State {
    virtual void v00();             // 0x00
    virtual void v01();             // 0x04
    virtual void v02();             // 0x08
    virtual void v03();             // 0x0C
    virtual void v04();             // 0x10
    virtual void v05();             // 0x14
    virtual s32 state();            // 0x20
};

struct VObject {
    virtual void v00();             // 0x00
    virtual void v01();             // 0x04
    virtual void v02();             // 0x08
    virtual void v03();             // 0x0C
    virtual void v04();             // 0x10
    virtual void v05();             // 0x14
    virtual void v06();             // 0x18
    virtual void v07();             // 0x1C
    virtual void v08();             // 0x20
    virtual void release(void* owner); // 0x2C
};

extern State* lbl_1_bss_65944;
extern VObject* lbl_1_bss_4FD8C;

extern "C" {
void fn_1_1CA3D4(void* self, int flags);

bool fn_1_1A7754() {
    State* state = lbl_1_bss_65944;
    if (state == 0) {
        return false;
    }
    s32 value = state->state();
    if (value == 1 || value == 2 || value == 3) {
        return true;
    }
    return false;
}

void fn_1_1A77BC() {
    VObject* owner = lbl_1_bss_4FD8C;
    if (owner != 0) {
        VObject* object = *(VObject**)owner;
        fn_1_1CA3D4(owner, -1);
        object->release(lbl_1_bss_4FD8C);
        lbl_1_bss_4FD8C = 0;
    }
}
}
