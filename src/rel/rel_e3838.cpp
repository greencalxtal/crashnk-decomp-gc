// REL unit .text 0xE3838..0xE42A4 (HUD): (re)creates the HUD's scene objects
// and hooks them up. Names are placeholders: only offsets, virtual slots and
// callees are taken from the retail disassembly (auto/tu_0e37f4.s).
//
// EQUIVALENT, not matching.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Obj {
    void** vt;  // 0x00
    s32 refs;   // 0x04
};

struct Hud {
    u8 pad0[0x498];
    Obj* scene;    // 0x498
    u8 pad49c[4];
    u8 ready;      // 0x4A0
    u8 pad4a1[0x550 - 0x4A1];
    Obj* f550;     // 0x550
    Obj* f554;     // 0x554
    Obj* f558;     // 0x558
    Obj* f55c;     // 0x55C
    Obj* f560;     // 0x560
    Obj* f564;     // 0x564
    Obj* f568;     // 0x568
    Obj* f56c;     // 0x56C
    Obj* f570;     // 0x570
    Obj* child[7]; // 0x574
};

#define PTR(o, off) (*(void**)((u8*)(o) + (off)))

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_4604;
extern "C" void* lbl_1_bss_4A4EC;
extern "C" void* lbl_8023EBE8;
extern "C" void* lbl_802396C8;
extern "C" u8 lbl_1_data_13074[];
extern "C" const f32 lbl_1_rodata_15970;
extern "C" const f32 lbl_1_rodata_15974;

extern "C" void fn_800590E4(void* o);
extern "C" Obj* fn_8014D4B8(void* pool);
extern "C" Obj* fn_80149234(void* pool);
extern "C" Obj* fn_80148DC0(void* pool);
extern "C" Obj* fn_1_1988AC(void* pool);
extern "C" Obj* fn_80149AFC(void* pool);
extern "C" void fn_801483D8(Obj* a, Obj* b);
extern "C" void fn_80148368(Obj* a, Obj* b);
extern "C" void fn_80148448(Obj* a, Obj* b);
extern "C" void fn_801484B8(Obj* a);
extern "C" void fn_8014B2FC(Obj* a, Obj* b);
extern "C" Obj* fn_800F5AD0(void* pool);
extern "C" Obj* fn_8012DE5C(void* pool);
extern "C" Obj* fn_1_20A420(void* pool);
extern "C" void fn_80112E94(Obj* parent, Obj* child);
extern "C" u8 fn_8005A5AC(void* obj, void* type);
extern "C" void fn_1_198818(void* node, Obj* child);
extern "C" Obj* fn_8009D340(void* pool);
extern "C" void fn_1_10598(Obj** out, void* holder);
extern "C" void fn_8005B9F8(void* owner, void* obj);
extern "C" Obj* fn_8009ACD8(void* pool);
extern "C" Obj* fn_80089F80(void* pool);
extern "C" Obj* fn_8008C8E0(void* pool);
extern "C" void* fn_1_F765C(void* name);
extern "C" void fn_80098398();

