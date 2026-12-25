// main_rel unit .text 0x7E75C-0x7EDC0
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Meta {
    u8 pad0[0x24];
    u32 flags; // 0x24
};

struct RefObj {
    s32 unk0;
    s32 refs; // 0x04
};

struct Array {
    u8 pad0[8];
    s32 count;    // 0x08
    s32 capacity; // 0x0C
    void* data;   // 0x10
};

struct List {
    u8 pad0[8];
    Array* array; // 0x08
};

struct Owner {
    u8 pad0[0x14];
    void* refList; // 0x14
};

struct Game {
    s32 unk0;
    Owner* owner; // 0x04
};

struct Spawn {
    s32 kind; // 0x00
    f32 v[7]; // 0x04
};

struct Entry {
    f32 v[7];
    u8 flag; // 0x1C
};

struct Self {
    u8 pad0[0x38];
    s32 count;     // 0x38
    Spawn* spawns; // 0x3C
};

extern "C" Game* lbl_1_bss_2C318;
extern "C" Meta* lbl_1_bss_4A1B8;
extern "C" Meta* lbl_1_bss_4A1D0;
extern "C" Meta* lbl_1_bss_4A1E8;
extern "C" Meta* lbl_1_bss_4A204;
extern "C" void* lbl_1_data_EA68;
extern "C" void fn_1_1914B0();
extern "C" void fn_1_1921BC();
extern "C" void fn_1_192ED4();
extern "C" void fn_1_193BE0();
extern "C" void fn_1_196DCC(Owner* owner, Meta* meta, u8 flag);
extern "C" List* fn_1_196CF0(Owner* owner, Meta* meta, s32 c);
extern "C" u8 fn_8005A5AC(void* obj, Meta* meta);
extern "C" void* fn_8005A8B4(Owner* owner);
extern "C" RefObj* fn_1_1913B4(void* pool);
extern "C" RefObj* fn_1_1920C0(void* pool);
extern "C" RefObj* fn_1_192DD8(void* pool);
extern "C" RefObj* fn_1_193AE4(void* pool);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void fn_800282F4(Array* array, s32 count, s32 elementSize);
extern "C" void fn_800590E4(void* p);

struct Ref {
    RefObj* p;
    Ref(RefObj* o) : p(o) {}
    ~Ref() {
        if (p) {
            p->refs--;
            if (!(p->refs & 0x7FFFFF)) {
                fn_800590E4(p);
            }
        }
    }
};

extern "C" void fn_1_7E75C(void* self) {
    Owner* owner = lbl_1_bss_2C318->owner;
    if (!lbl_1_bss_4A1E8 || !(lbl_1_bss_4A1E8->flags & 4)) {
        fn_1_192ED4();
    }
    fn_1_196DCC(owner, lbl_1_bss_4A1E8, 0);
    if (!lbl_1_bss_4A204 || !(lbl_1_bss_4A204->flags & 4)) {
        fn_1_193BE0();
    }
    fn_1_196DCC(owner, lbl_1_bss_4A204, 0);
    if (!lbl_1_bss_4A1D0 || !(lbl_1_bss_4A1D0->flags & 4)) {
        fn_1_1921BC();
    }
    fn_1_196DCC(owner, lbl_1_bss_4A1D0, 0);
    if (!lbl_1_bss_4A1B8 || !(lbl_1_bss_4A1B8->flags & 4)) {
        fn_1_1914B0();
    }
    fn_1_196DCC(owner, lbl_1_bss_4A1B8, 0);

    Ref a(fn_1_192DD8(fn_8005A8B4(owner)));
    fn_8005B9F8(owner->refList, a.p);
    Ref b(fn_1_193AE4(fn_8005A8B4(owner)));
    fn_8005B9F8(owner->refList, b.p);
    Ref c(fn_1_1920C0(fn_8005A8B4(owner)));
    fn_8005B9F8(owner->refList, c.p);
    Ref d(fn_1_1913B4(fn_8005A8B4(owner)));
    fn_8005B9F8(owner->refList, d.p);
}

static inline List* Find(Owner* owner, Meta* meta) {
    List* list = fn_1_196CF0(owner, meta, 0);
    if (list && fn_8005A5AC(list, meta)) {
        return list;
    }
    return 0;
}

// Reserves one element at the end of the array and returns its index.
static inline s32 Grow(Array* a, s32 elementSize) {
    s32 n = a->count;
    if (n < a->capacity) {
        a->count = n + 1;
    } else {
        fn_800282F4(a, n + 1, elementSize);
    }
    return n;
}

extern "C" void fn_1_7E988(Self* self) {
    Spawn* s = self->spawns;
    Owner* owner = lbl_1_bss_2C318->owner;
    List* listA = Find(owner, lbl_1_bss_4A1E8);
    List* listB = Find(owner, lbl_1_bss_4A204);
    List* listC = Find(owner, lbl_1_bss_4A1D0);
    List* listD = Find(owner, lbl_1_bss_4A1B8);
    s32 count = self->count;
    s32 kindA;
    s32 kindD;
    for (s32 i = 0; i < count; i++, s++) {
        switch (s->kind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            switch (s->kind) {
            case 1:
                kindA = 1;
                break;
            case 2:
                kindA = 0;
                break;
            case 3:
                kindA = 6;
                break;
            case 4:
                kindA = 7;
                break;
            case 5:
                kindA = 8;
                break;
            }
            Array* a = listA->array;
            Spawn v = *s;
            v.kind = kindA;
            s32 n = Grow(a, 0x20);
            ((Spawn*)a->data)[n] = v;
            Array* b = listB->array;
            n = Grow(b, 4);
            ((void**)b->data)[n] = lbl_1_data_EA68;
            break;
        }
        case 6: {
            Array* a = listC->array;
            Entry e;
            for (s32 k = 0; k < 7; k++) {
                e.v[k] = s->v[k];
            }
            e.flag = 0;
            s32 n = Grow(a, 0x20);
            Entry* out = &((Entry*)a->data)[n];
            for (s32 k = 0; k < 7; k++) {
                out->v[k] = e.v[k];
            }
            out->flag = 0;
            break;
        }
        case 7:
        case 8:
        case 9: {
            switch (s->kind) {
            case 7:
                kindD = 1;
                break;
            case 8:
                kindD = 2;
                break;
            case 9:
                kindD = 5;
                break;
            }
            Array* a = listD->array;
            Spawn v = *s;
            v.kind = kindD;
            s32 n = Grow(a, 0x20);
            ((Spawn*)a->data)[n] = v;
            break;
        }
        }
    }
}
