// REL unit .text 0x7B8EC..0x7C30C: AI difficulty controller (self).
//
// fn_1_7B8EC  destructor: resets the vtable pair at +0xC/+4, runs fn_1_7BF30,
//             deletes the sub-objects at +0x50..+0x20 through their own vtable
//             and their owner's free slot (vtable +0x2C), empties and frees the
//             three node lists at +0x18/+0x14/+0x10, runs fn_1_AE80C on the +4
//             base and frees self (fn_80006E00) when the delete flag (s16) > 0.
// fn_1_7BEB4  runs the eleven sub-object init calls on self.
// fn_1_7BF30  clears the byte flags +0x24/+0x25 and calls fn_1_7CA80.
// fn_1_7BF5C  per-frame update: dispatches the current event id (via
//             lbl_1_bss_84C0) to the first sub-object (+0x40,+0x48,+0x38,...)
//             that accepts it; or, before the controller is armed, resets the
//             sub-objects once and arms it from the three objects found by
//             fn_1_196CF0 (type-checked with fn_8005A5AC).
//
// EQUIVALENT (docs/EQUIVALENT.md): offsets, calls and control flow were read
// from retail (build/GCNE7D/main_rel/asm/auto/tu_07b330.s); names are local.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

#define U8(p, o) (*(u8*)((char*)(p) + (o)))
#define S32(p, o) (*(s32*)((char*)(p) + (o)))
#define PTR(p, o) (*(void**)((char*)(p) + (o)))

struct Node {
    Node* next;  // 0x0
    Node* prev;  // 0x4
    void* val;   // 0x8
};
struct It {
    Node* n;
};
struct List {
    void** owner;  // 0x0 (vtable slot 0x2C frees a block)
    void* sentinel;  // 0x4
    Node* first;  // 0x8
    Node* freeHead;  // 0xC
    s32 pad;  // 0x10
    s32 size;  // 0x14
};

extern "C" {
extern char* lbl_1_bss_84C0;
extern char* lbl_1_bss_27C0;
extern char* lbl_1_bss_2C318;
extern void* lbl_1_bss_4A248;
extern void* lbl_1_bss_4929C;
extern char lbl_1_data_E980[];

void fn_1_77854(It* out, List* l);  // begin
void fn_1_77848(It* out, List* l);  // end
void fn_1_7BF30(void* self);
void fn_1_7CA80(void* self);
void fn_1_AE80C(void* obj, s32 a);
void fn_80006E00(void* obj);
u8 fn_8005A5AC(void* obj, void* meta);
void* fn_1_196CF0(void* a, void* meta, s32 c);
void fn_1_75348(void* a, void* b, void* c, void* d);
void fn_1_7CDBC(void* self);
void fn_1_7C844(void* self);

void fn_1_75E70(void*);
void fn_1_76CA4(void*);
void fn_1_7730C(void*);
void fn_1_779E4(void*);
void fn_1_77E04(void*);
void fn_1_788E4(void*);
void fn_1_78DC8(void*);
void fn_1_7975C(void*);
void fn_1_7A38C(void*);
void fn_1_7A878(void*);
void fn_1_7AF5C(void*);

u8 fn_1_7900C(void*, u32);
void fn_1_79020(void*);
u8 fn_1_7A570(void*, u32);
void fn_1_7A584(void*, void*);
u8 fn_1_780A0(void*, u32);
void fn_1_780B4(void*, void*, void*, void*);
u8 fn_1_78A68(void*, u32);
void fn_1_78A7C(void*, void*);
u8 fn_1_77B40(void*, u32);
void fn_1_77B54(void*, void*);
u8 fn_1_7990C(void*, u32);
void fn_1_79920(void*, void*, void*, void*);
u8 fn_1_775D4(void*, u32);
void fn_1_775E8(void*, void*, void*);
u8 fn_1_7B21C(void*, u32);
void fn_1_7B230(void*, void*);
void fn_1_75ED8(void*);
void fn_1_77428(void*);
void fn_1_77A4C(void*);
void fn_1_77E6C(void*);
void fn_1_7894C(void*);
void fn_1_78E30(void*);
void fn_1_797C4(void*);
void fn_1_7A3F4(void*);
void fn_1_7A8E0(void*);
void fn_1_7B070(void*);

void* fn_1_7B8EC(void* self, s16 flag);
void fn_1_7BEB4(void* self);
void fn_1_7BF30(void* self);
void fn_1_7BF5C(void* self);
}

