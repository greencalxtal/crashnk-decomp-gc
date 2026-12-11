// REL unit .text 0xD78AC..0xD7D14 (weapons): item spawn helpers and factories.
// Carved from auto/tu_0d6b20.cpp (the tail run of small functions).
//
// fn_1_D78AC clears a flag when the item manager has a current item;
// fn_1_D78D0 forwards that item to two helpers.
// fn_1_D792C, fn_1_D7A2C, fn_1_D7ACC, fn_1_D7B6C and fn_1_D7C14 are the same
// factory shape: a game-state gate (~lbl_1_bss_27C0), then take a factory from
// the manager pool (lbl_1_bss_730+0x54) with fn_1_136A10(pool, 1), allocate a
// sized object through its virtual slot 0x1C, run the per-kind initialiser on
// it, hand it to fn_1_2D6E8 and return it.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0d6b20.s); every call's arguments were
// traced in the asm, including the unused leading argument the callers pass
// in r3 (the wrappers read r4..r8 only).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

extern "C" {
extern void* lbl_1_bss_2C318;
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_967C;

void fn_1_D5C44(void* self, void* item);
void fn_1_D754C(void* self, void* item);
void* fn_1_136A10(void* pool, s32 index);
void* fn_1_D3118(void* obj, void* factory, void* a, void* b);
void* fn_1_DBDF0(void* obj, void* factory, void* a, void* b, void* c);
void* fn_1_DD378(void* obj, void* factory, void* a, void* b, void* c);
void* fn_1_DD434(void* obj, void* factory, void* a, void* b, void* c, void* d);
void* fn_1_D4EA0(void* obj, void* factory, void* a, void* b);
void fn_1_2D6E8(void* list, void* obj);
}

struct Mgr {
    u8 pad0[0x54];
    void* pool;  // 0x54
    s32 state;   // 0x54 of the state global, see below
};

// The state manager behind lbl_1_bss_27C0: 0x54 is the mode, 0x58 the substate.
struct StateMgr {
    u8 pad0[0x54];
    s32 mode;     // 0x54
    s32 sub;      // 0x58
};

struct Factory {
    void** vtable;
};

// Retail returns false only for mode 1 and for mode 0 with substate 6.
static bool canCreate() {
    StateMgr* s = *(StateMgr**)&lbl_1_bss_27C0;
    if (s->mode == 0) return s->sub != 6;
    return s->mode != 1;
}

static void* createFromPool(int size) {
    Mgr* mgr = *(Mgr**)&lbl_1_bss_730;
    Factory* f = (Factory*)fn_1_136A10(mgr->pool, 1);
    void* obj = ((void* (*)(Factory*, int))f->vtable[7])(f, size);
    return obj;
}

extern "C" {

void fn_1_D78AC(u8* self) {
    void* mgr = *(void**)&lbl_1_bss_2C318;
    if (*(void**)((u8*)mgr + 4)) self[0x15] = 0;
}

void fn_1_D78D0(u8* self) {
    void* mgr = *(void**)&lbl_1_bss_2C318;
    void* item = *(void**)((u8*)mgr + 4);
    if (item) {
        fn_1_D5C44(self, item);
        fn_1_D754C(self, item);
    }
}

void* fn_1_D792C(void* unused, void* a, void* b) {
    if (!canCreate()) return 0;
    Factory* f = (Factory*)fn_1_136A10(((Mgr*)*(void**)&lbl_1_bss_730)->pool, 1);
    void* obj = ((void* (*)(Factory*, int))f->vtable[7])(f, 0xE0);
    if (obj) obj = fn_1_D3118(obj, f, a, b);
    fn_1_2D6E8(*(void**)&lbl_1_bss_967C, obj);
    return obj;
}

void* fn_1_D7A2C(void* unused, void* a, void* b, void* c) {
    Factory* f = (Factory*)fn_1_136A10(((Mgr*)*(void**)&lbl_1_bss_730)->pool, 1);
    void* obj = ((void* (*)(Factory*, int))f->vtable[7])(f, 0xE0);
    if (obj) obj = fn_1_DBDF0(obj, f, a, b, c);
    fn_1_2D6E8(*(void**)&lbl_1_bss_967C, obj);
    return obj;
}

void* fn_1_D7ACC(void* unused, void* a, void* b, void* c) {
    Factory* f = (Factory*)fn_1_136A10(((Mgr*)*(void**)&lbl_1_bss_730)->pool, 1);
    void* obj = ((void* (*)(Factory*, int))f->vtable[7])(f, 0x100);
    if (obj) obj = fn_1_DD378(obj, f, a, b, c);
    fn_1_2D6E8(*(void**)&lbl_1_bss_967C, obj);
    return obj;
}

void* fn_1_D7B6C(void* unused, void* a, void* b, void* c, void* d) {
    Factory* f = (Factory*)fn_1_136A10(((Mgr*)*(void**)&lbl_1_bss_730)->pool, 1);
    void* obj = ((void* (*)(Factory*, int))f->vtable[7])(f, 0x100);
    if (obj) obj = fn_1_DD434(obj, f, a, b, c, d);
    fn_1_2D6E8(*(void**)&lbl_1_bss_967C, obj);
    return obj;
}

void* fn_1_D7C14(void* unused, void* a, void* b) {
    if (!canCreate()) return 0;
    Factory* f = (Factory*)fn_1_136A10(((Mgr*)*(void**)&lbl_1_bss_730)->pool, 1);
    void* obj = ((void* (*)(Factory*, int))f->vtable[7])(f, 0xD0);
    if (obj) obj = fn_1_D4EA0(obj, f, a, b);
    fn_1_2D6E8(*(void**)&lbl_1_bss_967C, obj);
    return obj;
}

}  // extern "C"
