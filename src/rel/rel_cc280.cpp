// REL unit .text 0xCC280..0xCC634 (weapons: item base class, first four
// functions of auto unit tu_0cc280; the rest stays in auto/tu_0cc634).
//
// fn_1_CC280 is a this-adjusting thunk: tail call fn_1_CB7C8(self - 0x30).
// fn_1_CC288 is the constructor: stores the owner at +0, the base vtable
// CC9C at +4 (replaced by the derived 11DD0), the second argument at +8, and
// initialises the fields up to +0x74 (five zero words at +0x28, the zero
// clears at +0x3C..+0x50, the byte flags).
// fn_1_CC350 is the destructor: derived vtable at +4, release of the object at
// +0x64 through its vtable slot 8 with -1 then slot 0x2C of the object at +0
// with the +0x64 object, fn_1_CC634, the four pool frees of +0x3C/+0x4C/
// +0x50/+0x58 through fn_1_69010, the base vtable and the optional free.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0cc280.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

// fn_1_CC46C assigns two refcounted handles of the object at *arg1: the entry
// idx of the table reached through self+0x58 (or self+0x3C when the object at
// self+8 has its +0x38 byte clear) to +0xCC, then the table base itself to
// +0xD0. A handle's count sits at +4; the release callback fn_800590E4 runs
// when the low 9 bits of the decremented count are zero.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct SelfCC280 {
    void* f0;     // 0x00
    void* f4;     // 0x04 vtable
    void* f8;     // 0x08
    u8 bC;        // 0x0C
    u8 padD[3];
    u32 f10;      // 0x10
    u32 f14;      // 0x14
    u32 f18;      // 0x18
    u32 f1C;      // 0x1C
    u32 f20;      // 0x20
    u32 f24;      // 0x24
    u32 f28;      // 0x28
    u32 f2C;      // 0x2C
    u32 f30;      // 0x30
    u32 f34;      // 0x34
    u32 f38;      // 0x38
    void* f3C;    // 0x3C
    void* f40;    // 0x40
    void* f44;    // 0x44
    void* f48;    // 0x48
    void* f4C;    // 0x4C
    void* f50;    // 0x50
    u8 b54;       // 0x54
    u8 b55;       // 0x55
    u8 pad56[2];
    void* f58;    // 0x58
    u8 b5C;       // 0x5C
    u8 b5D;       // 0x5D
    u8 b5E;       // 0x5E
    u8 pad5F;
    u32 f60;      // 0x60
    void* f64;    // 0x64
    s32 f68;      // 0x68
    s32 f6C;      // 0x6C
    u32 f70;      // 0x70
    u8 b74;       // 0x74
};

extern "C" {

extern char lbl_1_data_CC9C[];
extern char lbl_1_data_11DD0[];
extern char lbl_1_bss_16CB0[];

void fn_1_CB7C8(void* self);
void fn_1_CC634(SelfCC280* self);
void fn_1_69010(void* pool, void* ptr);
void fn_80006E00(void* ptr);
void fn_800590E4(void* obj);

void fn_1_CC280(void* self) {
    fn_1_CB7C8((char*)self - 0x30);
}

SelfCC280* fn_1_CC288(SelfCC280* self, void* owner, void* arg2) {
    self->f0 = owner;
    self->f4 = lbl_1_data_CC9C;
    self->f8 = arg2;
    self->bC = 0x33;
    self->f10 = 0x40;
    self->f4 = lbl_1_data_11DD0;
    self->f14 = 0;
    self->f18 = 0;
    self->f1C = 0;
    self->f20 = 0;
    self->f24 = 0;
    self->f4C = 0;
    self->f50 = 0;
    self->b54 = 1;
    self->b55 = 0;
    self->f58 = 0;
    self->b5C = 0;
    self->b5D = 0;
    self->b5E = 0;
    self->f60 = 4;
    self->f64 = 0;
    self->f68 = -1;
    self->f6C = -1;
    self->f70 = 0;
    self->b74 = 0;
    for (int i = 0; i < 5; i++)
        ((u32*)((char*)self + 0x28))[i] = 0;
    self->f48 = 0;
    self->f44 = 0;
    self->f40 = 0;
    self->f3C = 0;
    self->f4C = 0;
    self->f50 = 0;
    return self;
}

SelfCC280* fn_1_CC350(SelfCC280* self, short mode) {
    if (self != 0) {
        self->f4 = lbl_1_data_11DD0;
        if (self->f64 != 0) {
            void* obj = self->f64;
            (*(void (**)(void*, int))(*(char**)obj + 8))(obj, -1);
            void* owner = self->f0;
            (*(void (**)(void*, void*))(*(char**)owner + 0x2C))(owner, self->f64);
        }
        fn_1_CC634(self);
        if (self->f3C != 0)
            fn_1_69010(*(void**)lbl_1_bss_16CB0, self->f3C);
        if (self->f4C != 0)
            fn_1_69010(*(void**)lbl_1_bss_16CB0, self->f4C);
        if (self->f50 != 0)
            fn_1_69010(*(void**)lbl_1_bss_16CB0, self->f50);
        if (self->f58 != 0)
            fn_1_69010(*(void**)lbl_1_bss_16CB0, self->f58);
        self->f4 = lbl_1_data_CC9C;
        if (mode > 0)
            fn_80006E00(self);
    }
    return self;
}

static void ref_assign(void** slot, void* value) {
    if (value != 0)
        ++*(u32*)((char*)value + 4);
    void* old = *slot;
    if (old != 0) {
        u32 count = *(u32*)((char*)old + 4) - 1;
        *(u32*)((char*)old + 4) = count;
        if ((count & 0x7FFFFF) == 0)
            fn_800590E4(old);
    }
    *slot = value;
}

static void* table_entry(void* table, int idx) {
    char* base = *(char**)table;
    char* p = *(char**)(base + 0x1C);
    p = *(char**)(p + 0x20);
    p = *(char**)(p + 0x10);
    p = *(char**)(p + idx * 4);
    p = *(char**)(p + 0x30);
    p = *(char**)(p + 0x10);
    return *(void**)(p + *(u32*)(base + 0x54) * 4);
}

void fn_1_CC46C(char* self, void** arg1, int idx) {
    char* src = (char*)*arg1;
    if (*(u8*)(*(char**)(self + 8) + 0x38) != 0) {
        ref_assign((void**)(src + 0xCC), table_entry(*(void**)(self + 0x58), idx));
        src = (char*)*arg1;
        ref_assign((void**)(src + 0xD0), *(void**)*(void**)(self + 0x58));
    } else {
        ref_assign((void**)(src + 0xCC), table_entry(*(void**)(self + 0x3C), idx));
        src = (char*)*arg1;
        ref_assign((void**)(src + 0xD0), *(void**)*(void**)(self + 0x3C));
    }
}

}  // extern "C"
