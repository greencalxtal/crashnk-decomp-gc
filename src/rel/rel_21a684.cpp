// REL unit .text 0x21A684..0x21AB58 (was auto/tu_21a684): six functions,
// VV rendering / effects / sound classes. Retail address order.
//
//   fn_1_21A684  0x21A684  216 B  save/restore of two shared globals around fn_801362B8
//   fn_1_21A75C  0x21A75C  336 B  per-frame setup: globals, two vcalls, refcount release
//   fn_1_21A8AC  0x21A8AC   44 B  store five floats + bump a counter
//   fn_1_21A8D8  0x21A8D8   56 B  virtual call, slot 36 of the second argument
//   fn_1_21A910  0x21A910  188 B  reset of the 0x21A8AC block, then fn_801361E0
//   fn_1_21A9CC  0x21A9CC  396 B  per-object update: optional fn_800A7A00, two list pushes
//
// Names of the globals are local placeholders: only offsets, call targets and
// the data each one reads or writes are verified from retail. Registers read
// before they are written are noted where they occur.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef float f32;

extern "C" {

// REL-local data (lbl_1_* are labels of this module).
extern f32 lbl_1_bss_5DCD4;
extern s32 lbl_1_bss_5DCD8;
extern char lbl_1_bss_5DCE8[];   // state block: floats at +784..+800, count at +804
extern char lbl_1_bss_5D960[];   // state block: +880, +884 (float), +888, +892
extern void* lbl_1_bss_5D8F8;
extern void* lbl_1_bss_5D90C;
extern f32 lbl_1_rodata_17848;
extern f32 lbl_1_rodata_17850;
extern f32 lbl_1_rodata_17854;
extern f32 lbl_1_rodata_17858;
extern f32 lbl_1_rodata_1785C;
extern f32 lbl_1_rodata_17860;
extern f32 lbl_1_rodata_17864;
extern char lbl_1_data_311E0[];

// Other units of the game (DOL symbols and REL functions).
extern void* lbl_802408A8;
extern char lbl_8023F720[];
extern void* lbl_80233850;

void* fn_801362B8(void* b, void* a);
void* fn_801361E0(void* t, void* value, void* fn);
void fn_1_21A658(void);
void* fn_8004E1C0(void);
void* fn_8012C44C(void*);
void* fn_80056688(void* meta, void* name);
s32 fn_8005A5AC(void* p, void* type);
void fn_80112030(void* p);
void fn_1_2188E8(void* p);
void fn_1_218DF4(void);
void fn_800590E4(void* p);
void fn_800A7A00(void* p, f32 a, f32 b, f32 c, f32 d, f32 e);
void fn_800F7BCC(void* mgr, void* s, s32 k);
void fn_800282F4(void* p, s32 n, s32 size);

// fn_1_21A684: a is a source record (+0x20 word, +0x24 float, +0x28 flag bits),
// b is the object whose +0x44 pointer holds a flag word at +0xC. The two
// globals are saved, set from a, and restored after fn_801362B8. The flag word
// is cleared of the bits it held before the call (mask), then gets a+0x28 or'd
// in. After the call a+0x28 is cleared from it and the old mask is or'd back.
void fn_1_21A684(char* a, char* b) {
    f32 savedF = lbl_1_bss_5DCD4;
    s32 savedW = lbl_1_bss_5DCD8;
    char* p = *(char**)(b + 0x44);
    u32 mask = *(u32*)(p + 0xC);
    lbl_1_bss_5DCD4 = *(f32*)(a + 0x24);
    lbl_1_bss_5DCD8 = *(s32*)(a + 0x20);
    *(u32*)(*(char**)(b + 0x44) + 0xC) &= ~mask;
    *(u32*)(*(char**)(b + 0x44) + 0xC) |= *(u32*)(a + 0x28);

    fn_801362B8(b, a);

    lbl_1_bss_5DCD4 = savedF;
    lbl_1_bss_5DCD8 = savedW;
    *(u32*)(*(char**)(b + 0x44) + 0xC) &= ~*(u32*)(a + 0x28);
    *(u32*)(*(char**)(b + 0x44) + 0xC) |= mask;
}

// fn_1_21A75C: sets the state block at lbl_1_bss_5D960, calls the object from
// fn_8012C44C through vtable slot 19, and releases that object when its
// refcount low 23 bits reach zero.
void fn_1_21A75C(void) {
    char* g = lbl_1_bss_5D960;
    *(s32*)(g + 888) = 1;
    *(f32*)(g + 884) = lbl_1_rodata_17848;

    void* obj = fn_8012C44C(fn_8004E1C0());
    void* meta = ((void* (*)(void*))(*(void***)obj)[19])(obj);

    void* r30 = fn_80056688(meta, lbl_1_data_311E0);
    if (r30 != 0) {
        if ((fn_8005A5AC(r30, lbl_80233850) & 0xff) == 0)
            r30 = 0;
    } else {
        r30 = 0;
    }
    *(void**)(g + 892) = r30;

    void* p = lbl_802408A8;
    if (p == 0 || (*(u32*)((char*)p + 36) & 4) == 0)
        fn_80112030(p);

    char* t = *(char**)lbl_8023F720;
    void* p2 = lbl_802408A8;
    u32 idx = *(u32*)((char*)p2 + 8);
    u32* tbl = *(u32**)(t + 16);
    *(u32*)(g + 880) = tbl[idx];

    void* q = lbl_1_bss_5D8F8;
    if (q == 0 || (*(u32*)((char*)q + 36) & 4) == 0)
        fn_1_2188E8(q);

    fn_801361E0(t, lbl_1_bss_5D8F8, (void*)fn_1_21A658);

    if (obj != 0) {
        s32 cnt = *(s32*)((char*)obj + 4) - 1;
        *(s32*)((char*)obj + 4) = cnt;
        if ((cnt & 0x7FFFFF) == 0)
            fn_800590E4(obj);
    }
}

// fn_1_21A8AC: five floats into the state block at 0x5DCE8+784..+800 and the
// count at +804 goes up by one.
void fn_1_21A8AC(f32 a, f32 b, f32 c, f32 d, f32 e) {
    char* g = lbl_1_bss_5DCE8;
    s32 n = *(s32*)(g + 804);
    *(f32*)(g + 784) = a;
    *(f32*)(g + 788) = b;
    *(f32*)(g + 792) = c;
    *(f32*)(g + 796) = d;
    *(f32*)(g + 800) = e;
    *(s32*)(g + 804) = n + 1;
}

// fn_1_21A8D8: virtual call of slot 36 (0x90) of the second argument's vtable,
// called as (second, first).
void fn_1_21A8D8(void* a, void* b) {
    ((void (*)(void*, void*))(*(void***)b)[36])(b, a);
}

// fn_1_21A910: the state block gets constants (count 0 first, then 1), then
// fn_1_218DF4 if the pointer at 0x5D90C lacks flag 4, then fn_801361E0 with
// the pointer at 0x5D90C and fn_1_21A8D8. Retail calls fn_1_218DF4 with r3
// still holding the high half of lbl_8023F720 (the callee ignores it).
void fn_1_21A910(void) {
    char* g = lbl_1_bss_5DCE8;
    void* q = lbl_1_bss_5D90C;
    *(s32*)(g + 804) = 0;
    *(f32*)(g + 784) = lbl_1_rodata_17850;
    *(f32*)(g + 788) = lbl_1_rodata_17854;
    *(f32*)(g + 792) = lbl_1_rodata_17858;
    *(f32*)(g + 796) = lbl_1_rodata_1785C;
    *(f32*)(g + 800) = lbl_1_rodata_17860;
    *(s32*)(g + 804) = 1;
    void* r31 = *(void**)lbl_8023F720;
    if (q == 0 || (*(u32*)((char*)q + 36) & 4) == 0)
        fn_1_218DF4();
    fn_801361E0(r31, lbl_1_bss_5D90C, (void*)fn_1_21A8D8);
}

// fn_1_21A9CC: when the object's counter at +48 is below the state block's
// count, scale five floats through fn_800A7A00 and copy the count back. Then
// two lists are pushed: an element index (signed halfwords at +8 and +10 of
// the record at self+52, through two tables) grows its array and stores that
// record pointer, and the element's callback (+28) is run on its last entry,
// whose count is then decremented. Returns the value of fn_801362B8.
void* fn_1_21A9CC(char* self, char* ctx) {
    char* g = lbl_1_bss_5DCE8;
    if (*(s32*)(self + 48) < *(s32*)(g + 804)) {
        f32 k = lbl_1_rodata_17864;
        f32 s0 = k * *(f32*)(g + 784);
        f32 s1 = k * *(f32*)(g + 788);
        char* d0 = *(char**)(self + 52);
        fn_800A7A00(d0 + 12, s0, s1, *(f32*)(g + 792), *(f32*)(self + 40), *(f32*)(self + 44));
        *(s32*)(self + 48) = *(s32*)(g + 804);
    }

    char* d = *(char**)(self + 52);
    char* mgr = *(char**)(ctx + 52);
    s32 i = *(s16*)(d + 8);
    u32 base = ((u32*)*(char**)(mgr + 68))[i];
    s32 k = *(s16*)(d + 10) + (s32)base;
    char* list = *(char**)(*(char**)(mgr + 16) + 16);
    char* e = ((char**)list)[k];

    u32 cnt = *(u32*)(e + 8);
    if ((s32)cnt < *(s32*)(e + 12))
        *(u32*)(e + 8) = cnt + 1;
    else
        fn_800282F4(e, cnt + 1, 4);
    ((char**)*(char**)(e + 16))[cnt] = d;
    fn_800F7BCC(mgr, e, k);

    void* r30 = fn_801362B8(ctx, self);

    d = *(char**)(self + 52);
    i = *(s16*)(d + 8);
    base = ((u32*)*(char**)(mgr + 68))[i];
    k = *(s16*)(d + 10) + (s32)base;
    list = *(char**)(*(char**)(mgr + 16) + 16);
    char* s = ((char**)list)[k];
    u32 cnt2 = *(u32*)(s + 8);
    void (*cb)(void*, void*) = *(void (**)(void*, void*))(s + 28);
    if (cb != 0)
        cb(((char**)*(char**)(s + 16))[cnt2 - 1], *(void**)(mgr + 48));
    *(u32*)(s + 8) = *(u32*)(s + 8) - 1;
    fn_800F7BCC(mgr, s, k);
    return r30;
}

}  // extern "C"
