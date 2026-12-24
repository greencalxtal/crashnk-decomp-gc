// Engine unit .text 0x801100C8..0x801109BC: an object that swaps one pair of
// entries for another in two lists, plus the unit's static initialiser.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct List {
    igU8 _00[8];
    igS32 count;      // 0x08
    igU8 _0C[4];
    igObject** data;  // 0x10
};

struct Lists {
    igU8 _00[8];
    igS32 count;      // 0x08
    igU8 _0C[4];
    List** data;      // 0x10
};

struct Image {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void v58(igS32 value); // 0x58
    virtual void v22(); virtual void v23();
};

struct Owner {
    igU8 _00[0x2C];
    float _2C;
    igU8 _30[4];
    void* _34;
    igU8 _38[4];
    igU8 _3C;
    igU8 _3D[3];
    Lists* _40;
    Lists* _44;
    igU8 _48[4];
    Image* _4C;
    Image* _50;
    Image* _54;
    igU8 _58[0x64 - 0x58];
    Image* _64;
    Image* _68;
    Image* _6C;
    igU8 _70[4];
    igU8 _74;
    igU8 _75[3];
    void* _78;
    igU8 _7C[8];
    igU8 _84;
};

/* A __register_global_object node followed by the handle it destroys. */
struct Slot {
    igU8 node[0xC];
    igObject* handle;
};

extern "C" {
extern Slot lbl_802403B0[]; /* preceded by 0x46C bytes of other statics */
extern const float lbl_801E7C18;
void* fn_8009768C(void* self, igS32 index);
void fn_800CC1CC(void* image, void* src, igS32 format, igU16 width, igU16 height);
void __register_global_object(void* object, void* dtor, void* node);
void fn_801109BC();
void fn_80110A30();
void fn_80110AA4();
}

#define BSS ((char*)lbl_802403B0)
#define HANDLE(off) (*(igObject**)(BSS + (off)))

extern "C" void fn_801100C8(Owner* self, float value) {
    self->_2C = value;
    self->_74 = (igU8)(igS32)(lbl_801E7C18 * value);
}

extern "C" void fn_801100F4(Owner* self) {
    void* image = fn_8009768C(self->_78, 0);
    igU8 value = self->_74;
    fn_800CC1CC(image, &value, 0, 1, 1);
    (*(void (***)(void*))self->_78)[0x64 / 4](self->_78);
}

/* Replaces the entry equal to `from` by `to`. */
static inline void replace(List* list, igObject* from, igObject* to) {
    igS32 index;
    for (index = 0; index < list->count; index++) {
        if (from == list->data[index])
            break;
    }
    if (index >= list->count)
        index = -1;
    if (to)
        to->addRef();
    /* shortcut: as retail, the entry is released even when index is -1. */
    if (list->data[index])
        list->data[index]->release();
    if (list->count && index >= 0 && index < list->count)
        list->data[index] = to;
}

extern "C" void fn_80110158(Owner* self, igU8 state) {
    if (!self->_3C)
        return;
    if (self->_84 == state)
        return;
    if (!self->_34)
        return;
    if (self->_40->count != 1)
        return;
    List* a = self->_40->data[0];
    List* b = self->_44->data[0];
    if (state) {
        replace(a, HANDLE(0x488), HANDLE(0x4A8));
        replace(b, HANDLE(0x488), HANDLE(0x4A8));
        replace(a, HANDLE(0x498), HANDLE(0x4B8));
        replace(b, HANDLE(0x498), HANDLE(0x4B8));
        *(igS32*)((char*)self->_6C + 0xC) = 0x1A;
        self->_64->v58(5);
        self->_68->v58(5);
        self->_6C->v58(5);
        self->_4C->v58(6);
        self->_50->v58(6);
        self->_54->v58(6);
    } else {
        replace(a, HANDLE(0x4A8), HANDLE(0x488));
        replace(b, HANDLE(0x4A8), HANDLE(0x488));
        replace(a, HANDLE(0x4B8), HANDLE(0x498));
        replace(b, HANDLE(0x4B8), HANDLE(0x498));
        *(igS32*)((char*)self->_6C + 0xC) = 0x12;
        self->_64->v58(1);
        self->_68->v58(1);
        self->_6C->v58(1);
        self->_4C->v58(2);
        self->_50->v58(2);
        self->_54->v58(2);
    }
    self->_84 = state;
}

extern "C" igU8 fn_801108AC(Owner* self) {
    return self->_84;
}

extern "C" void fn_801108B4() {
    HANDLE(0x478) = 0;
    __register_global_object(&HANDLE(0x478), (void*)fn_80110AA4, BSS + 0x46C);
    HANDLE(0x488) = 0;
    __register_global_object(&HANDLE(0x488), (void*)fn_80110A30, BSS + 0x47C);
    HANDLE(0x498) = 0;
    __register_global_object(&HANDLE(0x498), (void*)fn_80110A30, BSS + 0x48C);
    HANDLE(0x4A8) = 0;
    __register_global_object(&HANDLE(0x4A8), (void*)fn_80110A30, BSS + 0x49C);
    HANDLE(0x4B8) = 0;
    __register_global_object(&HANDLE(0x4B8), (void*)fn_80110A30, BSS + 0x4AC);
    HANDLE(0x4C8) = 0;
    __register_global_object(&HANDLE(0x4C8), (void*)fn_801109BC, BSS + 0x4BC);
}
