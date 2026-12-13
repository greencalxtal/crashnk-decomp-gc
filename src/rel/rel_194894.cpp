// REL unit .text 0x194894..0x194E98 (fn_1_194894): adds 7 named
// entries to the container at arg0. Each block: fn_8004E1C0(), creates an
// object (fn_8001F358, fn_800ADCB4, fn_800AEF70, fn_8003A230), resolves its string name from lbl_1_data_20160
// through the lazily built lbl_802333A8 handle (fn_800468DC), assigns it
// through fn_80054CEC, stores the id, finalizes through fn_80054E54,
// appends through fn_8005B9F8, and releases the object reference.
// Same shape as rel_189d7c.cpp.
//
// EQUIVALENT: same calls/stores; helper inlining differs in size from
// retail (cf. rel_189d7c in docs/EQUIVALENT.md).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" void fn_8004E1C0();
extern "C" u32 fn_80046988(u32 size);
extern "C" u32 fn_8004679C();
extern "C" char* fn_800468DC(u32 handle, const char* name);
extern "C" void fn_80054CEC(void* obj, void** strPtr);
extern "C" void fn_80054E54(void* obj);
extern "C" void fn_8005B9F8(void* cont, void* item);
extern "C" void* fn_8001F358();
extern "C" void* fn_800ADCB4();
extern "C" void* fn_800AEF70();
extern "C" void* fn_8003A230();

extern u32 lbl_802333A8;
extern u8 lbl_1_data_20160[];

struct Rt {
    void** vt;
    u32 rc;
    s32 f08;
};

struct StrLocal {
    char* p;
    void release() {
        if (p != 0) {
            char* h = p - 8;
            u32 n = *(u32*)(p - 4) - 1;
            *(u32*)(h + 4) = n;
            if (n == 0)
                fn_8006BD54(*(void**)h, (void*)h);
        }
    }
};

static inline void addEntry(void* arg0, Rt* obj, const char* name, s32 id) {
    char* str = 0;
    if (name != 0) {
        if (lbl_802333A8 == 0) {
            u32 v = fn_80046988(0x10);
            if (v != 0) {
                v = fn_8004679C();
            }
            lbl_802333A8 = v;
        }
        str = fn_800468DC(lbl_802333A8, name);
    }
    StrLocal local;
    local.p = str;
    fn_80054CEC(obj, (void**)&local);
    local.release();
    obj->f08 = id;
    fn_80054E54(obj);
    fn_8005B9F8(arg0, obj);
    if (obj != 0) {
        obj->rc = obj->rc - 1;
        if ((obj->rc & 0x7FFFFF) == 0) {
            fn_800590E4(obj);
        }
    }
}

extern "C" void fn_1_194894(void* arg0) {
    fn_8004E1C0();
    addEntry(arg0, (Rt*)fn_8001F358(), (const char*)lbl_1_data_20160 + 0xCF4, 0);
    fn_8004E1C0();
    addEntry(arg0, (Rt*)fn_800ADCB4(), (const char*)lbl_1_data_20160 + 0x21C, 4);
    fn_8004E1C0();
    addEntry(arg0, (Rt*)fn_800AEF70(), (const char*)lbl_1_data_20160 + 0x230, 0x10);
    fn_8004E1C0();
    addEntry(arg0, (Rt*)fn_800ADCB4(), (const char*)lbl_1_data_20160 + 0x228, 0x20);
    fn_8004E1C0();
    addEntry(arg0, (Rt*)fn_8003A230(), (const char*)lbl_1_data_20160 + 0xD00, 0x2C);
    fn_8004E1C0();
    addEntry(arg0, (Rt*)fn_800ADCB4(), (const char*)lbl_1_data_20160 + 0xD08, 0x30);
    fn_8004E1C0();
    addEntry(arg0, (Rt*)fn_8001F358(), (const char*)lbl_1_data_20160 + 0xD10, 0x3C);
}
