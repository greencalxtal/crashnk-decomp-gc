// REL unit .text 0x760..0x105C: boot step of the engine memory manager
// (fn_1_760, 0x8FC bytes, 53 calls). It builds every boot singleton through
// the allocator handed in by the caller, runs the engine boot steps, then
// tears the singletons down again.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0005cc.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

// Minimal view of an engine object: vptr at +0, slot n at 8 + 4n.
class VObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);  // 0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(void* p);       // 0x2C
};

// The boot manager (arg0): only the members fn_1_760 reads.
struct BootMgr {
    u8 _00[0x54];
    void* _54;   // allocator source (fn_1_136A10)
    u8 _58[4];
    u32 _5C;
    u8 _60[0x1C];
    u32 _7C;
};

// Engine context: the two members fn_1_760 touches.
struct EngineContext {
    u8 _00[0x34];
    void* _34;
};

extern "C" {
extern EngineContext* lbl_802329D0;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_950;
extern void* lbl_1_bss_1E11C;
extern void* lbl_1_bss_B834;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_1E6F0;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_2049C;
extern void* lbl_1_bss_11FC8;
extern void* lbl_1_bss_12464;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_28B0;
extern u32 lbl_1_bss_734;
extern u8 lbl_1_data_588[];

void fn_1_3EF4(void*);
void* fn_1_136A10(void* pool, int zero);
void fn_1_144944(void* alloc, void* a, void* b);
u32 fn_8004B198(int a, int b);
void fn_1_3618(void* mgr);
void* fn_1_6944(void* obj, void* alloc);
void fn_1_6980(void* obj, void* a, void* b);
void fn_1_4030(void* mgr);
void fn_1_1254(void* mgr, void* ctx);
void fn_1_8F94(int v);
void fn_1_F7710(void* table, u32 a, u32 b);
void fn_1_6F94(void* obj);
void fn_1_6D24(void*);
void fn_1_9214();
void* fn_1_FC08(void* obj, void* alloc);
void* fn_1_255CC(void* obj, void* alloc);
void* fn_1_4C14(void* obj, void* alloc);
void* fn_1_7CF90(void* obj, void* alloc);
void* fn_1_38434(void* obj, void* alloc);
void* fn_1_1D469C(void* obj, void* alloc);
void fn_1_3AE2C();
void* fn_1_7D248(void* obj, void* alloc);
void* fn_1_7F068(void* obj, void* alloc);
void* fn_1_9838C(void* obj, void* alloc);
void* fn_1_4C2BC(void* obj, void* alloc);
void* fn_1_4CC20(void* obj, void* alloc);
void* fn_1_20470(void* obj, void* alloc);
void fn_1_20764(void* obj);
void fn_1_4768(void* mgr, int v);
void fn_1_6ABC(void* obj);
void fn_1_3614(void* mgr, void* a, void* b);
void fn_1_2394(void* mgr);
void fn_1_105C(void* mgr);
void fn_1_1C912C();
void fn_1_938C(int v);
void fn_1_3AF34();
void fn_1_4DAC(void* obj, int v);
void fn_1_98488(void* obj, int v);
void fn_1_7F298(void* obj, int v);
void fn_1_4C49C(void* obj, int v);
void fn_1_38770(void* obj, int v);
void fn_1_7CFE0(void* obj, int v);
void fn_1_102530(void* obj, int v);
void fn_1_20610(void* obj, int v);
void fn_1_4CC68(void* obj);
void fn_1_4CC28(void* obj, int v);
void fn_1_2578C(void* obj, int v);
void fn_1_6C4C(void* obj, int v);
void fn_1_1D4708(void* obj, int v);
void fn_8004B2E0(u32 flag);
}

// Build a boot singleton through the allocator when it does not exist yet.
#define BOOT_SINGLETON(lbl, ctor, size) \
    if (lbl == 0) { \
        void* obj = alloc->alloc((u32)(size)); \
        if (obj != 0) \
            obj = ctor(obj, alloc); \
        lbl = obj; \
    }

// Destroy a boot singleton: its allocator is the first word of the object.
#define BOOT_TEARDOWN(lbl, dtor) \
    if (lbl != 0) { \
        VObj* owner = *(VObj**)lbl; \
        dtor(lbl, -1); \
        owner->v9(lbl); \
        lbl = 0; \
    }

