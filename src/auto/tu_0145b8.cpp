// REL unit .text 0x145B8..0x1462C (inside auto/tu_0145b8): dispatches a
// parsed value to the object at self+0xC+index*4. The owner object comes from
// the global at lbl_1_bss_4AD4 through fn_1_13EA0, the value from
// fn_1_150A8(owner, index, arg), and the receiver's virtual slot 0x14 is
// called with it (vtable pointer at +4).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

// The receiver is polymorphic with its vtable pointer at +4 (a 4-byte
// non-virtual base first), and the call passes the complete object.
struct ReceiverHead {
    int field0;  // 0x00
};

struct Receiver : ReceiverHead {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14(void* value);
};

struct Dispatcher {
    u8 pad0[0xC];
    Receiver* entries[1];  // 0x0C
};

extern "C" void* lbl_1_bss_4AD4;
extern "C" void* fn_1_13EA0(void* owner);
extern "C" void* fn_1_150A8(void* owner, int index, int arg);

extern "C" void fn_1_145B8(Dispatcher* self, int index, int arg) {
    void* owner = fn_1_13EA0(lbl_1_bss_4AD4);
    void* value = fn_1_150A8(owner, index, arg);
    self->entries[index]->v14(value);
}