static inline void Release(Obj* o) {
    if (o != 0) {
        o->refs--;
        if ((o->refs & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

// Scoped reference: retail keeps these on the stack and releases on scope exit.
struct HudRef {
    Obj* p;
    HudRef() : p(0) {}
    ~HudRef() { Release(p); }
};

static inline void* Cast(void* o, void* type) {
    if (o != 0 && fn_8005A5AC(o, type)) {
        return o;
    }
    return 0;
}

typedef void (*SetFn)(Obj*, Obj*);
typedef void (*FlagFn)(Obj*, s32);
typedef Obj* (*GetFn)(Obj*);
typedef void* (*ItemFn)(Obj*, s32);
typedef void (*QueryFn)(Obj*, s32*, s32*, s32*, s32*);
typedef void (*RectFn)(Obj*, s32, s32, s32, s32, f32, f32);
typedef void (*SizeFn)(Obj*, s32, s32);

#define VCALL(o, off, type) ((type)(o)->vt[(off) / 4])

static inline void SetFresh(Obj* target, void* pool) {
    HudRef t;
    t.p = fn_800F5AD0(pool);
    VCALL(target, 0x74, SetFn)(target, t.p);
}

static inline void* Item(Obj* target) {
    return Cast(VCALL(target, 0x54, ItemFn)(target, 0), lbl_8023EBE8);
}

static inline void AddSettings(Obj* target, Obj* a, Obj* b, Obj* c) {
    void* node = Item(target);
    fn_8005B9F8(PTR(node, 0x20), a);
    fn_8005B9F8(PTR(node, 0x20), b);
    fn_8005B9F8(PTR(node, 0x20), c);
}

extern "C" void fn_1_E3838(Hud* self) {
    void* pool = PTR(lbl_1_bss_730, 0x70);
    s32 i;

    Release(self->scene);
    self->scene = fn_8014D4B8(pool);

    {
        HudRef a, b, c;

        // Retail releases each still-null local before filling it.
        Release(a.p);
        a.p = fn_80149234(pool);
        Release(c.p);
        c.p = fn_80148DC0(pool);
        Release(b.p);
        b.p = fn_1_1988AC(pool);
        Release(self->f550);
        self->f550 = fn_80149AFC(pool);
        fn_801483D8(self->f550, a.p);
        fn_80148368(self->f550, c.p);
        fn_80148448(self->f550, b.p);
        fn_801484B8(self->f550);
        fn_8014B2FC(self->scene, self->f550);
        self->ready = 1;
    }

    Release(self->f554);
    self->f554 = fn_800F5AD0(pool);
    Release(self->f558);
    self->f558 = fn_8012DE5C(pool);
    Release(self->f55c);
    self->f55c = fn_8012DE5C(pool);
    Release(self->f560);
    self->f560 = fn_8012DE5C(pool);
    Release(self->f564);
    self->f564 = fn_8012DE5C(pool);
    Release(self->f568);
    self->f568 = fn_8012DE5C(pool);
    Release(self->f56c);
    self->f56c = fn_8012DE5C(pool);
    Release(self->f570);
    self->f570 = fn_8012DE5C(pool);

    HudRef root;
    root.p = fn_1_20A420(pool);
    fn_80112E94(self->f554, root.p);
    self->child[0] = self->f564;
    self->child[1] = self->f558;
    self->child[2] = self->f56c;
    self->child[3] = self->f568;
    self->child[4] = self->f55c;
    self->child[5] = self->f560;
    self->child[6] = self->f570;
    for (i = 0; i < 7; i++) {
        fn_80112E94(root.p, self->child[i]);
    }

    {
        HudRef t;
        Release(t.p);
        t.p = fn_800F5AD0(pool);
        VCALL(self->f564, 0x74, SetFn)(self->f564, t.p);
    }
    SetFresh(self->f568, pool);
    SetFresh(self->f560, pool);
    SetFresh(self->f56c, pool);
    SetFresh(self->f570, pool);

    {
        Obj* group = self->f554;
        fn_1_198818(Cast(PTR(self->f550, 0x14), lbl_1_bss_4A4EC), group);
    }

    {
        HudRef viewport;
        Obj* device;
        s32 x, y, w, h;

        viewport.p = fn_8009D340(pool);
        {
            HudRef ref;
            fn_1_10598(&ref.p, lbl_1_bss_4604);
            device = VCALL(ref.p, 0x8C, GetFn)(ref.p);
            VCALL(device, 0x2D8, QueryFn)(device, &x, &y, &w, &h);
        }
        VCALL(viewport.p, 0x74, RectFn)(viewport.p, x, y, w, h, lbl_1_rodata_15970, lbl_1_rodata_15974);
        fn_8005B9F8(PTR(Item(self->f56c), 0x20), viewport.p);
    }

    {
        HudRef s0, s1, s2;
        void* node;
        void* list;

        Release(s0.p);
        s0.p = fn_8009ACD8(pool);
        VCALL(s0.p, 0x74, FlagFn)(s0.p, 1);
        Release(s1.p);
        s1.p = fn_80089F80(pool);
        VCALL(s1.p, 0x74, FlagFn)(s1.p, 1);
        Release(s2.p);
        s2.p = fn_8008C8E0(pool);
        VCALL(s2.p, 0x74, FlagFn)(s2.p, 0);

        AddSettings(self->f564, s0.p, s1.p, s2.p);
        AddSettings(self->f568, s0.p, s1.p, s2.p);

        node = Item(self->f560);
        fn_8005B9F8(PTR(node, 0x20), s0.p);
        fn_8005B9F8(PTR(node, 0x20), s1.p);
        fn_8005B9F8(PTR(node, 0x20), s2.p);

        // Attach the first object of the loaded file that passes the type test.
        list = PTR(fn_1_F765C(lbl_1_data_13074), 0x14);
        for (i = 0; i < *(s32*)((u8*)list + 8); i++) {
            void* item = ((void**)PTR(list, 0x10))[i];
            if (lbl_802396C8 == 0 || !(*(u32*)((u8*)lbl_802396C8 + 0x24) & 4)) {
                fn_80098398();
            }
            if (fn_8005A5AC(item, lbl_802396C8)) {
                fn_8005B9F8(PTR(node, 0x20), ((void**)PTR(list, 0x10))[i]);
                break;
            }
        }
    }

    VCALL(self->scene, 0x74, SizeFn)(self->scene, 640, 480);
}
