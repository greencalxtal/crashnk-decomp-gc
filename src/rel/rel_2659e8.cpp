// main_rel unit .text 0x2659E8-0x2660AC
// Havok per-body BV data cache ("BVData stats"): a listener at +8 of the
// object, a map from body to cached data at +0x1C and a map from shape key to
// shape data at +0x30.
#include "global.h"

struct Key2659 {
    u32 hash;
    u32 count;
    u32 extra;
};

// Fields of the hashed mesh shape.
struct Mesh2659 {
    u8 pad0[0x14];
    s32 numTriangles; // 0x14
    u32* indices;     // 0x18, three words per triangle
    u32 pad1C;
    u32 extra;        // 0x20
};

struct Del2659 {
    virtual ~Del2659();
};

struct Node2659 {
    Node2659* left;
    Node2659* right;
    u32 pad8;
    u32 key;          // 0x0C (Key2659 for the map at +0x30)
    void* buffer;     // 0x10
    void* object14;   // 0x14
    void* object18;   // 0x18
    Del2659* object1C; // 0x1C
    void* array20;    // 0x20
    u32 refs[5];      // 0x24
};

struct Pair2659 {
    void* first;
    u32 second;
};

struct Body2659 {
    u8 pad0[0x8];
    u32 listeners[1];  // 0x08: array header
    u32 count;         // 0x0C
    Pair2659* data;    // 0x10
};

struct Cache2659 {
    u8 pad0[0x1C];
    u8 bodyMap[0x14];  // 0x1C, sentinel at +0x20
    u8 keyMap[0x10];   // 0x30, sentinel at +0x34
    u32 stats[12];     // 0x40: hits/misses
};

extern "C" {
extern const char lbl_1_rodata_1A5D4[];
extern const char lbl_1_rodata_1A5E8[];
extern const char lbl_1_rodata_1A604[];
extern const char lbl_1_rodata_1A620[];
extern const char lbl_1_rodata_1A63C[];
extern const char lbl_1_rodata_1A658[];
extern const char lbl_1_rodata_1A674[];
extern const char lbl_1_rodata_1A690[];
extern const char lbl_1_rodata_1A6AC[];
extern const char lbl_1_rodata_1A6C8[];
extern const char lbl_1_rodata_1A6E4[];
extern const char lbl_1_rodata_1A700[];
extern const char lbl_1_rodata_1A718[];
void fn_1_2380DC(void* stream, const char* format, ...);
void fn_1_26675C(Node2659** out, void* map, void* key);
void fn_1_2667C0(Node2659** out, void* map, Key2659* key);
u32 fn_1_266624(void* map, Key2659* key);
void fn_1_265678(Cache2659* self, Mesh2659* mesh, void* data);
Pair2659* fn_1_97CE0(u32* array, Pair2659* pos);
void fn_1_236D24(void* p);
void fn_1_283538(void* p, int flag);
void* fn_1_266550(void* p, s16 flag);
void fn_1_266CF0(void* p, int flag);
void fn_1_236F64(void* p, int size, int tag);
}

// Byte i of an index word, counted from the least significant one.
#ifdef PORT
#define KEY_BYTE(word, i) ((s8)(*(word) >> ((i) * 8)))
#else
#define KEY_BYTE(word, i) (((const s8*)(word))[3 - (i)])
#endif

// Each index word is hashed low byte first, bytes sign extended.
static inline void makeKey(Key2659& key, const Mesh2659* mesh) {
    u32 hash = 0;
    const u32* word = mesh->indices;
    s32 n = mesh->numTriangles;
    while (n-- != 0) {
        for (int i = 0; i < 3; i++) {
            hash = (hash * 33 + KEY_BYTE(word, 0)) % 100000007;
            hash = (hash * 33 + KEY_BYTE(word, 1)) % 100000007;
            hash = (hash * 33 + KEY_BYTE(word, 2)) % 100000007;
            hash = (hash * 33 + KEY_BYTE(word, 3)) % 100000007;
            word++;
        }
    }
    key.hash = hash;
    key.count = mesh->numTriangles;
    key.extra = mesh->extra;
}

extern "C" u32 fn_1_2659E8(Cache2659* self, Mesh2659* mesh) {
    Node2659* it;
    fn_1_26675C(&it, self->bodyMap, &mesh);
    if (it != (Node2659*)(self->bodyMap + 4)) {
        return 1;
    }
    Key2659 key = {0, 0, 0};
    makeKey(key, mesh);
    Node2659* found;
    fn_1_2667C0(&found, self->keyMap, &key);
    if (found != (Node2659*)(self->keyMap + 4)) {
        self->stats[10]++;
        fn_1_265678(self, mesh, found->object18);
        delete (Del2659*)found->object18;
        fn_1_266624(self->keyMap, &key);
        return 1;
    }
    self->stats[11]++;
    return 0;
}

extern "C" u32 fn_1_265BA8(Cache2659* self, Mesh2659* mesh) {
    Key2659 key = {0, 0, 0};
    makeKey(key, mesh);
    return fn_1_266624(self->keyMap, &key);
}

