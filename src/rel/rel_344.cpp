// REL unit .text 0x344..0x528 (memory pool manager constructor/destructor).
//
// fn_1_344 constructs the boot memory manager that fn_1_8 stores at
// lbl_1_bss_730: it keeps the allocator at +0x00, sets up the callback runner
// at +0x04, three pool objects at +0x84/+0x88/+0x8C, a 624-entry hash table at
// +0xA4 (seeded at +0x9C, counter at +0xA0) and registers the pools in the
// global at lbl_1_bss_48BC0. fn_1_4BC is the matching destructor chain.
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
typedef signed short s16;

struct Alloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Mgr {
    Alloc* allocator;       // 0x00
    u8 field04[0x80];       // 0x04 callback runner
    u8 field84[4];          // 0x84
    u8 field88[4];          // 0x88
    u8 field8C[4];          // 0x8C
    u32 field90;            // 0x90
    u8 pad94[4];            // 0x94
    void* vtable98;         // 0x98
    u32 field9C;            // 0x9C
    u32 countA0;            // 0xA0
    u32 tableA4[624];       // 0xA4 .. 0xA64
    u32 fieldA64;           // 0xA64
    u8 padA68[8];           // 0xA68
    u32 fieldA70;           // 0xA70
    u8 fieldA74;            // 0xA74
};

extern "C" {
extern char lbl_1_data_BB0[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_C10[];
extern void* lbl_1_bss_48BC0;

void fn_80007024(void* runner, void* callback, int a, int b, int c);
void fn_1_5CC();
void fn_1_138A30(void* obj);
void fn_1_138AD4(void* obj);
void fn_1_138B84(void* obj);
void fn_1_38F0(Mgr* self);
void* fn_1_1389D4(void* obj, Alloc* alloc);
void fn_80006E00(void* self);

Mgr* fn_1_344(Mgr* self, Alloc* alloc) {
    self->allocator = alloc;
    fn_80007024(self->field04, (void*)fn_1_5CC, 0, 0x10, 5);
    fn_1_138A30(self->field84);
    fn_1_138AD4(self->field88);
    fn_1_138B84(self->field8C);
    self->field90 = 0;
    self->vtable98 = lbl_1_data_C10;
    self->vtable98 = lbl_1_data_BE0;
    self->vtable98 = lbl_1_data_BB0;
    self->field9C = 0;
    self->tableA4[0] = self->field9C;
    self->countA0 = 1;
    while (self->countA0 < 624) {
        u32 i = self->countA0;
        u32 key = self->tableA4[i - 1];
        self->tableA4[i] = i + (key ^ (key >> 30)) * 0x6C088965u;
        self->countA0 = i + 1;
    }
    self->fieldA64 = 0;
    self->fieldA70 = 0;
    self->fieldA74 = 0;
    fn_1_38F0(self);
    if (lbl_1_bss_48BC0 == 0) {
        void* obj = alloc->alloc(0x124);
        if (obj != 0) {
            obj = fn_1_1389D4(obj, alloc);
        }
        lbl_1_bss_48BC0 = obj;
    }
    *(void**)((u8*)lbl_1_bss_48BC0 + 0x04) = self->field84;
    *(void**)((u8*)lbl_1_bss_48BC0 + 0x08) = self->field84;
    *(void**)((u8*)lbl_1_bss_48BC0 + 0x0C) = self->field88;
    *(void**)((u8*)lbl_1_bss_48BC0 + 0x10) = self->field8C;
    return self;
}

void fn_1_4BC(void** self, s16 flags) {
    if (self != 0) {
        *self = lbl_1_data_BB0;
        *self = lbl_1_data_BE0;
        *self = lbl_1_data_C10;
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
}

} // extern "C"
