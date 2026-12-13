// REL unit .text 0x17CDC8..0x17D00C:
//   fn_1_17CDC8 meta field setup: registers five fields from the string
//     table at lbl_1_data_1E678 (+0x188); stores the lazily built pooled
//     values at +0x38 and 1 at +0x34 of fields n, n+3 and n+4 (n+4 also
//     clears +0x26), sets only the +0x34 byte of field n+1, and names them
//     from +0x1E8/+0x1FC/+0x210 (fields-init shape, cf. rel_1db8ec).
//   fn_1_17CF54 singleton install: takes a counted handle from
//     fn_80100948(0), lazily registers vvInstancedNode's meta through
//     fn_80057158 when the global at lbl_1_bss_4971C is null or its state
//     word at +0x24 lacks bit 2, runs fn_801361BC(handle, meta,
//     &fn_1_17D00C, &lbl_1_bss_4971C), then releases the handle.
//
// EQUIVALENT (fields-init class for fn_1_17CDC8; counted-local spill
// difference for fn_1_17CF54, cf. rel_1e03a8): same calls, arguments and
// stores as retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

struct Rt {
    void** vt;
    u32 rc;
};

struct MetaObj {
    u8 pad00[0x24];
    u32 state;  // 0x24
};

extern "C" void fn_800590E4(void* p);

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
Rt* fn_80100948(int zero);
void fn_80057158(void* fn);
void fn_801361BC(Rt* handle, void* meta, void* probe, void** slot);
void vvInstancedNode_getMetaObject();
void fn_1_17D00C();
extern void* lbl_1_bss_4971C;
extern u32 lbl_1_bss_49734;
extern Glob* lbl_802329D0;
extern u32 lbl_8023ECA0;
extern u32 lbl_80240A78;
extern char lbl_1_data_1E678[];

void fn_1_17CDC8() {
    void* meta = lbl_1_bss_4971C;
    char* base = lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x188, 5);
    u8* field = fn_80056674(meta, idx);
    if (lbl_80240A78 == 0)
        lbl_80240A78 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field + 0x38) = lbl_80240A78;
    *(u8*)(field + 0x34) = 1;
    *(u8*)(fn_80056674(meta, idx + 1) + 0x34) = 1;
    u8* field3 = fn_80056674(meta, idx + 3);
    if (lbl_8023ECA0 == 0)
        lbl_8023ECA0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field3 + 0x38) = lbl_8023ECA0;
    *(u8*)(field3 + 0x34) = 1;
    u8* field4 = fn_80056674(meta, idx + 4);
    if (lbl_1_bss_49734 == 0)
        lbl_1_bss_49734 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field4 + 0x38) = lbl_1_bss_49734;
    *(u8*)(field4 + 0x34) = 1;
    *(u8*)(field4 + 0x26) = 0;
    fn_80056738(meta, base + 0x1E8, base + 0x1FC, base + 0x210, idx);
}

void fn_1_17CF54() {
    Rt* handle = fn_80100948(0);
    if (handle != 0)
        handle->rc = handle->rc + 1;
    MetaObj* meta = (MetaObj*)lbl_1_bss_4971C;
    if (meta == 0 || (meta->state & 4) == 0) {
        fn_80057158((void*)vvInstancedNode_getMetaObject);
    }
    fn_801361BC(handle, lbl_1_bss_4971C, (void*)fn_1_17D00C, (void**)&lbl_1_bss_4971C);
    if (handle != 0) {
        handle->rc = handle->rc - 1;
        if ((handle->rc & 0x7FFFFF) == 0)
            fn_800590E4(handle);
    }
}
}
