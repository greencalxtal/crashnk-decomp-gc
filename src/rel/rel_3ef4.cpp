// REL unit .text 0x3EF4..0x4030 (memory pool table setup).
//
// Fills the boot manager's 4-entry allocator table from the rodata constants,
// creates the pool array from the global allocator (lbl_1_bss_894), registers
// the table with it and touches every allocator once. The rest of the
// original TU stays in auto/tu_003db0.cpp.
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

struct VObj {
    virtual void v0();
    virtual void v1();                  // 0x0C
    virtual void v2();
    virtual void v3(void* p, u32 a, s32 b); // 0x14
    virtual void v4();
    virtual void* alloc(u32 size);      // 0x1C
    virtual void v6();
    virtual void* v7(u32 a, u32 b);     // 0x24
    virtual void v8();
    virtual void v9(void* p);           // 0x2C
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();                // 0x50
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22(u32 size);        // 0x60
};

struct PoolArray {
    VObj* owner;        // 0x00
    VObj* field04;      // 0x04
    s32 count;          // 0x08
    VObj** items;       // 0x0C
    s32* kinds;         // 0x10
};

struct Entry {
    s32 field00;        // 0x00
    s32 field04;        // 0x04
    s32 field08;        // 0x08
    s32 field0C;        // 0x0C
};

struct BootMgr {
    u8 pad00[4];
    Entry entries[4];   // 0x04
    s32 field44;        // 0x44
    s32 field48;        // 0x48
    s32 field4C;        // 0x4C
    s32 field50;        // 0x50
    PoolArray* pool;    // 0x54
};

extern "C" {
extern VObj* lbl_1_bss_894;
extern s32 lbl_1_rodata_20[4];
extern VObj* lbl_1_bss_48BAC;

PoolArray* fn_1_1366C8(VObj* allocator, s32 count);
void fn_1_136A00(PoolArray* pool, s32 index, s32 value);
VObj* fn_1_136A10(PoolArray* pool, s32 index);
u8 fn_1_1368C4(PoolArray* pool, Entry* entry, VObj* obj);
}

extern "C" {

void fn_1_3EF4(BootMgr* self) {
    for (s32 i = 0; i < 4; i++) {
        s32 v = lbl_1_rodata_20[i];
        self->entries[i].field00 = i;
        self->entries[i].field04 = v;
        self->entries[i].field08 = 1;
        self->entries[i].field0C = 0;
    }
    self->field44 = -1;
    self->field48 = 0;
    self->field4C = 0;
    self->field50 = 0;
    self->pool = fn_1_1366C8(lbl_1_bss_894, 4);
    for (s32 i = 0; i < 4; i++) {
        fn_1_136A00(self->pool, i, 1);
    }
    fn_1_1368C4(self->pool, &self->entries[0], 0);
    for (s32 i = 0; i < 4; i++) {
        fn_1_136A10(self->pool, i)->v22(0x10);
        fn_1_136A10(self->pool, i)->v18();
    }
    lbl_1_bss_48BAC = fn_1_136A10(self->pool, 2);
}

}
