// port/src/main.cpp - engine core bring-up of the PC build (P0).
//
// Runs the init chain one stage at a time and says how far it gets. Every
// function that is not decompiled yet is a generated trap stub (port_stub.h),
// so the first stage that needs one stops there and names it.
//
//   crashnk_port              each stage stops at its first trap, the next
//                             stage still runs (PORT_TRAP=stage)
//   crashnk_port --survey     traps return 0 and the run goes on, listing every
//                             stub a stage needs in call order (PORT_TRAP=continue)
//   crashnk_port --abort      the first trap aborts the process (PORT_TRAP=abort)
//
// Exit status: 0 when every stage passes, 1 when a stage is blocked, 2 on a
// failed self-check.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port_stub.h"
#include "ig/ig_arena.h"

// --- engine entry points (symbols.txt names) ----------------------------------
// Each getMetaObject returns its meta object through a hidden result pointer
// (mwcc ABI: igMetaObject** in the first argument slot), as the IG_GMO_*
// macros of include/ig/ig_twins.h declare it. igMetaObject is forward-declared
// by ig/ig_object.h. The result is the list of classes this call added, null
// for a class that was registered before (retail fn_80057240); the meta object
// itself is in the class's slot.
extern "C" {
extern igMetaObject* lbl_80232948; // igArenaMemoryPool
extern igMetaObject* lbl_80233500; // igMemoryPool
// DOL 0x8001C578: decompiled (src/ig/igMeta_8001C578.cpp). Builds the
// igArenaMemoryPool igMetaObject through fn_80057240 (the generic
// igMetaObject builder, "igMetaObject: " string).
void igArenaMemoryPool_getMetaObject(igMetaObject** out);
// DOL 0x8001CA00: decompiled (src/ig/igMeta_8001CA00.cpp). Builds the engine
// context lbl_802329D0 the first time it runs; fn_1_8 calls it as (3000)
// before the memory subsystem.
void fn_8001CA00(int arg);
// DOL 0x80052638: not decompiled yet (trap stub). Same shape for igMemoryPool,
// the pool base class.
void igMemoryPool_getMetaObject(igMetaObject** out);
// REL .text 0x208: decompiled in src/rel/rel_8.cpp (equivalent). The memory
// subsystem init that fn_1_8 runs before the pool table; it ends by creating
// the global allocator at lbl_1_bss_894 (lbl_1_bss_760 + 0x134) through
// fn_1_3DEC.
void fn_1_208();
// REL .text 0x4030: decompiled in src/rel/rel_4030.cpp. The boot step that
// carries the "initIGMemPools" name (lbl_1_data_CF0); called from the boot
// unit at 0x81C. `self` is a game object whose layout is unknown (it touches
// +0x58..+0x80), so the stage passes a zeroed block: enough to reach the
// first missing callee.
void fn_1_4030(void *self);
}

struct Stage {
    const char *name;
    const char *what;
    void (*run)(void *);
    int self_check; // a failed check is a bug of the port, not a missing function
};

static int g_failed_check;
static size_t g_stage_traps; // stubs hit before the running stage began

static void expect(bool ok, const char *msg)
{
    if (!ok) {
        fprintf(stderr, "port: SELF-CHECK FAILED: %s\n", msg);
        g_failed_check++;
    }
}

// A result check that is skipped when the stage already hit a stub (survey
// mode: a stub returns 0, which says nothing about the real function).
static void expect_result(bool ok, const char *msg)
{
    if (port_trap_calls() == g_stage_traps)
        expect(ok, msg);
}

// 1. The platform layer: layout assumptions and endian helpers of the prelude.
static void stage_platform(void *)
{
#if PORT_ILP32
    expect(sizeof(void *) == 4 && sizeof(long) == 4, "ILP32 layout");
#endif
    unsigned char be[8] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0};
    expect(port_load_be16(be) == 0x1234, "port_load_be16");
    expect(port_load_be32(be) == 0x12345678u, "port_load_be32");
    expect(port_load_be64(be) == 0x123456789ABCDEF0ull, "port_load_be64");
    unsigned char buf[4];
    port_store_bef32(buf, 1.0f);
    expect(buf[0] == 0x3F && buf[1] == 0x80 && buf[2] == 0 && buf[3] == 0, "port_store_bef32 (1.0f = 3F800000)");
    expect(port_load_bef32(buf) == 1.0f, "port_load_bef32");
    extern int __float_epsilon[], __float_max[], __float_min[];
    float eps, mx, mn;
    memcpy(&eps, __float_epsilon, 4);
    memcpy(&mx, __float_max, 4);
    memcpy(&mn, __float_min, 4);
    expect(eps == 1.1920929e-07f && mx == 3.4028235e+38f && mn == 1.17549435e-38f, "MSL float limits provided by the port");
}

