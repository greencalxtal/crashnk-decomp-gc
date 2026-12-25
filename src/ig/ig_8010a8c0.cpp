// ig unit .text 0x8010A8C0-0x8010B128: the environment map attribute (releases
// its shared objects, traverses its attribute lists, setters).

#include "ig/ig_object.h"

struct RefList : igContainer {
    igObject** _10;
    /* Release every element, zero the slots and empty the list. */
    void clear() {
        igS32 n = _08;
        for (igS32 i = 0; i < n; i++) {
            if (_10[i])
                _10[i]->release();
        }
        n = _08;
        for (igS32 i = 0; i < n; i++)
            _10[i] = 0;
        _08 = 0;
    }
};

struct Attr : igObject {
    short _08; /* attribute class id */
    short _0A; /* unit */
};

/* One attribute stack of the render context. */
struct AttrStack {
    igU8 _00[8];
    igS32 _08; /* count */
    igS32 _0C; /* capacity */
    Attr** _10;
    igU8 _14[4];
    igS32 _18;
    void (*_1C)(Attr* attr, void* arg);
};

struct StackTable {
    igU8 _00[0x10];
    AttrStack** _10;
};

struct RenderContext {
    igU8 _00[0x10];
    StackTable* _10;
    igU8 _14[0x30 - 0x14];
    void* _30;
    igU8 _34[0x44 - 0x34];
    igS32* _44; /* stack index per attribute class id */
};

struct Traversal {
    igU8 _00[0x20];
    void* _20;
    igU8 _24[0x34 - 0x24];
    RenderContext* _34;
    igU8 _38[0x44 - 0x38];
    void* _44;
};

struct Texture {
    igU8 _00[0x60];
    igS32 _60;
};

struct EnvMap : igObject {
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
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8(Traversal* traversal);
    virtual void vAC();
    virtual void vB0();
    virtual void vB4(void* arg);
    virtual void vB8(Traversal* traversal);
    virtual void vBC();
    virtual void vC0(Traversal* traversal);
    virtual void vC4(Traversal* traversal);

    igU8 _08[0x20 - 0x08];
    Texture* _20;
    igObject* _24;
    igU32 _28;
    float _2C;
    igU8 _30;
    igU8 _31[3];
    igObject* _34;
    igU32 _38;
    igU8 _3C; /* up to date */
    igU8 _3D[3];
    RefList* _40; /* attribute list per pass */
    RefList* _44;
    igU8 _48;
    igU8 _49; /* discard unused images */
    igU8 _4A[2];
    igObject* _4C;
    igObject* _50;
    igObject* _54;
    igObject* _58;
    igObject* _5C;
    igObject* _60;
    igObject* _64;
    igObject* _68;
    igObject* _6C;
};

extern "C" {
extern igObject* lbl_80240304;
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void* fn_8005A8B4(void* object);
void fn_8005B9F8(void* list, void* value);
void* fn_8008829C(void* pool);
void* fn_8009768C(void* self, igS32 index);
void fn_80098BB4(void* self, int mode);
void fn_800F7BCC(void* context, void* stack, igS32 index);
void fn_8010B12C(void* texture);
void fn_8012B7F0(void* a, igU32 b, igS32 c);
void fn_8012B8F8(void* a);
igS32 fn_801362B8(void* a, void* b);
}

static inline void releaseRef(igObject* p) {
    if (p)
        p->release();
}

extern "C" void fn_8010A8C0(EnvMap* self) {
    self->_40->clear();
    self->_44->clear();
    self->_48 = 0;
    releaseRef(self->_4C);
    self->_4C = 0;
    releaseRef(self->_50);
    self->_50 = 0;
    releaseRef(self->_54);
    self->_54 = 0;
    releaseRef(self->_58);
    self->_58 = 0;
    releaseRef(self->_5C);
    self->_5C = 0;
    releaseRef(self->_60);
    self->_60 = 0;
    releaseRef(self->_64);
    self->_64 = 0;
    releaseRef(self->_68);
    self->_68 = 0;
    releaseRef(self->_6C);
    self->_6C = 0;
}

