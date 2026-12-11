// REL unit .text 0x165FF0..0x166044: calls virtual slot 0x78 of the object,
// then slot 0xD0 with 0x13, and returns 0. 4 identical copies
// (src/rel/twins/vcall78_then_vcall_d0_13.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct TwinBase165ff0 {
    void* f0;                   // 0x00, the vptr follows it
};

struct TwinVcall78D0 : TwinBase165ff0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void f78();         // vtable 0x78
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49();
    virtual void fD0(int);      // vtable 0xD0
};

extern "C" int fn_1_165FF0(TwinVcall78D0* self) {
    self->f78();
    self->fD0(0x13);
    return 0;
}
