// REL unit .text 0x5CC..0x760 (inside auto/tu_0005cc): a small holder's init
// and the destructor chain that tears down the front-end, the scene manager
// and three embedded handle objects.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_48BC0;
extern char lbl_1_data_554[];  // "cdrom0:\\NETGUI\\NTGUIDVD.ELF;1"
extern char lbl_1_data_574[];  // "Frontend NetConfig"
extern char lbl_1_data_BB0[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_C10[];
void* fn_1_14496C(void);
void fn_1_FE58(void*, int);
void fn_1_432C(void*);
void fn_1_138BA0(void*, int);
void fn_1_138AF0(void*, int);
void fn_1_138A4C(void*, int);
void fn_80006E00(void*);
}

extern "C" void fn_1_5CC(char* self) {
    *(int*)(self + 0) = -1;
    *(int*)(self + 4) = 0;
    *(int*)(self + 0xC) = 0;
    *(int*)(self + 8) = 0;
}

// first word is data, the vtable pointer sits at +4
struct NetIface {
    int unk0;
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14(const char* path, const char* title);
};
struct VObj {
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(void* p);
};

extern "C" char* fn_1_5E8(char* self, short mode) {
    if (self != 0) {
        switch (*(int*)(self + 0xA64)) {
        case 3:
            ((NetIface*)fn_1_14496C())->v14(
                lbl_1_data_554, lbl_1_data_574);
        }
        ((NetIface*)fn_1_14496C())->v8();
        if (lbl_1_bss_4604 != 0) {
            VObj* obj = *(VObj**)lbl_1_bss_4604;
            fn_1_FE58(lbl_1_bss_4604, -1);
            obj->v2C(lbl_1_bss_4604);
            lbl_1_bss_4604 = 0;
        }
        fn_1_432C(self);
        if (lbl_1_bss_48BC0 != 0) {
            VObj* obj = *(VObj**)lbl_1_bss_48BC0;
            obj->v2C(lbl_1_bss_48BC0);
            lbl_1_bss_48BC0 = 0;
        }
        if (self + 0x98 != 0) {
            *(char**)(self + 0x98) = lbl_1_data_BB0;
            if (self + 0x98 != 0) {
                *(char**)(self + 0x98) = lbl_1_data_BE0;
                if (self + 0x98 != 0)
                    *(char**)(self + 0x98) = lbl_1_data_C10;
            }
        }
        fn_1_138BA0(self + 0x8C, -1);
        fn_1_138AF0(self + 0x88, -1);
        fn_1_138A4C(self + 0x84, -1);
        if (mode > 0)
            fn_80006E00(self);
    }
    return self;
}
