// REL unit .text 0x398B8..0x3A494 (Front end: menu logic, saves, network setup).
// fn_1_398B8 resets the node at self+0x158; fn_1_398F4/fn_1_3991C write the
// global record at lbl_1_bss_B834; fn_1_39948 is the object factory (jump
// table over 0x34 type codes, every case reads the allocator at
// lbl_1_bss_730+0x54 through the vtable slot 0x1C); fn_1_3A13C..fn_1_3A274
// dispatch on the object type and the 0x12C5C manager.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and argument order as build/GCNE7D/main_rel/asm/auto/tu_0398b8.s;
// only register allocation and scheduling differ.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
// vtable slot 0x1C: allocator method, this = o, size = sz.
#define VALLOC(o, sz) ((*(void* (**)(void*, int))(*(u8**)(o) + 0x1C))((o), (sz)))

typedef void (*FnV)(void*);

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_B834;
extern "C" void* lbl_1_bss_28B0;

extern "C" void* fn_1_136A10(void* a, s32 b);
extern "C" void fn_1_38944(void* self);
extern "C" void fn_1_39848(void* self);
extern "C" void* fn_1_A7E8(void* a);
extern "C" void* fn_1_2A8A8(void* res, void* obj, s32 flag);
extern "C" void* fn_1_29CE8(void* res, void* mgr);
extern "C" void* fn_1_29790(void* res, void* mgr);
extern "C" void fn_1_4E2E4(void* global, void* handle);
extern "C" void fn_1_4E350(void* global, void* handle);
extern "C" void fn_1_4E584(void* global, void* obj);
extern "C" void* fn_1_4E5B8(void* global, s32 flag);