// 2. Decompiled engine code that runs today: igArenaMemoryPool::getMemorySize
// (src/ig/igArenaMemoryPool.cpp) on a synthetic block.
static void stage_arena_getMemorySize(void *)
{
    alignas(16) static unsigned char heap[256];
    unsigned char *payload = heap + 32;
    igArenaBlock hdr;
    memset(&hdr, 0, sizeof hdr);
    hdr.size = 0x40;
    hdr.bit = 0;
    memcpy(payload - 4, &hdr, 4);
    igArenaMemoryPool pool;
    memset(&pool, 0, sizeof pool); // _70 = 0: no debug prefix
    igU32 size = pool.getMemorySize(payload);
    expect(size == 0x40, "igArenaMemoryPool::getMemorySize returned 0x40 for a 0x40-byte short-header block");
    printf("      getMemorySize(payload) = 0x%X\n", (unsigned)size);
}

// 3. The engine context: fn_8001CA00 builds the 0x39C-byte igContext that
// lbl_802329D0 names (fn_1_8 calls it with 3000 early in the boot). The meta
// registry reads it, so it runs before stages 4-5.
static void stage_engine_context(void *)
{
    fn_8001CA00(3000);
    expect_result(lbl_802329D0 != nullptr, "fn_8001CA00 created the engine context lbl_802329D0");
}

// 4. igMetaObject registry: the first class meta object the engine builds.
// Real decompiled code (igMeta_8001C578.cpp) from here on.
static void stage_meta_registry(void *)
{
    igMetaObject *added = nullptr;
    igArenaMemoryPool_getMetaObject(&added);
    printf("      igArenaMemoryPool meta object = %p\n", (void *)lbl_80232948);
    expect_result(lbl_80232948 != nullptr, "igArenaMemoryPool_getMetaObject registered the class");
}

// 5. igMemory pools: the pool base class meta object.
static void stage_memory_pool_meta(void *)
{
    igMetaObject *added = nullptr;
    igMemoryPool_getMetaObject(&added);
    printf("      igMemoryPool meta object = %p\n", (void *)lbl_80233500);
    expect_result(lbl_80233500 != nullptr, "igMemoryPool_getMetaObject registered the class");
}

// 6. The engine memory subsystem: fn_1_208 ends by creating the global
// allocator (lbl_1_bss_894) that the pool table and everything after use.
// The DOL main() hands the REL an 8 MB extra heap first (src/main/main.cpp:
// base 0x7E000000, paged from ARAM); fn_1_3DEC carves the allocator out of it.
extern "C" {
extern void* lbl_80297520;
extern igU32 lbl_80297524;
}

static void stage_memory_subsystem(void *)
{
    lbl_80297524 = 0x800000;
    lbl_80297520 = aligned_alloc(0x1000, lbl_80297524);
    expect(lbl_80297520 != nullptr, "8 MB extra heap reserved");
    fn_1_208();
}

// The boot manager fn_1_8 builds after fn_1_208: the allocator arena at
// lbl_1_bss_894 (created by fn_1_3DEC) allocates the 0xA78-byte manager,
// fn_1_344 constructs it and lbl_1_bss_730 holds it. The stage below runs
// fn_1_4030 directly, so it builds the manager here first, as fn_1_8 does.
// BootAlloc is the allocator vtable view of rel_8.cpp: on the ILP32 port the
// two mwcc header slots come first, so alloc is slot 7 (vtable +0x1C).
struct BootAlloc {
    virtual void h0();
    virtual void h1();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(igU32 size);
};

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_894;
void* fn_1_344(void* self, void* alloc);
void fn_1_3EF4(void* mgr);
}

// 7. The REL boot step "initIGMemPools".
static void stage_init_igmempools(void *)
{
    if (lbl_1_bss_730 == 0 && lbl_1_bss_894 != 0) {
        void* mgr = ((BootAlloc*)lbl_1_bss_894)->alloc(0xA78);
        if (mgr != 0)
            mgr = fn_1_344(mgr, lbl_1_bss_894);
        lbl_1_bss_730 = mgr;
        printf("      boot manager = %p (allocator arena %p)\n", mgr, lbl_1_bss_894);
    } else if (lbl_1_bss_730 == 0) {
        printf("      boot manager not built: allocator arena lbl_1_bss_894 is null\n");
    }
    expect(lbl_1_bss_730 != nullptr, "boot manager built");
    // The two steps of fn_1_760 this stage covers: the pool array, then the pools.
    fn_1_3EF4(lbl_1_bss_730);
    fn_1_4030(lbl_1_bss_730);
    expect(((void**)lbl_1_bss_730)[0x7C / 4] != nullptr, "manager +0x7C holds the pool the engine context takes");
}