extern "C" void fn_8010ABA0(EnvMap* self, Traversal* traversal) {
    RenderContext* context = traversal->_34;
    if (!self->_3C)
        self->vB4(traversal->_20);
    self->vA8(traversal);
    igS32 passes = self->_40->_08;
    if (passes == 0) {
        fn_801362B8(traversal, self);
        return;
    }
    if (self->_48)
        fn_8012B7F0(traversal->_44, self->_30, 0);
    for (igS32 i = 0; i < passes; i++) {
        RefList* list = (RefList*)self->_40->_10[i];
        igS32 count = list->_08;
        for (igS32 j = 0; j < count; j++) {
            Attr* attr = (Attr*)list->_10[j];
            igS32 index = context->_44[attr->_08] + attr->_0A;
            AttrStack* stack = context->_10->_10[index];
            if (stack->_18 < 0)
                stack->_18 = stack->_08;
            igS32 n = stack->_08;
            if (n < stack->_0C)
                stack->_08 = n + 1;
            else
                fn_800282F4(stack, n + 1, 4);
            stack->_10[n] = attr;
            fn_800F7BCC(context, stack, index);
        }
        fn_801362B8(traversal, self);
        list = (RefList*)self->_44->_10[i];
        for (igS32 j = list->_08 - 1; j >= 0; j--) {
            Attr* attr = (Attr*)list->_10[j];
            igS32 index = context->_44[attr->_08] + attr->_0A;
            AttrStack* stack = context->_10->_10[index];
            Attr* top = stack->_10[stack->_08 - 1];
            if (stack->_1C && top == attr)
                stack->_1C(top, context->_30);
            stack->_08--;
            if (stack->_08 == stack->_18)
                stack->_18 = -1;
            fn_800F7BCC(context, stack, index);
        }
    }
    if (self->_48)
        fn_8012B8F8(traversal->_44);
}

extern "C" void fn_8010AE0C(EnvMap* self, Texture* texture) {
    if (texture)
        ((igObject*)texture)->addRef();
    releaseRef((igObject*)self->_20);
    self->_20 = texture;
    self->_20->_60 = 0;
    if (!fn_8009768C(self->_20, 0))
        fn_8010B12C(self->_20);
    self->_3C = 0;
}

extern "C" void fn_8010AEAC(EnvMap* self, igObject* value) {
    if (value)
        value->addRef();
    releaseRef(self->_24);
    self->_24 = value;
    self->_3C = 0;
}

extern "C" void fn_8010AF24(EnvMap* self, igU32 value) {
    self->_28 = value;
    self->_3C = 0;
}

extern "C" void fn_8010AF34(EnvMap* self, igObject* value) {
    if (value)
        value->addRef();
    releaseRef(self->_34);
    self->_34 = value;
    self->_3C = 0;
}

extern "C" void fn_8010AFAC(EnvMap* self, igU32 value) {
    self->_38 = value;
    self->_3C = 0;
}

extern "C" void fn_8010AFBC(EnvMap* self, float value) {
    self->_2C = value;
    self->_3C = 0;
}

extern "C" void fn_8010AFCC(EnvMap* self, igU8 value) {
    self->_30 = value;
    self->_3C = 0;
}

extern "C" void fn_8010AFDC(EnvMap* self, Traversal* traversal) {
    self->vC4(traversal);
    self->vB8(traversal);
    self->vC0(traversal);
    self->_3C = 1;
    if (self->_20) {
        igObject* list = (igObject*)fn_8008829C(fn_8005A8B4(self));
        fn_8005B9F8(self->_40, list);
        fn_8005B9F8(self->_44, list);
        list->release();
        self->_20->_60 = 2;
        if (!fn_8009768C(self->_20, 0)) {
            fn_8010B12C(self->_20);
            if (self->_49)
                fn_80098BB4(self->_20, 1);
        }
        fn_8005B9F8(list, self->_50);
        fn_8005B9F8(list, lbl_80240304);
        fn_8005B9F8(list, self->_4C);
        fn_8005B9F8(list, self->_54);
    }
}
