// ig unit .text 0x8011EF28-0x8011F838 (2 functions): field setup of the planar
// shadow class and the render state of its shared objects.

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80240E60;
extern char lbl_8021A158[];
extern void* lbl_80239528;
extern void* lbl_80239598;
extern void* lbl_802408B8;
extern void* lbl_802392C8;
extern void* lbl_80239D50;
extern void* lbl_80239380;
extern void* lbl_80239668;
extern igU8 lbl_80240E98[];
extern igU8 lbl_80241318[];

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* context);
void fn_800AEF1C(void* field, float* vector);
void* fn_80097A64(void* pool);
void* fn_800CC6E4(void* pool);
void fn_80097578(void* self, void* value, igS32 index);
void* fn_800AE070(void* vector, igS32 format);
}

struct Field {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    igU8 flag;   /* 0x34 */
    igU8 _35[3];
    void* value; /* 0x38 */
};

/* Default object, created on first use from the engine context. */
static inline void* shared(void*& global) {
    if (!global)
        global = fn_800575B0(lbl_802329D0->_34);
    return global;
}

extern "C" void fn_8011EF28() {
    igMetaObject* meta = lbl_80240E60;
    char* const base = lbl_8021A158;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x38, 0xD);

    Field* field = (Field*)fn_80056674(meta, n);
    field->value = shared(lbl_80239528);
    field->flag = 1;

    field = (Field*)fn_80056674(meta, n + 1);
    field->value = shared(lbl_80239598);
    field->flag = 1;

    void* f = fn_80056674(meta, n + 2);
    float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
    fn_800AEF1C(f, up);

    f = fn_80056674(meta, n + 3);
    float unit[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    fn_800AEF1C(f, unit);

    field = (Field*)fn_80056674(meta, n + 6);
    field->value = shared(lbl_80239598);
    field->flag = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 7);
    field->value = shared(lbl_802408B8);
    field->flag = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 8);
    field->value = shared(lbl_802392C8);
    field->flag = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 9);
    field->value = shared(lbl_80239D50);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 10);
    field->value = shared(lbl_80239D50);
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 11);
    field->value = shared(lbl_80239380);
    field->flag = 1;
    field->_26 = 0;

    field = (Field*)fn_80056674(meta, n + 12);
    field->value = shared(lbl_80239668);
    field->flag = 1;
    field->_26 = 0;

    fn_80056738(meta, base + 0x11C, base + 0x150, base + 0x184, n);
}

struct State : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58(igS32 a); /* 0x58 */
    virtual void v5C();
    virtual void v60();
    virtual void v64(igS32 a); /* 0x64 */
    virtual void v68(igS32 a); /* 0x68 */
    virtual void v6C(igS32 a); /* 0x6C */
    virtual void v70();        /* 0x70 */
    virtual void v74(igS32 a); /* 0x74 */
    virtual void v78(igS32 a); /* 0x78 */
    virtual void v7C(igS32 a); /* 0x7C */
    virtual void v80(igS32 a); /* 0x80 */
    igS32 _08;
    igS32 _0C;
};

/* Same slot 0x78 with another argument type. */
struct PointerState : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78(void* a);
};

struct FloatState : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78(float a);
};

struct Constant : igObject {
    igU8 _08[4];
    igS32 _0C;
    float color[4]; /* 0x10 */
    igU8 _20[0x3C - 0x20];
    void* _3C;
};

struct Holder : igObject {
    igU8 _08[0x34 - 0x08];
    igU8* _34;
};

/* The static objects of the unit: lbl_80241318 follows lbl_80240E98 and the
 * retail code reaches it from the same base register. */
#define SLOT(T, off) (*(T**)(lbl_80241318 + ((off) - 0x480)))

extern "C" void fn_8011F318() {
    SLOT(State, 0x4DC)->v58(0);
    State* tmp = (State*)fn_80097A64(0);
    SLOT(PointerState, 0x4DC)->v78(tmp);
    Holder* obj = (Holder*)fn_800CC6E4(0);
    fn_80097578(tmp, obj, 0);
    State* state = (State*)obj;
    state->v64(1);
    state->v68(1);
    state->v6C(5);
    state->v70();
    igU8* pixel = obj->_34;
    pixel[0] = 0xFF;
    pixel[1] = 0xFF;
    pixel[2] = 0xFF;
    tmp->v74(0);
    tmp->v78(0);
    tmp->v7C(0);
    tmp->v80(0);
    if (obj)
        obj->release();
    if (tmp)
        tmp->release();

    SLOT(State, 0x484)->v58(0);
    SLOT(State, 0x484)->v74(1);
    SLOT(State, 0x488)->v58(1);
    SLOT(State, 0x488)->v74(1);
    SLOT(State, 0x48C)->v58(0);
    SLOT(State, 0x48C)->v74(0);
    SLOT(State, 0x4A0)->v74(0);
    SLOT(State, 0x4BC)->v74(0);
    SLOT(State, 0x490)->v74(0);
    SLOT(State, 0x490)->v78(2);
    SLOT(State, 0x494)->v74(1);
    SLOT(State, 0x494)->v78(1);
    SLOT(State, 0x498)->v74(1);
    SLOT(State, 0x49C)->v74(0);

    float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float one[4];
    SLOT(Constant, 0x4B0)->_0C = 1;
    SLOT(Constant, 0x4B8)->_0C = 1;
    one[0] = one[1] = one[2] = one[3] = 1.0f;
    Constant* c = SLOT(Constant, 0x4B0);
    c->color[0] = one[0];
    c->color[1] = one[1];
    c->color[2] = one[2];
    c->color[3] = one[3];
    c->_3C = fn_800AE070(one, 1);
    c = SLOT(Constant, 0x4B4);
    c->color[0] = zero[0];
    c->color[1] = zero[1];
    c->color[2] = zero[2];
    c->color[3] = zero[3];
    c->_3C = fn_800AE070(zero, 1);
    SLOT(Constant, 0x4B4)->_0C = 1;

    SLOT(State, 0x4C0)->v74(1);
    SLOT(State, 0x4C0)->v58(0);
    SLOT(State, 0x4C4)->v74(1);
    SLOT(State, 0x4C4)->v58(1);
    SLOT(State, 0x4C8)->_0C = 1;
    SLOT(State, 0x4C8)->v58(0);
    SLOT(State, 0x4CC)->_0C = 1;
    SLOT(State, 0x4CC)->v58(1);
    SLOT(State, 0x4D0)->v74(1);
    SLOT(State, 0x4D0)->v58(0);
    SLOT(State, 0x4D4)->v74(1);
    SLOT(State, 0x4D4)->v58(1);
    SLOT(State, 0x4A4)->v74(4);
    SLOT(FloatState, 0x4A4)->v78(0.01f);
    SLOT(State, 0x4A8)->v74(1);
    SLOT(State, 0x4D8)->v74(0);
}