extern "C" void fn_1_760(BootMgr* mgr, void* a, void* b) {
    fn_1_3EF4(mgr);
    VObj* alloc = (VObj*)fn_1_136A10(mgr->_54, 0);
    fn_1_144944(alloc, a, b);
    lbl_1_bss_734 = fn_8004B198(1, 1);
    fn_1_3618(mgr);

    BOOT_SINGLETON(lbl_1_bss_E78, fn_1_6944, 0x5DDC);
    fn_1_6980(lbl_1_bss_E78, a, b);
    fn_1_4030(mgr);
    EngineContext* ctx = lbl_802329D0;
    ctx->_34 = (void*)mgr->_7C;
    fn_1_1254(mgr, ctx);
    fn_1_8F94(1);
    fn_1_F7710(lbl_1_data_588, mgr->_5C, mgr->_5C);
    fn_1_6F94(lbl_1_bss_E78);
    while (((u8*)lbl_1_bss_E78)[0x5DC8] != 0)
        fn_1_6D24(lbl_1_bss_E78);
    fn_1_9214();

    BOOT_SINGLETON(lbl_1_bss_4604, fn_1_FC08, 0x40);
    BOOT_SINGLETON(lbl_1_bss_84C0, fn_1_255CC, 0x1C);
    BOOT_SINGLETON(lbl_1_bss_950, fn_1_4C14, 0x38C);
    BOOT_SINGLETON(lbl_1_bss_1E11C, fn_1_7CF90, 0x78);
    BOOT_SINGLETON(lbl_1_bss_B834, fn_1_38434, 0x16C);
    BOOT_SINGLETON(lbl_1_bss_53058, fn_1_1D469C, 8);
    fn_1_3AE2C();
    void* bootObj = lbl_1_bss_28B0;
    BOOT_SINGLETON(lbl_1_bss_1E6F0, fn_1_7D248, 0xB0);
    BOOT_SINGLETON(lbl_1_bss_1ED2C, fn_1_7F068, 0x200);
    BOOT_SINGLETON(lbl_1_bss_2049C, fn_1_9838C, 0x1A70);
    BOOT_SINGLETON(lbl_1_bss_11FC8, fn_1_4C2BC, 0x28);
    BOOT_SINGLETON(lbl_1_bss_12464, fn_1_4CC20, 0x18);
    BOOT_SINGLETON(lbl_1_bss_7178, fn_1_20470, 0x7204);

    fn_1_20764(lbl_1_bss_7178);
    fn_1_4768(mgr, 1);
    fn_1_6ABC(lbl_1_bss_E78);
    fn_1_3614(mgr, a, b);
    fn_1_2394(mgr);
    while (*(s32*)((u8*)bootObj + 0x60) != 1)
        fn_1_105C(mgr);
    fn_1_1C912C();
    fn_1_938C(2);
    fn_1_938C(1);
    fn_1_3AF34();

    BOOT_TEARDOWN(lbl_1_bss_950, fn_1_4DAC);
    BOOT_TEARDOWN(lbl_1_bss_2049C, fn_1_98488);
    BOOT_TEARDOWN(lbl_1_bss_1ED2C, fn_1_7F298);
    if (lbl_1_bss_1E6F0 != 0) {
        VObj* obj = (VObj*)lbl_1_bss_1E6F0;
        VObj* owner = *(VObj**)obj;
        ((void (*)(void*, int))(((void**)*(void**)((char*)obj + 4))[2]))(
            obj, -1);
        owner->v9(lbl_1_bss_1E6F0);
        lbl_1_bss_1E6F0 = 0;
    }
    BOOT_TEARDOWN(lbl_1_bss_11FC8, fn_1_4C49C);
    BOOT_TEARDOWN(lbl_1_bss_B834, fn_1_38770);
    BOOT_TEARDOWN(lbl_1_bss_1E11C, fn_1_7CFE0);
    BOOT_TEARDOWN(lbl_1_bss_43CDC, fn_1_102530);
    BOOT_TEARDOWN(lbl_1_bss_7178, fn_1_20610);
    fn_1_4CC68(lbl_1_bss_12464);
    BOOT_TEARDOWN(lbl_1_bss_12464, fn_1_4CC28);
    BOOT_TEARDOWN(lbl_1_bss_84C0, fn_1_2578C);
    BOOT_TEARDOWN(lbl_1_bss_E78, fn_1_6C4C);
    BOOT_TEARDOWN(lbl_1_bss_53058, fn_1_1D4708);

    fn_8004B2E0(lbl_1_bss_734);
}
