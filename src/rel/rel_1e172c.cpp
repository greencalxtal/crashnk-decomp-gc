// REL unit .text 0x1E172C..0x1E1A90 (+ .ctors word): alpha-interpolator
// list rebuild helpers (called from rel_1e0b24's fn_1_1E0F98/fn_1_1E0B24)
// and the TU static initializer. fn_1_1E172C appends the masked +0x20
// targets of list2C to list30->items[arg1]; fn_1_1E17E0 walks list2C and
// stores list30->items[arg1] element i through each holder at +0x20 when
// its +8 count is positive; fn_1_1E18B4 rebuilds the tail list from
// list30->items[0] through fn_1_1DFB34, filtering with fn_8005A4DC /
// fn_8005A5AC. fn_1_1E1A20 stores the float limits into the shared pool
// and registers the global object. Call arguments were verified against
// the retail disassembly (the m2c draft drops several first arguments).
// Type and member names are placeholders.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, loads and
// stores; GC/2.7 keeps the rebuild locals in registers where retail
// homes them in stack slots, and schedules the static initializer
// address materialisations differently.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
};

struct Holder {
    u8 pad00[8];
    s32 count8;       // +0x08
    u8 pad0C[4];
    void** ptr10;     // +0x10
};

struct Item {
    u8 pad00[0x20];
    Holder* holder20; // +0x20
};

struct Self {
    u8 pad00[0x2C];
    List* list2C;     // +0x2C
    List* list30;     // +0x30
};

extern "C" {
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
Rt* fn_8005A4DC(void* item, int one);
void fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* item);
void fn_800281F0(void* self, int a, int size);
Rt* fn_1_1DFB34();
void fn_1_111B4();
void __register_global_object(void* a, void* b, void* c);
extern void* lbl_80239380;
extern u8 lbl_1_bss_551A8[];
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}


extern "C" void fn_1_1E172C(Self* arg0, s32 arg1) {
    void* dest = arg0->list30->items[arg1];
    s32 n = arg0->list2C->count;
    for (int i = 0; i < n; i++) {
        Item* item = (Item*)arg0->list2C->items[i];
        void* var = *(void**)item->holder20->ptr10;
        void* node = 0;
        if (var && fn_8005A5AC(var, lbl_80239380) != 0)
            node = var;
        fn_8005B9F8(dest, node);
    }
}

extern "C" void fn_1_1E17E0(Self* arg0, s32 arg1) {
    List* dest = (List*)arg0->list30->items[arg1];
    s32 n = arg0->list2C->count;
    for (int i = 0; i < n; i++) {
        Item* item = (Item*)arg0->list2C->items[i];
        Rt* elem = (Rt*)dest->items[i];
        Holder* holder = item->holder20;
        keepRef(elem);
        Rt* old = *(Rt**)holder->ptr10;
        releaseRef(old);
        if (holder->count8 != 0 && holder->count8 > 0)
            *(void**)holder->ptr10 = elem;
    }
}

extern "C" void fn_1_1E18B4(Self* arg0) {
    Rt* spC = 0;
    List* src = (List*)arg0->list30->items[0];
    fn_8005A8B4(arg0);
    Rt* sp8 = fn_1_1DFB34();
    fn_8005B9F8(arg0->list30, sp8);
    if (*(s32*)((char*)src + 0xC) >= *(s32*)((char*)sp8 + 8))
        fn_800281F0(sp8, *(s32*)((char*)src + 0xC), 4);
    s32 n = src->count;
    for (int i = 0; i < n; i++) {
        Rt* var = fn_8005A4DC(src->items[i], 1);
        Rt* node = 0;
        if (var && fn_8005A5AC(var, lbl_80239380) != 0)
            node = var;
        keepRef(node);
        releaseRef(spC);
        spC = node;
        fn_8005B9F8(sp8, node);
    }
    releaseRef(sp8);
    releaseRef(spC);
}

extern "C" void fn_1_1E1A20() {
    u8* pool = lbl_1_bss_551A8;
    float* fpool = (float*)(pool + 824);
    fpool[0] = *(float*)__float_epsilon;
    fpool[1] = *(float*)__float_max;
    fpool[2] = *(float*)__float_min;
    *(u32*)(pool + 880) = 0;
    __register_global_object(pool + 880, (void*)fn_1_111B4, pool + 868);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1E1A20;
#pragma force_active off
