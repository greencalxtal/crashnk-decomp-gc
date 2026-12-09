// REL unit .text 0x44EC..0x4768 (memory pool registration).
//
// fn_1_44EC walks the 11 pool slots of the manager at arg0+0x58 and either
// keeps, replaces or creates each pool from the parsed table lbl_1_data_C40.
// The table's three sizes per entry are the UI/in-game/hub budgets parsed by
// fn_1_40A8 from the text at lbl_1_rodata_30.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef unsigned long long u64;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);    // vtable +0x2C
};

// Common virtual interface of the memory-pool objects. Only the slots the
// unit calls are named; the others keep the layout (two implicit destructor
// slots precede the declared virtuals).
struct PoolObj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v18(int);          // 0x18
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
    virtual void v18b();
    virtual void v19();
    virtual void v20();
    virtual s32 v5C();              // 0x5C
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v7C(int);          // 0x7C
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual u64 v9C();              // 0x9C
};

// The manager with the pool-pointer array (arg0 of fn_1_4030/44EC).
struct PoolArray {
    u8 pad00[0xC];
    PoolObj* items[1];              // 0x0C
};

struct Manager {
    u8 pad00[0x54];
    PoolArray* field54;             // 0x54
    PoolObj* pools[11];             // 0x58
};

struct Global28B0 {
    u8 pad00[0x17C];
    s32 field17C;                   // 0x17C
};

struct PoolEntry {
    u8 kind;                        // 0x00
    u8 virt;                        // 0x01
    u16 pad02;                      // 0x02
    u32 size[3];                    // 0x04
};

extern PoolEntry lbl_1_data_C40[11];
extern Global28B0* lbl_1_bss_28B0;

extern "C" {
PoolObj* fn_1_136A10(PoolArray* mgr, int index);
void fn_1_440C(int level, ...);
void fn_1_485C(Manager* mgr, s32 index, u32 size, u32 saved);
void fn_1_4A48(Manager* mgr, s32 index, u8 flag);
void fn_1_4B58(Manager* mgr);

void fn_1_44EC(Manager* mgr, u8 mode, u8 flag, const char* name) {
    fn_1_136A10(mgr->field54, 2)->v7C(0);
    if (flag == 0) {
        fn_1_136A10(mgr->field54, 1)->v7C(1);
        fn_1_136A10(mgr->field54, 1)->v18(0);
    }
    fn_1_440C(0);
    fn_1_4B58(mgr);
    s32 level;
    if (mode == 1) {
        level = 0;
    } else {
        u8 inRange = 0;
        s32 v = lbl_1_bss_28B0->field17C;
        if (v >= 14 && v <= 19) {
            inRange = 1;
        }
        if (inRange != 0) {
            level = 2;
        } else {
            level = 1;
        }
    }
    s32 last = 11;
    s32 saved = 0;
    for (s32 i = 0; i < 11; i++) {
        PoolObj* pool = mgr->pools[i];
        if (pool != 0) {
            if (lbl_1_data_C40[i].kind != 0) {
                if (last == 11 || lbl_1_data_C40[i].virt != 0) {
                    saved = pool->v5C();
                    fn_1_4A48(mgr, i, 0);
                } else {
                    mgr->pools[i] = 0;
                }
            } else if (lbl_1_data_C40[i].kind == 0) {
                if (pool->v9C() != lbl_1_data_C40[i].size[level]) {
                    fn_1_4A48(mgr, i, 1);
                }
            }
        }
        if (mgr->pools[i] == 0) {
            u32 size = lbl_1_data_C40[i].size[level];
            if (size != 0) {
                if (lbl_1_data_C40[i].kind != 0 && lbl_1_data_C40[i].virt == 0) {
                    if (last == 11) {
                        fn_1_485C(mgr, i, 0x974000, saved);
                        last = i;
                    } else {
                        mgr->pools[i] = mgr->pools[last];
                    }
                } else {
                    fn_1_485C(mgr, i, size, 0);
                }
            }
        }
    }
}
}
