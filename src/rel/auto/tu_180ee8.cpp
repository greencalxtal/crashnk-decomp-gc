// REL unit .text 0x180EE8-0x18131C (Level data and scene object classes).
// fn_1_180EE8 creates a 0x64-byte igObject, stores the vtable chain and clears
// the members, then reads the field at obj + (*global)->0x390 and runs
// fn_1_180FB8, the destructor body: vtable stores, refcount releases of
// +0x58..+0x20, +0x1C, +0x10, +0xC and the string release of +0x8.
//
// EQUIVALENT, not matching: same calls, offsets, stores and branch structure as
// build/GCNE7D/main_rel/asm/auto/tu_180ee8.s; register allocation differs.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
extern char lbl_1_data_1E2F8;
extern char lbl_1_data_1F3DC;
extern char lbl_80218990;
extern char lbl_80219D14;
extern void* lbl_802329D0;

void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* chunk);
void* fn_1_180FB8(void* self, s32 flag);

// Object release: refcount at +4, freed when the low 23 bits reach zero.
static void rc_release(void* p) {
    if (p == 0) return;
    W(p, 4) -= 1;
    if ((W(p, 4) & 0x7FFFFF) == 0) fn_800590E4(p);
}

// String release: the header sits 8 bytes before the pointer, count at p-4.
static void str_release(void* p) {
    if (p == 0) return;
    u8* base = (u8*)p - 8;
    W(base, 4) -= 1;
    if (W(base, 4) == 0) fn_8006BD54(P(base, 0), base);
}

void* fn_1_180FB8(void* self, s32 flag) {
    if (self == 0) return 0;
    P(self, 0x00) = &lbl_1_data_1F3DC;
    rc_release(P(self, 0x58));
    rc_release(P(self, 0x54));
    rc_release(P(self, 0x50));
    rc_release(P(self, 0x4C));
    rc_release(P(self, 0x48));
    rc_release(P(self, 0x44));
    rc_release(P(self, 0x40));
    rc_release(P(self, 0x38));
    rc_release(P(self, 0x2C));
    rc_release(P(self, 0x28));
    rc_release(P(self, 0x20));
    P(self, 0x00) = &lbl_80218990;
    rc_release(P(self, 0x1C));
    P(self, 0x00) = &lbl_80219D14;
    rc_release(P(self, 0x10));
    rc_release(P(self, 0x0C));
    P(self, 0x00) = &lbl_1_data_1E2F8;
    str_release(P(self, 0x08));
    if ((s16)flag > 0) __dl__8igObjectFPv(self);
    return self;
}

s32 fn_1_180EE8(void) {
    void* o = __nw__8igObjectFUlP12igMemoryPool(0x64, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        P(o, 0x00) = &lbl_1_data_1E2F8;
        P(o, 0x08) = 0;
        P(o, 0x00) = &lbl_80219D14;
        P(o, 0x0C) = 0;
        P(o, 0x10) = 0;
        P(o, 0x00) = &lbl_80218990;
        P(o, 0x1C) = 0;
        P(o, 0x00) = &lbl_1_data_1F3DC;
        P(o, 0x20) = 0;
        P(o, 0x28) = 0;
        P(o, 0x2C) = 0;
        P(o, 0x38) = 0;
        P(o, 0x40) = 0;
        P(o, 0x44) = 0;
        P(o, 0x48) = 0;
        P(o, 0x4C) = 0;
        P(o, 0x50) = 0;
        P(o, 0x54) = 0;
        P(o, 0x58) = 0;
    }
    void* g = lbl_802329D0;
    u32 off = *(u32*)((u8*)g + 0x390);
    s32 v = W(o, off);
    fn_1_180FB8(o, 1);
    return v;
}
}
