// main_rel unit .text 0xE285C..0xE2DCC (weapons, class cold).
//
// fn_1_E285C is the setup routine of the owner object: it builds the
// sub-object array at +4 (fn_1_E2DCC ctor, 8 x 0xD4), stores two refcounted
// handles at +0x6A4 (manager) and +0x6A8 (display list), queries a set of
// pool objects through their vtables and fills the list, then releases every
// temporary it took. The retail code reads the global pointers lbl_1_bss_730
// and lbl_802408D8 and the string literal at lbl_1_data_127B8.
//
// Handles are refcounted: the count sits at +4 and fn_800590E4 frees the
// object when the low 23 bits of the decremented count reach zero.
//
// shortcut: the string literal "gfx/sfx/strace.png" is a C literal, retail
// reads it from a REL data symbol (same bytes), upgrade only when a
// matching unit owns lbl_1_data_127B8.

typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;

typedef void (*VSlotI)(void* self, s32 a);
typedef void (*VSlotP)(void* self, void* a);
typedef void (*VSlotII)(void* self, s32 a, s32 b);
typedef void (*VSlot3)(void* self, s32 a, s32 b, s32 c);
typedef void (*VSlot4)(void* self, void* a, s32 b, s32 c, s32 d);
typedef u8 (*VSlotStr)(void* self, const char* s);

// Virtual slot call: byte offset off in the vtable of obj, typed as T.
#define VFN(T, obj, off) (*(T*)(*(char**)(obj) + (off)))

extern "C" {

extern void* lbl_1_bss_730;
extern void* lbl_1_bss_4604;
extern void* lbl_802408D8;

void fn_1_E2DCC(void* self);
void fn_1_E2F74(void* self);
void fn_80007024(void* dst, void (*ctor)(void*), void (*dtor)(void*), int size, int count);
void fn_800590E4(void* obj);
void fn_1_105C0(void** out, void* holder);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_8005B9F8(void* list, void* value);
void* fn_80089144(void* pool);
void* fn_80089F80(void* pool);
void* fn_8008CC54(void* pool);
void* fn_8009001C(void* pool, s32 flags, s32 mask);
void fn_80097578(void* self, void* value, s32 index);
void* fn_80097A64(void* pool);
void* fn_80098284(void* pool);
void* fn_8009ACD8(void* pool);
void* fn_800CC6E4(void* pool);
void* fn_800F5AD0(void* pool);
void* fn_80111DA8(void* pool);
void fn_80112E94(void* a, void* b);

static void addref(void* obj) {
    if (obj != 0)
        *(u32*)((char*)obj + 4) += 1;
}

static void release_ref(void* obj) {
    if (obj != 0) {
        u32 count = *(u32*)((char*)obj + 4) - 1;
        *(u32*)((char*)obj + 4) = count;
        if ((count & 0x7FFFFF) == 0)
            fn_800590E4(obj);
    }
}

void* fn_1_E285C(void* self, void* allocator) {
    char* p = (char*)self;
    void* sp8;
    void* sp10;
    void* sp18;
    void* sp1C;
    void* sp20;
    void* sp24;
    void* sp28;
    void* sp2C;
    void* sp30;
    void* spC;
    s32 flags;

    *(void**)(p + 0) = allocator;
    fn_80007024(p + 4, fn_1_E2DCC, 0, 0xD4, 8);
    *(void**)(p + 0x6A4) = 0;
    *(void**)(p + 0x6A8) = 0;
    release_ref(*(void**)(p + 0x6A4));  // always NULL here; kept for retail's inlined release

    void* pool = *(void**)((char*)lbl_1_bss_730 + 0x64);
    char* mgr = (char*)fn_800F5AD0(pool);
    *(void**)(p + 0x6A4) = mgr;

    sp30 = fn_8008CC54(pool);
    VFN(VSlotI, sp30, 0x74)(sp30, 0);
    fn_8005B9F8(*(void**)(mgr + 0x20), sp30);

    sp2C = fn_80089F80(pool);
    VFN(VSlotI, sp2C, 0x74)(sp2C, 1);
    fn_8005B9F8(*(void**)(mgr + 0x20), sp2C);

    sp28 = fn_80089144(pool);
    VFN(VSlotI, sp28, 0x78)(sp28, 5);
    VFN(VSlotI, sp28, 0x74)(sp28, 4);
    fn_8005B9F8(*(void**)(mgr + 0x20), sp28);

    sp24 = fn_8009ACD8(pool);
    VFN(VSlotI, sp24, 0x74)(sp24, 1);
    fn_8005B9F8(*(void**)(mgr + 0x20), sp24);

    sp20 = fn_800CC6E4(pool);
    sp1C = fn_80097A64(pool);
    if (VFN(VSlotStr, sp20, 0x78)(sp20, "gfx/sfx/strace.png")) {
        VFN(VSlotI, sp1C, 0x7C)(sp1C, 1);
        VFN(VSlotI, sp1C, 0x80)(sp1C, 1);
        *(s32*)((char*)sp1C + 0x3C) = 1;
        fn_80097578(sp1C, sp20, 0);
    }

    sp18 = fn_80098284(pool);
    VFN(VSlotP, sp18, 0x78)(sp18, sp1C);
    fn_8005B9F8(*(void**)(mgr + 0x20), sp18);

    // The stack word ends up as 0x10005; the call itself gets 5 and 5.
    flags = 0x10005;
    sp10 = fn_8009001C(pool, 5, 5);
    VFN(VSlot4, sp10, 0x74)(sp10, &flags, 0x108, 4, 0);
    VFN(VSlot3, sp10, 0x90)(sp10, 4, 0x42, 0);
    for (s32 i = 0; i < 0x42; i++)
        VFN(VSlotII, sp10, 0x94)(sp10, i, 4);

    spC = fn_80111DA8(pool);
    fn_8005B9F8(*(void**)((char*)spC + 0x20), sp10);

    void* list = *(void**)((char*)sp10 + 0xC);
    addref(list);
    release_ref(*(void**)(p + 0x6A8));
    *(void**)(p + 0x6A8) = list;
    fn_80112E94(*(void**)(p + 0x6A4), spC);

    fn_1_105C0(&sp8, lbl_1_bss_4604);
    void* who = sp8;
    if (!(who != 0 && fn_8005A5AC(who, lbl_802408D8)))
        who = 0;
    fn_80112E94(who, *(void**)(p + 0x6A4));
    release_ref(sp8);

    for (s32 off = 0, n = 8; n != 0; n--, off += 0xD4) {
        u32* w = (u32*)(p + off);
        w[2] = 0;
        w[3] = 0;
        w[4] = 0;
        w[5] = 0;
    }

    fn_1_E2F74(p);

    release_ref(spC);
    release_ref(sp10);
    release_ref(sp18);
    release_ref(sp1C);
    release_ref(sp20);
    release_ref(sp24);
    release_ref(sp28);
    release_ref(sp2C);
    release_ref(sp30);
    return self;
}

}  // extern "C"
