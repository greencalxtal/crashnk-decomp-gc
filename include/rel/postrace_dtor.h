// Shared by the post-race screen destructors in rel 0x1307C4-0x132270.
// Names are placeholders; vtable pointer at +4, refcounts in the low 23 bits.
#ifndef POSTRACE_DTOR_H
#define POSTRACE_DTOR_H

typedef unsigned int u32;
typedef signed int s32;

#define NULL 0

struct Ref {
    void* vtbl;
    u32 refs;
};

struct Item;

// Owner of an item; method at vtable offset 0x2C releases it.
struct Pool {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free_(Item* item);
};

struct Item {
    Pool* pool;
    virtual void destroy(s32 flag); // vtable pointer at +4
};

extern "C" void fn_800590E4(void* p);
extern "C" void fn_80006E00(void* p); // operator delete
extern "C" char lbl_1_data_17A2C[];
extern "C" char lbl_1_data_179EC[];

static inline void release(Ref* obj) {
    if (obj != NULL) {
        obj->refs = obj->refs - 1;
        if ((obj->refs & 0x7FFFFF) == 0) {
            fn_800590E4(obj);
        }
    }
}

static inline void clearRef(Ref** ref) {
    release(*ref);
    *ref = NULL;
}

static inline void refDtor(Ref** ref) {
    if (ref != NULL) {
        release(*ref);
    }
}

static inline void destroyItem(Item* item) {
    item->destroy(-1);
    item->pool->free_(item);
}

static inline void dropItem(Item* item) {
    if (item != NULL) {
        destroyItem(item);
    }
}

static inline void clearItem(Item** item) {
    if (*item != NULL) {
        destroyItem(*item);
        *item = NULL;
    }
}

struct Elem {
    void* unk0;
    void* vtbl;
    char pad8[0x20];
    Ref* unk28;
    Ref* unk2C;
    Ref* unk30;
    Ref* unk34;
    Item* unk38;
    union {
        Ref* unk3C;
        Item* item3C;
    };
    char pad40[8];
    Ref* unk48; // only in the class with vtable lbl_1_data_1784C
};

static inline void rootDtor(Elem* self) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_17A2C;
    }
}

// Class with vtable lbl_1_data_179EC.
static inline void midDtor(Elem* self) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_179EC;
        clearRef(&self->unk28);
        clearRef(&self->unk2C);
        refDtor(&self->unk3C);
        refDtor(&self->unk2C);
        refDtor(&self->unk28);
        rootDtor(self);
    }
}

#endif
