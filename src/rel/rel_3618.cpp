// REL unit .text 0x3618..0x384C (carved from auto/tu_003618).
//
// Boot frame step: installs the reset callback, and unless the reset flag is
// already set, polls four sub-objects for a pending step, services the boot
// singletons and runs a 30-frame fade-out loop with a 15 ms delay per frame.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_003618.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

// Engine object: vptr at +0, virtual slot n at 8 + 4n.
struct VObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(int v);    // 0x28
    virtual void v9();
    virtual float v10(int v);  // 0x30
    u8 field4;                 // 0x34
};

// Object whose vptr sits at +4: a class with a non-polymorphic base.
struct Base0 {
    u32 field;
};

struct VObj2 : Base0 {
    virtual void w0();
    virtual void w1();
    virtual void w2(void* arg);  // 0x10
};

struct Inner {
    u8 pad[0x1C];
    float value;  // 0x1C
};

struct Holder {
    u8 pad[8];
    Inner* inner;  // 0x08
};

extern "C" {
extern void* lbl_1_bss_7178;
extern u8* lbl_1_bss_734;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_950;
extern void* lbl_1_bss_4604;
extern u32 lbl_1_data_AE4;
extern const float lbl_1_rodata_8;
extern const float lbl_1_rodata_C;

void fn_1_384C();
void OSSetResetCallback(void (*callback)());
s32 fn_80180584();
u8 fn_1_45734();
void fn_1_6CD0(void* obj);
void fn_1_103B9C(void* obj);
VObj* fn_1_208DC(void* obj, s32 index);
void fn_1_209B8(void* obj);
u8 fn_1_67F0(void* obj);
void fn_1_AD22C(void* obj);
void fn_1_121E4(void* obj, int v);
void fn_1_138D9C(int v);
VObj2* fn_1_14496C();

void fn_1_3618() {
    s32 i;
    Holder* holder;
    OSSetResetCallback(fn_1_384C);
    if (fn_80180584() == 0) {
        void* list = lbl_1_bss_7178;
        if (list != 0) {
            const float zero = lbl_1_rodata_8;
            for (i = 0; i < 4; i++) {
                if (fn_1_208DC(list, i)->v10(0x22) > zero) {
                    *lbl_1_bss_734 = 1;
                    break;
                }
            }
        }
        if (*lbl_1_bss_734 != 0 && fn_1_45734() == 0) {
            if (lbl_1_bss_E78 != 0)
                fn_1_6CD0(lbl_1_bss_E78);
            if (lbl_1_bss_43CDC != 0)
                fn_1_103B9C(lbl_1_bss_43CDC);
            if (list != 0) {
                u8 zero = 0;
                for (i = 0; i < 4; i++) {
                    fn_1_208DC(list, i)->v8(0);
                    fn_1_208DC(list, i)->field4 = zero;
                }
                fn_1_209B8(list);
            }
            for (s32 frame = 0x1E; frame > 0; frame--) {
                if (lbl_1_bss_950 != 0)
                    fn_1_67F0(lbl_1_bss_950);
                holder = (Holder*)lbl_1_bss_4604;
                if (holder != 0) {
                    float f = (float)frame;
                    holder->inner->value = f / lbl_1_rodata_C;
                    fn_1_AD22C(holder->inner);
                    fn_1_121E4(holder, 1);
                }
                fn_1_138D9C(0xF);
            }
            while (lbl_1_bss_950 != 0 && fn_1_67F0(lbl_1_bss_950) == 0)
                fn_1_138D9C(0xF);
            fn_1_14496C()->w2(&lbl_1_data_AE4);
        }
    }
}
}