// 8. Loads a small .igb of the disc with the engine's own reader and compares
// what it built with what port/tools/gc_assets.py reads from the same file.
extern "C" {
void* fn_800440B8(void* pool);         // creates an igIGBFile
void fn_1_1254(void* mgr, void* ctx);  // boot step after fn_1_4030: registers the library classes
}

template <class T> static T& field(void* obj, int offset)
{
    return *(T*)((char*)obj + offset);
}

typedef int (*ReadFileFn)(void* self, const char* name); // igIGBFile vtable +0x68
typedef void* (*GetMetaFn)(void* self);                  // igObject vtable +0x4C

static void stage_igb_load(void *)
{
    static const char* const kClasses[] = {
        "igInfoList", "igNodeList", "igTextureList", "igTransformSequence1_5", "igLongList", "igSceneInfo",
        "igTransform", "igGraphPathList", "igNodeList", "igVec3fList", "igQuaternionfList"};
    const size_t expected = sizeof kClasses / sizeof kClasses[0];
    if (!getenv("PORT_DISC_ROOT")) {
        printf("      skipped: PORT_DISC_ROOT is not set\n");
        return;
    }
    // As fn_1_760 does before anything loads: the pool the context takes, then the classes.
    field<void*>(lbl_802329D0, 0x34) = field<void*>(lbl_1_bss_730, 0x7C);
    fn_1_1254(lbl_1_bss_730, lbl_802329D0);
    void* file = fn_800440B8(nullptr);
    expect_result(file != nullptr, "fn_800440B8 created an igIGBFile");
    if (!file)
        return;
    int entries = field<ReadFileFn>(field<void*>(file, 0), 0x68)(file, "gcn/gfx/ui/butanim.igb");
    printf("      readFile = %d entries, magic 0x%X, version 0x%X, byte swap %d\n", entries, field<igU32>(file, 0x54),
           field<igU32>(file, 0x58), field<igU8>(file, 0x94));
    expect_result(entries > 0, "igIGBFile::readFile");
    expect_result(field<igU8>(file, 0x94) == 0, "the little-endian file needs no byte swap");
    size_t objects = 0;
    for (int i = 0; i < entries; i++) {
        void* entry = field<void**>(file, 0x10)[i];
        void* entry_meta = field<GetMetaFn>(field<void*>(entry, 0), 0x4C)(entry);
        void* object = field<void*>(entry, 0x18);
        if (strcmp(field<const char*>(entry_meta, 0x1C), "igObjectDirEntry") || !object)
            continue;
        const char* name = field<const char*>(field<GetMetaFn>(field<void*>(object, 0), 0x4C)(object), 0x1C);
        printf("      object %zu: %s\n", objects, name);
        expect_result(objects < expected && !strcmp(name, kClasses[objects]), "object class as gc_assets.py reads it");
        objects++;
    }
    expect_result(objects == expected, "11 objects, as gc_assets.py reads them");
}

// --boot: the real REL entry in a fresh process instead of the stages. It runs
// fn_1_208, builds the manager and enters fn_1_760, which holds the main loop,
// so a run that works only returns with --frames N.
extern "C" int fn_1_8(void* argc, void* argv);

// The DOL and REL .ctors tables in retail order (gen_data.py): retail runs them
// before main and before the REL entry point.
extern "C" void (*const port_ctors[])(void);

static void stage_static_init(void *)
{
    for (void (*const *p)(void) = port_ctors; *p; p++)
        (*p)();
}

static void stage_boot(void *)
{
    lbl_80297520 = malloc(0x800000); // as in stage 6
    lbl_80297524 = 0x800000;
    fn_1_8(nullptr, nullptr);
}

static const Stage kBoot[] = {{"static-init", ".ctors of the DOL and the REL", stage_static_init, 0},
                              {"boot", "REL entry fn_1_8 -> fn_1_760", stage_boot, 0}};

extern "C" int port_gx_self_check();

static void stage_gx_fifo(void *)
{
    expect_result(port_gx_self_check(), "GX FIFO bytes, display list target and overflow");
}