typedef void (*Fn1)(void*);
typedef void (*Fn2)(void*, void*);
typedef void (*FnDel)(void*, s32);

static inline void freeBlock(void* owner, void* blk) {
    ((Fn2)(*(void***)owner)[0x2C / 4])(owner, blk);
}

// delete of an object whose vtable pointer lives at +0xC (slot 0x1C)
static inline void deleteC(void* obj) {
    void* owner = *(void**)obj;
    ((FnDel)(*(void***)((char*)obj + 0xC))[0x1C / 4])(obj, -1);
    freeBlock(owner, obj);
}
// same, vtable pointer at +4 (slot 8)
static inline void delete4(void* obj) {
    void* owner = *(void**)obj;
    ((FnDel)(*(void***)((char*)obj + 4))[0x8 / 4])(obj, -1);
    freeBlock(owner, obj);
}

// unlink n and put it on the list's free chain (head at freeHead)
static inline void listErase(List* l, Node* n) {
    if (n == l->first) l->first = n->next;
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = l->freeHead;
    n->prev = l->freeHead->prev;
    l->freeHead->prev->next = n;
    l->freeHead->prev = n;
    l->freeHead = n;
    l->size--;
}

static inline Node* listBegin(List* l) {
    It it;
    fn_1_77854(&it, l);
    return it.n;
}

static inline Node* listEnd(List* l) {
    It it;
    fn_1_77848(&it, l);
    return it.n;
}

static inline void listClear(List* l) {
    Node* it = listBegin(l);
    while (it != listEnd(l)) {
        Node* n = it;
        if (n == listEnd(l)) continue;  // back to the loop test, as retail
        it = it->next;
        listErase(l, n);
    }
}

void* fn_1_7B8EC(void* self, s16 flag) {
    if (self) {
        PTR(self, 0xC) = lbl_1_data_E980;
        PTR(self, 0x4) = lbl_1_data_E980 + 8;
        fn_1_7BF30(self);
        deleteC(PTR(self, 0x50));
        delete4(PTR(self, 0x4C));
        deleteC(PTR(self, 0x48));
        deleteC(PTR(self, 0x44));
        deleteC(PTR(self, 0x40));
        deleteC(PTR(self, 0x3C));
        deleteC(PTR(self, 0x38));
        deleteC(PTR(self, 0x34));
        deleteC(PTR(self, 0x30));
        delete4(PTR(self, 0x2C));
        delete4(PTR(self, 0x28));
        List* l = (List*)PTR(self, 0x18);
        if (l) {
            listClear(l);
            freeBlock(l->owner, l->sentinel);
        }
        freeBlock(l->owner, l);
        l = (List*)PTR(self, 0x14);
        if (l) {
            listClear(l);
            freeBlock(l->owner, l->sentinel);
        }
        freeBlock(l->owner, l);
        l = (List*)PTR(self, 0x10);
        if (l) {
            listClear(l);
            freeBlock(l->owner, l->sentinel);
        }
        freeBlock(l->owner, l);
        delete4(PTR(self, 0x20));
        fn_1_AE80C((char*)self + 4, 0);
        if (flag > 0) fn_80006E00(self);
    }
    return self;
}

void fn_1_7BEB4(void* self) {
    fn_1_75E70(self);
    fn_1_76CA4(self);
    fn_1_7730C(self);
    fn_1_779E4(self);
    fn_1_77E04(self);
    fn_1_788E4(self);
    fn_1_78DC8(self);
    fn_1_7975C(self);
    fn_1_7A38C(self);
    fn_1_7A878(self);
    fn_1_7AF5C(self);
}