extern "C" void fn_1_265CB8(Cache2659* self, void* stream) {
    if (stream == 0) {
        return;
    }
    fn_1_2380DC(stream, lbl_1_rodata_1A5D4);
    fn_1_2380DC(stream, lbl_1_rodata_1A5E8, self->stats[0]);
    fn_1_2380DC(stream, lbl_1_rodata_1A604, self->stats[1]);
    fn_1_2380DC(stream, lbl_1_rodata_1A620, self->stats[2]);
    fn_1_2380DC(stream, lbl_1_rodata_1A63C, self->stats[3]);
    fn_1_2380DC(stream, lbl_1_rodata_1A658, self->stats[4]);
    fn_1_2380DC(stream, lbl_1_rodata_1A674, self->stats[5]);
    fn_1_2380DC(stream, lbl_1_rodata_1A690, self->stats[6]);
    fn_1_2380DC(stream, lbl_1_rodata_1A6AC, self->stats[7]);
    fn_1_2380DC(stream, lbl_1_rodata_1A6C8, self->stats[8]);
    fn_1_2380DC(stream, lbl_1_rodata_1A6E4, self->stats[9]);
    fn_1_2380DC(stream, lbl_1_rodata_1A700, self->stats[10]);
    fn_1_2380DC(stream, lbl_1_rodata_1A718, self->stats[11]);
}

// Returns 2 when the body's entry holds nothing any more.
#pragma dont_inline on
extern "C" int fn_1_265E24(Cache2659* self, Body2659* body, int, int event) {
    switch (event) {
    case 1: {
        fn_1_265BA8(self, (Mesh2659*)body);
        void* listener = self;
        if (self != 0) {
            listener = (u8*)self + 8;
        }
        Pair2659* p = body->data;
        while (p < body->data + body->count) {
            if (p->first == listener) {
                p = fn_1_97CE0(body->listeners, p);
            } else {
                p++;
            }
        }
        Node2659* it;
        fn_1_26675C(&it, self->bodyMap, &body);
        if (it == (Node2659*)(self->bodyMap + 4)) {
            return 0;
        }
        fn_1_236D24(it->buffer);
        fn_1_283538(it->object14, 1);
        fn_1_266550(it->object18, 1);
        delete it->object1C;
        void* array = it->array20;
        if (array != 0) {
            fn_1_266CF0(array, 0);
            fn_1_236F64(array, 0xC, 0xE);
        }
        it->buffer = 0;
        it->object14 = 0;
        it->object18 = 0;
        it->object1C = 0;
        it->array20 = 0;
        if (it->refs[0] == 0 && it->refs[1] == 0 && it->refs[2] == 0 && it->refs[3] == 0
            && it->refs[4] == 0) {
            return 2;
        }
        break;
    }
    }
    return 0;
}
#pragma dont_inline reset

extern "C" {
extern char lbl_1_data_3CF0;
extern char lbl_1_data_34068;
extern char lbl_1_data_360FC;
extern char lbl_1_data_3612C;
void fn_1_2325D4(void* p);
void fn_1_266E30(void* map, void* a, void* b);
void fn_1_266EB0(void* map, void* a, void* b);
void* fn_1_236D64(u32 size, int tag);
void fn_1_280F28(void* p);
}

struct Sized2659 {
    u32 pad0;
    u32 size;
};

struct Head2659 {
    void* vtable;      // 0x00
    u32 size;          // 0x04
    void* listenerVt;  // 0x08
};

extern "C" void* fn_1_265FBC(void* self) {
    u8* b = (u8*)self;
    Head2659* head = (Head2659*)self;
    head->vtable = &lbl_1_data_3CF0;
    head->vtable = &lbl_1_data_34068;
    head->vtable = &lbl_1_data_360FC;
    fn_1_2325D4(b + 8);
    head->vtable = &lbl_1_data_3612C;
    head->listenerVt = &lbl_1_data_3612C + 0xC;
    u32 keyAlloc, keyCompare, bodyAlloc, bodyCompare; // empty comparator objects
    fn_1_266E30(b + 0x1C, &bodyCompare, &bodyAlloc);
    fn_1_266EB0(b + 0x30, &keyCompare, &keyAlloc);
    Sized2659* p = (Sized2659*)fn_1_236D64(0x30, 0x13);
    p->size = 0x30;
    if (p != 0) {
        fn_1_280F28(p);
    }
    *(void**)(b + 0x2C) = p;
    Cache2659* cache = (Cache2659*)self;
    cache->stats[0] = 0;
    cache->stats[1] = 0;
    cache->stats[2] = 0;
    cache->stats[3] = 0;
    cache->stats[4] = 0;
    cache->stats[5] = 0;
    cache->stats[6] = 0;
    cache->stats[7] = 0;
    cache->stats[8] = 0;
    cache->stats[9] = 0;
    cache->stats[10] = 0;
    cache->stats[11] = 0;
    return self;
}
