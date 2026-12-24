// main_rel unit .text 0x4CCA8-0x4D9CC: constructor of the front-end object.
#include "global.h"

class Allocator {
public:
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free(void* p);
};

// Object returned by fn_1_138698: slot 0x5C.
class Widget {
public:
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void show(s32 on);
};

struct PtrArray {
    Allocator* allocator;
    void* data;
    s32 capacity;
    s32 count;
    s32 f10;
};

struct Node {
    Node* next;
    Node* prev;
    s32 f8;
    s32 fC;
    u8 f10;
};

struct NodeList {
    Allocator* allocator;
    Node* nodes;
    Node* head;
    Node* freeHead;
    Node* sentinel;
    s32 count;
    s32 capacity;
    s32 fAC[4];
};

struct SmallNode {
    SmallNode* next;
    SmallNode* prev;
    s32 value;
};

struct SmallList {
    Allocator* allocator;
    SmallNode* nodes;
    SmallNode* head;
    SmallNode* freeHead;
    SmallNode* sentinel;
    s32 count;
    s32 capacity;
};

struct Box {
    Allocator* allocator;
    SmallList* list;
};

struct Slot {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    void* object;
};

struct FrontEnd {
    Allocator* allocator;    // 0x00
    Box* box;                // 0x04
    void* f08;               // 0x08
    Widget* widgetA;         // 0x0C
    Widget* widgetB;         // 0x10
    void* f14;               // 0x14
    void* f18;               // 0x18
    Slot slots[4];           // 0x1C
    s32 f6C;                 // 0x6C
    u8 pad70[8];             // 0x70
    u8 f78;                  // 0x78
    PtrArray array;          // 0x7C
    NodeList list;           // 0x90
    void* fBC;               // 0xBC
};

struct SinkA {
    Allocator* allocator;
    const void* vtable;
    u16 f8;
    u16 fA;
    u8 fC;
};

// Table passed to fn_1_201734: a "loaded" flag and 14 floats.
struct Defaults {
    u8 loaded;
    f32 v[14];
};

struct Table {
    Allocator* allocator;
};

struct Ref {
    void* vtable;
    u32 refs;
};

extern "C" {
extern void* lbl_1_bss_84C0;
extern char* lbl_1_bss_28B0;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_4AD4;
extern void* lbl_1_bss_B834;
extern void* lbl_1_bss_3A794;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_23B84;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_46584;
extern void* lbl_1_bss_C50C;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_48F78;
extern void* lbl_1_bss_1330C;
extern void* lbl_1_bss_E78;
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1D54[];
extern char lbl_1_data_AC3C[];
extern char lbl_1_data_AB58[];
extern char lbl_1_data_AB6C[];
extern u8 lbl_1_data_2EAD8;
extern u8 lbl_1_data_2EEC0;
extern f32 lbl_1_data_2248;
extern u8 lbl_1_bss_5AE38;
extern u8 lbl_1_bss_5F628;
extern u8 lbl_1_bss_5F608;
extern u8 lbl_1_bss_5A1F0;
extern u8 lbl_1_bss_5551C;
extern u8 lbl_1_bss_5EB50;
extern u8 lbl_1_bss_5A1E8;
extern u8 lbl_1_bss_59A58;
extern u8 lbl_1_bss_5F8F8;
extern u8 lbl_1_bss_5F659;
extern const f32 lbl_1_rodata_14558;
extern const f32 lbl_1_rodata_1455C;
extern const f32 lbl_1_rodata_14560;
extern const f32 lbl_1_rodata_14564;
extern const f32 lbl_1_rodata_14568;
extern const f32 lbl_1_rodata_1456C;
extern const f32 lbl_1_rodata_14570;
extern const f32 lbl_1_rodata_14574;
extern const f32 lbl_1_rodata_14578;
extern const f32 lbl_1_rodata_1457C;
extern const f32 lbl_1_rodata_14580;
extern const f32 lbl_1_rodata_14584;
extern const f32 lbl_1_rodata_14588;
extern const f32 lbl_1_rodata_1458C;
extern const f32 lbl_1_rodata_14590;
extern const f32 lbl_1_rodata_14594;
extern const f32 lbl_1_rodata_14598;
extern const f32 lbl_1_rodata_1459C;

void* fn_1_258D0(void* holder);
void fn_1_25AA0(void* p);
void fn_1_A7F0(void* p);
void* fn_1_51B40(void* mem, Allocator* allocator);
void* fn_1_5185C(Allocator* allocator);
void fn_1_106B0(void* self);
void fn_1_11358(void* self);
s32 fn_1_AE5EC(s32 a);
void fn_1_10BC8(void* self, s32 name);
void fn_1_1073C(void* self, s32 value);
void* fn_1_13754(void* mem, Allocator* allocator);
void fn_1_138C8(void* self);
void fn_1_105C0(Ref** out, void* holder);
void fn_1_38E74(void* self, Ref* ref);
void fn_800590E4(void* p);
void* fn_1_E285C(void* mem, Allocator* allocator);
void fn_1_1DC39C(void);
u8 fn_1_1DD040(s32 v);
void fn_1_1DCE6C(void);
void fn_1_20910(void* list, s32 arg);
Widget* fn_1_138698(Allocator* allocator, s32 a, s32 b);
void fn_1_E77CC(void* hud);
void fn_1_E477C(void* hud, u8 state);
void* fn_1_A1E5C(void* mem, Allocator* allocator);
void fn_1_69060(void* obj, s32 flag);
void fn_1_110730(void* self);
void* fn_1_3B6C8(void* mem, Allocator* allocator);
void fn_1_102EA0(void* self);
void fn_1_20C18(void* self);
void fn_1_20B64(void* self);
void fn_1_169A48(void* self, s32 arg);
void fn_1_169A00(void* self, void* sink);
s32 fn_1_206508(f32 a, f32 b, f32 c);
void fn_1_DAB4(s32 mode);
void* fn_1_4FE94(void* mem, Allocator* allocator);
void fn_1_50238(void* self);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
Table* fn_1_6EE4(void* registry, char* name);
f32 fn_1_1798B0(Table* table, s32 row, s32 col);
void fn_1_179630(Table* table, s32 flags);
s32 fn_1_201734(void* arg);
void* fn_1_1061B0(void* mem, const char* name, f32 x, f32 y, f32 z);
}

