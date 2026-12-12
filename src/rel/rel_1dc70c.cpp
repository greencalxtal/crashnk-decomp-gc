// REL unit .text 0x1DC70C..0x1DC7FC: fn_1_1DC70C forwards its argument to
// virtual slot 0xB8 of the object fn_1_1DB4F0 returns for the +0x64 member
// of the object at lbl_1_bss_730; fn_1_1DC76C walks slot 0x50 until it
// returns null, feeding each slot 0x54 result to fn_8011318C, then releases
// the handle and returns 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" void fn_800590E4(void* p);

// Virtual slot 0xB8 (index 44) is the only slot used.
struct ObjB8 {
    virtual void* v0();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* slotB8(void* arg);
};

struct Holder {
    u8 pad00[0x64];
    void* at64;  // 0x64
};

// Counted handle walked by fn_1_1DC76C: slots 0x50 (index 18) and 0x54 (19).
struct Rt {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int slot50();
    virtual void* slot54(int arg);
    u32 rc;  // 0x4, after the vptr
};

extern "C" {
ObjB8* fn_1_1DB4F0(void* p);
void fn_8011318C(void* a, Rt* self);
extern Holder* lbl_1_bss_730;

ObjB8* fn_1_1DC70C(void* self) {
    ObjB8* obj = fn_1_1DB4F0(lbl_1_bss_730->at64);
    obj->slotB8(self);
    return obj;
}

int fn_1_1DC76C(Rt* self) {
    if (self != 0) {
        while (self->slot50() != 0) {
            void* s = self->slot54(0);
            fn_8011318C(s, self);
        }
        self->rc = self->rc - 1;
        if ((self->rc & 0x7FFFFF) == 0)
            fn_800590E4(self);
    }
    return 1;
}
}