void fn_1_7BF30(void* self) {
    U8(self, 0x24) = 0;
    U8(self, 0x25) = 0;
    fn_1_7CA80(self);
}

// dynamic_cast-like: object of the type `meta`, or null
static inline void* castTo(void* p) {
    if (p && !fn_8005A5AC(p, lbl_1_bss_4929C)) p = 0;
    return p;
}

void fn_1_7BF5C(void* self) {
    if (U8(self, 0x24)) {
        u32 id = *(u32*)(*(char**)(lbl_1_bss_84C0 + 0x10) + 0xC);
        if (fn_1_7900C(PTR(self, 0x40), id)) {
            fn_1_79020(PTR(self, 0x40));
            return;
        }
        if (U8(self, 0x54)) return;
        if (fn_1_7A570(PTR(self, 0x48), id)) {
            fn_1_7A584(PTR(self, 0x48), PTR(self, 0x10));
        } else if (fn_1_780A0(PTR(self, 0x38), id)) {
            fn_1_780B4(PTR(self, 0x38), PTR(self, 0x10), PTR(self, 0x14), PTR(self, 0x18));
        } else if (fn_1_78A68(PTR(self, 0x3C), id)) {
            fn_1_78A7C(PTR(self, 0x3C), PTR(self, 0x10));
        } else if (fn_1_77B40(PTR(self, 0x34), id)) {
            fn_1_77B54(PTR(self, 0x34), PTR(self, 0x10));
        } else if (fn_1_7990C(PTR(self, 0x44), id)) {
            fn_1_79920(PTR(self, 0x44), PTR(self, 0x10), PTR(self, 0x14), PTR(self, 0x18));
        } else if (fn_1_775D4(PTR(self, 0x30), id)) {
            fn_1_775E8(PTR(self, 0x30), PTR(self, 0x10), PTR(self, 0x2C));
        } else if (fn_1_7B21C(PTR(self, 0x50), id)) {
            fn_1_7B230(PTR(self, 0x50), PTR(self, 0x10));
        }
        if (U8(self, 0x55) && id > 100) {
            if (S32(lbl_1_bss_27C0, 0x60)) fn_1_7CDBC(self);
            U8(self, 0x55) = 0;
        }
    } else {
        U8(self, 0x54) = (S32(lbl_1_bss_27C0, 0x54) == 0 && S32(lbl_1_bss_27C0, 0x58) == 4);
        if (!U8(self, 0x25)) {
            fn_1_75ED8(PTR(self, 0x28));
            ((Fn1)(*(void***)((char*)PTR(self, 0x2C) + 4))[0xC / 4])(PTR(self, 0x2C));
            fn_1_77428(PTR(self, 0x30));
            fn_1_77A4C(PTR(self, 0x34));
            fn_1_77E6C(PTR(self, 0x38));
            fn_1_7894C(PTR(self, 0x3C));
            fn_1_78E30(PTR(self, 0x40));
            fn_1_797C4(PTR(self, 0x44));
            fn_1_7A3F4(PTR(self, 0x48));
            fn_1_7A8E0(PTR(self, 0x4C));
            fn_1_7B070(PTR(self, 0x50));
            U8(self, 0x25) = 1;
        }
        void* root = PTR(lbl_1_bss_2C318, 4);
        if (!root) return;
        void* p = fn_1_196CF0(root, lbl_1_bss_4A248, 0);
        if (p && !fn_8005A5AC(p, lbl_1_bss_4A248)) p = 0;
        if (!p) return;
        void* a = castTo(PTR(PTR(PTR(p, 8), 0x10), 0));
        void* b = castTo(PTR(PTR(PTR(p, 8), 0x10), 4));
        void* c = castTo(PTR(PTR(PTR(p, 8), 0x10), 8));
        if (a && c && b) {
            fn_1_75348(PTR(self, 0x20), a, c, b);
            fn_1_7C844(self);
            U8(self, 0x24) = 1;
        }
    }
}