#define AT(p, T, off) (*(T*)((char*)(p) + (off)))
#define SINGLETON(ptr, size, ctor)                      \
    if (ptr == 0) {                                     \
        void* mem = allocator->alloc(size);             \
        if (mem != 0) {                                 \
            mem = ctor(mem, allocator);                 \
        }                                               \
        ptr = mem;                                      \
    }

static inline void InitArray(PtrArray* a, Allocator* allocator) {
    a->allocator = allocator;
    a->capacity = 16;
    a->count = 0;
    a->f10 = 0;
    a->data = a->allocator->alloc(a->capacity * 4);
}

// Circular free list over nodes[1..capacity+1]; nodes[0] is the used-list sentinel.
static inline void InitNodes(NodeList* l, Allocator* allocator) {
    l->allocator = allocator;
    l->capacity = 16;
    l->count = 0;
    l->nodes = (Node*)l->allocator->alloc((l->capacity + 2) * sizeof(Node));
    l->sentinel = l->nodes;
    l->sentinel->next = l->sentinel;
    l->sentinel->prev = l->sentinel;
    l->head = l->sentinel;
    for (u32 i = 1; i < (u32)(l->capacity + 2); i++) {
        l->nodes[i].next = &l->nodes[i + 1];
        l->nodes[i].prev = &l->nodes[i - 1];
    }
    l->nodes[1].prev = &l->nodes[l->capacity + 1];
    l->nodes[l->capacity + 1].next = &l->nodes[1];
    l->freeHead = &l->nodes[1];
}

static inline void InitSmallList(SmallList* l, Allocator* allocator) {
    l->allocator = allocator;
    l->capacity = 0x80;
    l->count = 0;
    l->nodes = (SmallNode*)l->allocator->alloc((l->capacity + 2) * sizeof(SmallNode));
    l->sentinel = l->nodes;
    l->sentinel->next = l->sentinel;
    l->sentinel->prev = l->sentinel;
    l->head = l->sentinel;
    for (u32 i = 1; i < (u32)(l->capacity + 2); i++) {
        l->nodes[i].next = &l->nodes[i + 1];
        l->nodes[i].prev = &l->nodes[i - 1];
    }
    l->nodes[1].prev = &l->nodes[l->capacity + 1];
    l->nodes[l->capacity + 1].next = &l->nodes[1];
    l->freeHead = &l->nodes[1];
}