static const Stage kStages[] = {
    {"gx-fifo", "gx_host.cpp: the write FIFO of the GX library", stage_gx_fifo, 1},
    {"platform", "prelude: ILP32 layout, endian helpers, MSL float limits", stage_platform, 1},
    {"static-init", ".ctors of the DOL and the REL", stage_static_init, 0},
    {"arena-pool", "decompiled igArenaMemoryPool::getMemorySize on a synthetic block", stage_arena_getMemorySize, 1},
    {"engine-context", "fn_8001CA00 builds the engine context lbl_802329D0", stage_engine_context, 0},
    {"meta-registry", "igMetaObject registry: igArenaMemoryPool_getMetaObject", stage_meta_registry, 0},
    {"pool-meta", "igMemoryPool_getMetaObject", stage_memory_pool_meta, 0},
    {"memory-subsystem", "REL boot: fn_1_208 (creates lbl_1_bss_894)", stage_memory_subsystem, 0},
    {"initIGMemPools", "REL boot step fn_1_4030 (\"initIGMemPools\")", stage_init_igmempools, 0},
    {"igb-load", "igIGBFile::readFile on gcn/gfx/ui/butanim.igb", stage_igb_load, 0},
};

int main(int argc, char **argv)
{
    bool mode_set = false, boot = false;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--survey")) {
            port_trap_set_mode(PORT_TRAP_CONTINUE);
            mode_set = true;
        } else if (!strcmp(argv[i], "--abort")) {
            port_trap_set_mode(PORT_TRAP_ABORT);
            mode_set = true;
        } else if (!strcmp(argv[i], "--boot")) {
            boot = true;
        } else if (!strcmp(argv[i], "--frames") && i + 1 < argc) {
            port_frames_left = strtoul(argv[++i], nullptr, 10);
        } else if (!strcmp(argv[i], "--list")) {
            printf("%zu function stubs, %zu data stubs\n", port_fn_stub_count, port_data_stub_count);
            return 0;
        } else {
            fprintf(stderr, "usage: %s [--boot [--frames N]] [--survey | --abort | --list]\n", argv[0]);
            return 64;
        }
    }
    if (!mode_set && !getenv("PORT_TRAP"))
        port_trap_set_mode(PORT_TRAP_STAGE);

    printf("crashnk_port: Crash Nitro Kart (GCNE7D) engine core bring-up\n");
#if PORT_ILP32
    printf("layout: ILP32 (pointer %zu bytes, long %zu bytes): GameCube struct layout\n", sizeof(void *), sizeof(long));
#else
    printf("WARNING: 64-bit host-dev smoke build (pointer %zu bytes): NOT the GameCube layout, "
           "checks only that the scaffold links and traps work\n", sizeof(void *));
#endif
    printf("stubs: %zu functions (trap), %zu data (guard pages); trap mode: %s\n\n", port_fn_stub_count,
           port_data_stub_count,
           port_trap_get_mode() == PORT_TRAP_ABORT ? "abort" : port_trap_get_mode() == PORT_TRAP_STAGE ? "stage" : "continue");

    const Stage *stages = boot ? kBoot : kStages;
    const size_t n = boot ? sizeof kBoot / sizeof kBoot[0] : sizeof kStages / sizeof kStages[0];
    int passed = 0, blocked = 0;
    const char *first_blocker = nullptr;
    for (size_t i = 0; i < n; i++) {
        const Stage &s = stages[i];
        printf("[%zu/%zu] %s: %s\n", i + 1, n, s.name, s.what);
        fflush(stdout);
        size_t traps_before = port_trap_calls();
        g_stage_traps = traps_before;
        int failed_before = g_failed_check;
        int unwound = port_guard(s.run, nullptr);
        if (unwound) {
            blocked++;
            const char *b = port_last_blocker();
            printf("      BLOCKED by %s\n", b ? b : "?");
            if (!first_blocker)
                first_blocker = b;
        } else if (g_failed_check != failed_before) {
            printf("      FAILED\n");
        } else if (port_trap_calls() != traps_before) {
            blocked++;
            printf("      BLOCKED (survey): %zu stub(s) hit\n", port_trap_calls() - traps_before);
            if (!first_blocker)
                first_blocker = port_trap_name(traps_before);
        } else {
            passed++;
            printf("      ok\n");
        }
    }

    printf("\nengine core init: %d of %zu stages pass, %d blocked%s%s\n", passed, n, blocked,
           first_blocker ? ", first blocker: " : "", first_blocker ? first_blocker : "");
    if (port_trap_count()) {
        printf("stubs hit, in order:\n");
        for (size_t i = 0; i < port_trap_count(); i++)
            printf("  %2zu. %s\n", i + 1, port_trap_name(i));
    }
    if (g_failed_check)
        return 2;
    return blocked ? 1 : 0;
}
