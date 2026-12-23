// REL unit .text 0x19A8F4..0x19A9E4 (fn_1_19A8F4): igObject instantiate.
// Allocates 0xA0 bytes through __nw__8igObjectFUlP12igMemoryPool, constructs the
// vtable chain (lbl_8021FB28, lbl_1_data_24584, lbl_1_data_25AD4, lbl_1_data_25D68), reads the word at the meta-driven
// offset (*(void**)lbl_802329D0 + 0x390), then destroys the object through
// the release chain and __dl__8igObjectFPv; returns the word read.
//
// Matching (byte-for-byte).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void* fn_1_19A9E4(void* self, int flag);
void fn_1_19ACC0();
void fn_1_3B9B0();
void fn_1_19ACB4();
void fn_1_19AC40();
extern char lbl_8021FB28;
extern char lbl_1_data_24584;
extern char lbl_1_data_25AD4;
extern char lbl_1_data_25D68;
extern void* lbl_802329D0;
}

struct RefObj {
    void* vt;
    u32 refs;  // 0x04
};

struct Obj {
    void* vt;  // 0x00
    u8 pad4[0x8];
    void* fC;  // 0xC
    void* f10;  // 0x10
    void* f14;  // 0x14
    u8 pad18[0x4];
    void* f1C;  // 0x1C
    u8 pad20[0x10];
    void* f30;  // 0x30
    void* f34;  // 0x34
    u8 pad38[0x30];
    void* f68;  // 0x68
    void* f6C;  // 0x6C
    u8 pad70[0xC];
    void* f7C;  // 0x7C
};

extern "C" void* fn_1_19A8F4() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0xA0, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = &lbl_8021FB28;
        o->fC = 0;
        o->f10 = 0;
        o->f14 = 0;
        o->f1C = 0;
        o->vt = &lbl_1_data_24584;
        o->vt = &lbl_1_data_25AD4;
        o->f30 = 0;
        o->f34 = 0;
        o->f68 = 0;
        fn_80007024((char*)o + 0x6C, (void*)fn_1_19ACC0, (void*)fn_1_3B9B0, 4, 4);
        fn_80007024((char*)o + 0x7C, (void*)fn_1_19ACB4, (void*)fn_1_19AC40, 4, 4);
        o->vt = &lbl_1_data_25D68;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_19A9E4(o, 1);
    return result;
}
