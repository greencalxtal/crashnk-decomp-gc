// REL unit .text 0xC50FC..0xC5170 (from tu_0c50fc): script-event handler of
// the evt_static shape (src/rel/evt_handlers_a.cpp) with event id 0x80 and
// fn_1_C51C4 as the apply function.
//
// EvtObject is a stub type: only the vtable layout fact
//     vtable[7] (offset +0x1C) = "doEvent"
// is verified from retail (five declared virtuals land doEvent at +0x1C
// because CodeWarrior prepends two destructor slots).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

struct EvtObject {
    virtual s32 v0();
    virtual s32 v1();
    virtual s32 v2();
    virtual s32 v3();
    virtual s32 v4();
    virtual s32 doEvent(s32 state);   // vtable +0x1C
};

extern "C" s32 fn_1_C51C4(s32 ret, EvtObject* e, s32 x, s32 a, s32 b);

extern "C" s32 fn_1_C50FC(EvtObject* e, s32 x, s32 a, s32 b) {
    s32 ret = e->doEvent(128);
    if (ret != 0) {
        ret = fn_1_C51C4(ret, e, x, a, b);
    }
    return ret;
}