extern "C" void* fn_1_61418(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_58768(void* mem, void* mgr, void* obj, s32 code);
extern "C" void* fn_1_BEB44(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_BD94C(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_BC188(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_BC308(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_BA1F8(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_B8F44(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_BB554(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_BA318(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_BD76C(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_BC56C(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_D2D08(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_D1DD4(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_D4568(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_D3788(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_D3588(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_D2F08(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_D5224(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_D4CD8(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_DC5E8(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_DBBE4(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_DEA24(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_DC708(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_DFF6C(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_DF93C(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_DF81C(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_DF2BC(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_CF18C(void* obj, void* mgr, s32 arg);
extern "C" void* fn_1_CC288(void* mem, void* mgr, void* obj);
extern "C" void* fn_1_C62F0(void* mgr, s32 arg);
extern "C" void* fn_1_C6748(void* mgr, void* obj);
extern "C" void* fn_1_C709C(void* mgr, s32 arg);
extern "C" void* fn_1_C7560(void* mgr, void* obj);
extern "C" void* fn_1_C9D9C(void* mgr, s32 arg);
extern "C" void* fn_1_CA0E0(void* mgr, void* obj);
extern "C" void* fn_1_CA86C(void* mgr, s32 arg);
extern "C" void* fn_1_CAB40(void* mgr, void* obj);
extern "C" void* fn_1_C4A0C(void* mgr, s32 arg);
extern "C" void* fn_1_C4DCC(void* mgr, void* obj);
extern "C" void* fn_1_C582C(void* mgr, s32 arg);
extern "C" void* fn_1_C5BC8(void* mgr, void* obj);
extern "C" void* fn_1_C7CD4(void* mgr, s32 arg);
extern "C" void* fn_1_C8138(void* mgr, void* obj);
extern "C" void* fn_1_C8770(void* mgr, s32 arg);
extern "C" void* fn_1_C8AB4(void* mgr, void* obj);
extern "C" void* fn_1_C9264(void* mgr, s32 arg);
extern "C" void* fn_1_C94D0(void* mgr, void* obj);

// Two-stage factory: obj = F1(alloc s1, mgr, arg); obj->+0x1C = F2(alloc s2, mgr, obj).
#define TWO(s1, F1, s2, F2)                                  \
    do {                                                     \
        obj = VALLOC(mgr, s1);                               \
        if (obj) obj = F1(obj, mgr, arg2);                   \
        r = VALLOC(mgr, s2);                                 \
        if (r) r = F2(r, mgr, obj);                          \
        P(obj, 0x1C) = r;                                    \
        return obj;                                          \
    } while (0)

// One-stage factory: obj = F1(mgr, arg); obj->+0x1C = F2(mgr, obj).
#define ONE(F1, F2)                                          \
    do {                                                     \
        obj = F1(mgr, arg2);                                 \
        P(obj, 0x1C) = F2(mgr, obj);                         \
        return obj;                                          \
    } while (0)

extern "C" void fn_1_398B8(u8* self) {
    fn_1_38944(self);
    fn_1_39848(self);
    P(self, 0x15C) = 0;
    B(self, 0x158) = 0;
}

extern "C" void fn_1_398F4(void* unused, s32 v) {
    u8* p = (u8*)lbl_1_bss_B834;
    S(p, 0x8) = v;
    if (S(p, 0xC) == -1) return;
    S(p, 0xC) = -1;
}

extern "C" void fn_1_3991C(void) {
    u8* p = (u8*)lbl_1_bss_B834;
    S(p, 0x8) = 0;
    if (S(p, 0xC) == -1) return;
    S(p, 0xC) = -1;
}

extern "C" void* fn_1_39948(void* unused, s32 code, s32 arg2) {
    void* obj;
    void* r;
    void* mgr;
    if (lbl_1_bss_12C5C == 0) return 0;
    mgr = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    u8 k = (u8)code;
    if (k > 0x33) return 0;
    switch (k) {
    case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07:
    case 0x08: case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: case 0x0E:
    case 0x0F: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
    case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A:
        obj = VALLOC(mgr, 0xE0);
        if (obj) obj = fn_1_61418(obj, mgr, arg2);
        r = VALLOC(mgr, 0xD20);
        if (r) r = fn_1_58768(r, mgr, obj, code);
        P(obj, 0x1C) = r;
        return obj;
    case 0x26: TWO(0x80, fn_1_BEB44, 0x44, fn_1_BD94C);
    case 0x27: TWO(0x70, fn_1_BC188, 0x44, fn_1_BC308);
    case 0x24: TWO(0x70, fn_1_BA1F8, 0x48, fn_1_B8F44);
    case 0x25: TWO(0x80, fn_1_BB554, 0x4C, fn_1_BA318);
    case 0x28: TWO(0x80, fn_1_BD76C, 0x64, fn_1_BC56C);
    case 0x22: TWO(0xA0, fn_1_D2D08, 0x18, fn_1_D1DD4);
    case 0x29: TWO(0xC0, fn_1_D4568, 0x18, fn_1_D3788);
    case 0x1B: TWO(0xA0, fn_1_D3588, 0x18, fn_1_D2F08);
    case 0x1C: TWO(0x90, fn_1_D5224, 0x18, fn_1_D4CD8);
    case 0x1D: TWO(0x90, fn_1_DC5E8, 0x18, fn_1_DBBE4);
    case 0x1E: TWO(0xB0, fn_1_DEA24, 0x2C, fn_1_DC708);
    case 0x1F: TWO(0xA0, fn_1_DFF6C, 0x18, fn_1_DF93C);
    case 0x20: TWO(0x90, fn_1_DF81C, 0x18, fn_1_DF2BC);
    case 0x2A: ONE(fn_1_C62F0, fn_1_C6748);
    case 0x2B: ONE(fn_1_C709C, fn_1_C7560);
    case 0x2C: ONE(fn_1_C9D9C, fn_1_CA0E0);
    case 0x2D: ONE(fn_1_CA86C, fn_1_CAB40);
    case 0x2E: ONE(fn_1_C4A0C, fn_1_C4DCC);
    case 0x2F: ONE(fn_1_C582C, fn_1_C5BC8);
    case 0x30: ONE(fn_1_C7CD4, fn_1_C8138);
    case 0x31: ONE(fn_1_C8770, fn_1_C8AB4);
    case 0x32: ONE(fn_1_C9264, fn_1_C94D0);
    case 0x33: TWO(0x44, fn_1_CF18C, 0x78, fn_1_CC288);
    default: return 0;
    }
}

extern "C" void fn_1_3A13C(void* unused, u8* obj) {
    u8* sub = (u8*)P(obj, 0x1C);
    ((FnV)P(P(sub, 0x4), 0xC))(sub);
    ((FnV)P(P(obj, 0x4), 0x18))(obj);
}

extern "C" void fn_1_3A18C(void* unused, u8* obj) {
    fn_1_4E2E4(lbl_1_bss_12C5C, P(obj, 0x1C));
}

extern "C" void fn_1_3A1BC(void* unused, u8* obj) {
    if (lbl_1_bss_12C5C != 0) fn_1_4E350(lbl_1_bss_12C5C, P(obj, 0x1C));
}

extern "C" void fn_1_3A1F4(void* unused, u8* obj) {
    switch (*(u16*)(obj + 0x8)) {
    case 1:
        ((FnV)P(P(obj, 0x4), 0xC))(obj);
        return;
    case 4:
        ((FnV)P(P(obj, 0x4), 0xC))(obj);
        return;
    default:
        if (lbl_1_bss_12C5C != 0) fn_1_4E584(lbl_1_bss_12C5C, obj);
        return;
    }
}

extern "C" void* fn_1_3A274(void* unused, s32 flag) {
    void* obj;
    void* mgr;
    void* r;
    u8 k = (u8)flag;
    if (k >= 0x15 && k <= 0x18) {
        obj = fn_1_A7E8(lbl_1_bss_28B0);
        r = VALLOC(obj, 0x14);
        if (r) r = fn_1_2A8A8(r, obj, flag);
        return r;
    }
    if (k == 3) {
        mgr = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
        r = VALLOC(mgr, 0x10);
        if (r) r = fn_1_29CE8(r, mgr);
        return r;
    }
    if (k == 2) {
        mgr = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
        r = VALLOC(mgr, 0x10);
        if (r) r = fn_1_29790(r, mgr);
        return r;
    }
    if (lbl_1_bss_12C5C != 0) return fn_1_4E5B8(lbl_1_bss_12C5C, flag);
    return 0;
}

// Not on the card's list: the unit's splits range runs to 0x3A494, so this
// function must be in the object too. Moves a free node (M+0xC sentinel) to
// the tail of the active list (M+0x8) and stores item in it, or calls
// item's vtable slot 0x14 when the list is full.
extern "C" void fn_1_3A3D8(void* unused, u8* item) {
    u8* q = (u8*)P(lbl_1_bss_B834, 0x164);
    u8* m = (u8*)P(q, 0x4);
    if ((u32)S(m, 0x14) < (u32)S(m, 0x18)) {
        u8* x = (u8*)P(m, 0xC);
        P(m, 0xC) = P(x, 0x0);
        u8* y = (u8*)P(m, 0xC);
        P(y, 0x4) = P(x, 0x4);
        P(P(y, 0x4), 0x0) = y;
        P(x, 0x8) = item;
        P(x, 0x0) = P(m, 0x8);
        P(x, 0x4) = P(P(m, 0x8), 0x4);
        P(P(P(m, 0x8), 0x4), 0x0) = x;
        P(P(m, 0x8), 0x4) = x;
        P(m, 0x8) = x;
        S(m, 0x14) = S(m, 0x14) + 1;
    } else {
        ((FnV)P(P(item, 0x4), 0x14))(item);
    }
}
