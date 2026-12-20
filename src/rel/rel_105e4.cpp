// REL unit .text 0x105E4..0x106EC: four functions of the boot/track-loading
// shell. fn_1_105E4 copies a word of the global state behind lbl_1_bss_56B98
// into lbl_1_bss_49D5C, calls three virtual slots of the object at +0xC, sets
// the table float through fn_1_106EC, makes four helper calls and ends with one
// more virtual slot. fn_1_106B0 and fn_1_106C8 handle the -1 sentinels at
// +0x14/+0x18. fn_1_106D8 stores a byte into the global state.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef int s32;
typedef signed char s8;
typedef float f32;

extern "C" {
// Retail helpers of the REL (same names, same argument registers).
void fn_1_ADE3C(void* p);
void fn_1_106EC(void* self, u32 index, f32 value);
void fn_1_206458(void);
void fn_1_1FBA64(void);
void fn_1_2017F4(void);
void fn_1_1FA4D8(void);

// Global state pointer and the word it feeds.
extern void* lbl_1_bss_56B98;
extern s32 lbl_1_bss_49D5C;
}

// Object at +0xC of arg0: a C++ class whose virtual slots sit at the retail
// offsets (0x80, 0xE0, 0xE4, 0xF0); the dummies fill the table before them.
struct Obj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void m80();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void mE0(u32 a);
    virtual void mE4(u32 a);
    virtual void v56();
    virtual void v57();
    virtual void mF0(u32 a);
};

// Object of arg0 (fn_1_105E4, fn_1_106B0, fn_1_106C8).
struct Owner {
    char pad00[0x8];
    void* f08;                      // handed to fn_1_ADE3C
    Obj* f0C;                       // object with a vtable
    s32 f10;
    s32 f14;                        // sentinel, set to -1 by fn_1_106C8
    s32 f18;                        // sentinel, -1 by fn_1_106C8
};

// Global state behind lbl_1_bss_56B98.
struct Globals {
    char pad00[0x68];
    s8 f68;                         // written by fn_1_106D8
    char pad69[0x70 - 0x69];
    s32 f70;                        // copied to lbl_1_bss_49D5C
};

extern "C" void fn_1_105E4(Owner* self) {
    fn_1_ADE3C(self->f08);
    lbl_1_bss_49D5C = ((Globals*)lbl_1_bss_56B98)->f70;
    self->f0C->mF0(0);
    self->f0C->mE4(0);
    self->f0C->mE0(0);
    fn_1_106EC(self, 0, 1.0f);
    fn_1_206458();
    fn_1_1FBA64();
    fn_1_2017F4();
    fn_1_1FA4D8();
    self->f0C->m80();
}

extern "C" void fn_1_106B0(Owner* self) {
    if (self->f18 == -1) {
        self->f18 = 0;
    }
}

extern "C" void fn_1_106C8(Owner* self) {
    self->f18 = -1;
    self->f14 = -1;
}

// Retail takes the byte in r4; r3 is overwritten by the lis before any read,
// so the first parameter is a placeholder.
extern "C" void fn_1_106D8(void* unused, s8 value) {
    ((Globals*)lbl_1_bss_56B98)->f68 = value;
}