extern "C" FrontEnd* fn_1_4CCA8(FrontEnd* self, Allocator* allocator) {
    self->allocator = allocator;
    InitArray(&self->array, allocator);
    InitNodes(&self->list, allocator);
    self->list.fAC[0] = 0;
    self->list.fAC[1] = 0;
    self->list.fAC[2] = 0;
    self->list.fAC[3] = 0;
    for (s32 i = 0; i < 16; i++) {
        Node* n = self->list.freeHead;
        self->list.freeHead = n->next;
        self->list.freeHead->prev = n->prev;
        self->list.freeHead->prev->next = self->list.freeHead;
        n->f8 = 0;
        n->fC = 0;
        n->f10 = 1;
        n->next = self->list.head;
        n->prev = self->list.head->prev;
        self->list.head->prev->next = n;
        self->list.head->prev = n;
        self->list.head = n;
        self->list.count++;
    }

    fn_1_25AA0(fn_1_258D0(lbl_1_bss_84C0));
    if (AT(lbl_1_bss_28B0, u8, 0x80) != 0) {
        fn_1_A7F0(lbl_1_bss_28B0);
    }

    Box* box = (Box*)allocator->alloc(sizeof(Box));
    if (box != 0) {
        box->allocator = allocator;
        SmallList* list = (SmallList*)allocator->alloc(sizeof(SmallList));
        if (list != 0) {
            InitSmallList(list, allocator);
        }
        box->list = list;
    }
    self->box = box;

    void* obj = allocator->alloc(0x84);
    if (obj != 0) {
        obj = fn_1_51B40(obj, allocator);
    }
    self->f08 = obj;

    for (s32 p = 0; p < 4; p++) {
        self->slots[p].f0 = -1;
        self->slots[p].f4 = 0;
        self->slots[p].f8 = -1;
        self->slots[p].fC = 0;
        self->slots[p].object = fn_1_5185C(allocator);
    }
    self->f78 = 0;

    void* panel = lbl_1_bss_4604;
    fn_1_106B0(panel);
    fn_1_11358(panel);
    fn_1_10BC8(panel, fn_1_AE5EC(AT(lbl_1_bss_28B0, s32, 0x17C)));
    if (AT(lbl_1_bss_28B0, s32, 0x180) == 7) {
        fn_1_1073C(panel, AT(lbl_1_bss_28B0, s32, 0x4C));
    } else {
        fn_1_1073C(panel, 1);
    }

    SINGLETON(lbl_1_bss_4AD4, 0x248, fn_1_13754)
    self->f18 = lbl_1_bss_4AD4;
    fn_1_138C8(self->f18);

    {
        Ref* ref;
        fn_1_105C0(&ref, lbl_1_bss_4604);
        fn_1_38E74(lbl_1_bss_B834, ref);
        if (ref != 0) {
            if ((--ref->refs & 0x7FFFFF) == 0) {
                fn_800590E4(ref);
            }
        }
    }

    SINGLETON(lbl_1_bss_3A794, 0x6B0, fn_1_E285C)
    fn_1_1DC39C();
    if (fn_1_1DD040(AT(lbl_1_bss_28B0, s32, 0x17C)) != 0) {
        fn_1_1DCE6C();
    }
    fn_1_20910(lbl_1_bss_7178, 0);
    self->f6C = 0;
    self->widgetA = fn_1_138698(allocator, 0x10, 4);
    self->widgetA->show(0);
    self->widgetB = fn_1_138698(allocator, 0x10, 2);
    self->widgetB->show(0);
    fn_1_E77CC(lbl_1_bss_3AEC0);
    if (AT(lbl_1_bss_28B0, u8, 0x8C) != 0 || AT(lbl_1_bss_28B0, s32, 0x180) == 7) {
        fn_1_E477C(lbl_1_bss_3AEC0, 1);
    }
    if (AT(lbl_1_bss_28B0, u8, 0x80) == 0) {
        SINGLETON(lbl_1_bss_23B84, 4, fn_1_A1E5C)
    }
    fn_1_69060(lbl_1_bss_16CB0, 2);
    fn_1_110730(lbl_1_bss_46584);
    SINGLETON(lbl_1_bss_C50C, 0x67C, fn_1_3B6C8)
    self->f14 = lbl_1_bss_C50C;
    fn_1_102EA0(lbl_1_bss_43CDC);
    if (AT(lbl_1_bss_28B0, s32, 0x180) == 5) {
        fn_1_20C18(lbl_1_bss_7178);
    } else {
        fn_1_20B64(lbl_1_bss_7178);
    }
    fn_1_169A48(lbl_1_bss_48F78, 0);

    {
        Allocator* a = self->allocator;
        void* target = lbl_1_bss_48F78;
        u8 flag = AT(lbl_1_bss_28B0, u8, 0x8C);
        SinkA* sink = (SinkA*)a->alloc(sizeof(SinkA));
        if (sink != 0) {
            sink->allocator = a;
            sink->vtable = lbl_1_data_1D70;
            sink->f8 = 4;
            sink->vtable = lbl_1_data_1D54;
            sink->vtable = lbl_1_data_AC3C;
            sink->fC = flag;
        }
        fn_1_169A00(target, sink);
    }

    fn_1_206508(lbl_1_rodata_14558, lbl_1_rodata_1455C, lbl_1_rodata_14560);
    if (AT(lbl_1_bss_28B0, s32, 0x180) == 1) {
        fn_1_DAB4(AT(lbl_1_bss_28B0, s32, 0x184) == 7);
    }
    SINGLETON(lbl_1_bss_1330C, 0x30, fn_1_4FE94)
    fn_1_50238(lbl_1_bss_1330C);

    {
        char name[0x100];
        Defaults def;
        def.v[0] = lbl_1_rodata_14564;
        def.v[1] = lbl_1_rodata_14568;
        def.v[2] = lbl_1_rodata_1456C;
        def.v[3] = lbl_1_rodata_14570;
        def.v[4] = lbl_1_rodata_14574;
        def.v[5] = lbl_1_rodata_14578;
        def.v[6] = lbl_1_rodata_14564;
        def.v[7] = lbl_1_rodata_1457C;
        def.v[8] = lbl_1_rodata_14580;
        def.v[9] = lbl_1_rodata_14580;
        def.v[10] = lbl_1_rodata_14580;
        def.v[11] = lbl_1_rodata_14584;
        def.v[12] = lbl_1_rodata_1455C;
        def.v[13] = lbl_1_rodata_14588;
        fn_1_13A2DC(name, sizeof(name), lbl_1_data_AB58,
                    fn_1_AE5EC(AT(lbl_1_bss_28B0, s32, 0x17C)));
        Table* table = fn_1_6EE4(lbl_1_bss_E78, name);
        def.loaded = 0;
        if (table != 0) {
            if (AT(lbl_1_bss_B834, s32, 0x154) == 1) {
                def.loaded = 1;
                for (s32 row = 0; row < 14; row++) {
                    def.v[row] = fn_1_1798B0(table, row + 1, 0);
                }
            }
            fn_1_179630(table, -1);
            table->allocator->free(table);
        }
        fn_1_201734(&def);
    }

    lbl_1_data_2EAD8 = AT(lbl_1_bss_B834, s32, 0x154) == 1;
    lbl_1_bss_5AE38 = AT(lbl_1_bss_B834, s32, 0x154) > 1;
    lbl_1_bss_5F628 = AT(lbl_1_bss_B834, s32, 0x154) > 1;
    lbl_1_bss_5F608 = AT(lbl_1_bss_B834, s32, 0x154) > 1;
    lbl_1_bss_5A1F0 = AT(lbl_1_bss_B834, s32, 0x154) > 1;
    lbl_1_bss_5551C = AT(lbl_1_bss_B834, s32, 0x154) > 1;
    lbl_1_bss_5EB50 = AT(lbl_1_bss_B834, s32, 0x154) > 1;
    lbl_1_bss_5A1E8 = AT(lbl_1_bss_B834, s32, 0x154) > 1;
    lbl_1_data_2EEC0 = AT(lbl_1_bss_B834, s32, 0x154) > 1;
    lbl_1_bss_59A58 = AT(lbl_1_bss_B834, s32, 0x154) > 2;
    lbl_1_bss_5F8F8 = AT(lbl_1_bss_B834, s32, 0x154) > 1;
    lbl_1_bss_5F659 = AT(lbl_1_bss_B834, s32, 0x154) > 1;

    switch (AT(lbl_1_bss_B834, s32, 0x154)) {
    case 1:
        lbl_1_data_2248 = lbl_1_rodata_1458C;
        break;
    case 2:
        lbl_1_data_2248 = lbl_1_rodata_14580;
        break;
    case 3:
        lbl_1_data_2248 = lbl_1_rodata_14590;
        break;
    case 4:
        lbl_1_data_2248 = lbl_1_rodata_14594;
        break;
    }

    AT(AT(lbl_1_bss_84C0, void*, 0x10), s32, 0x40) = 0;
    void* mem = allocator->alloc(0x24);
    if (mem != 0) {
        mem = fn_1_1061B0(mem, lbl_1_data_AB6C, lbl_1_rodata_14598, lbl_1_rodata_1459C,
                          lbl_1_rodata_14564);
    }
    self->fBC = mem;
    return self;
}
