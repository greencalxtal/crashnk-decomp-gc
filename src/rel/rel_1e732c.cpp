// main_rel unit .text 0x1E732C-0x1E7CD8
// VV rendering: a four-layer effect object, its draw queue, and the current
// viewport queries.

#include "ig/ig_object.h"

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern "C" void fn_800282F4(void* list, s32 count, s32 elementSize);
extern "C" void fn_80058A38(void* self);
extern "C" void fn_80058A3C(void* self);
extern "C" void fn_8005B9F8(void* list, void* obj);
extern "C" void* fn_8005A8B4(void* self);
extern "C" igObject* fn_80093924(void* pool);
extern "C" void fn_800FA234(void* bits, s32 a, s32 b);

struct Effect1E732C;
struct Views1E7568 {
    u8 _00[0x10];
    s32 _10;            // number of views
    s32* _14[140];      // per view: ints, x/y/width/height at +0xC..+0x18
    s32 _244;           // current view
};
struct Screen1E7568 {
    u8 _00[0x4C0];
    f32 _4C0, _4C4, _4C8, _4CC;
};

extern "C" Effect1E732C* lbl_1_bss_56B98;
extern "C" Views1E7568* lbl_1_bss_58FB8;
extern "C" Screen1E7568 lbl_1_bss_566C8;
extern "C" f32 lbl_1_bss_56B90;
extern "C" f32 lbl_1_bss_56B94;

// Layer: the object at +0x1C holds a child list at +0x20.
struct Group1E732C : public igObject {
    u8 _08[0x18];
    void* _20;
};
struct Node1E732C : public igObject {
    u32 _08;
    igObject* _0C;
};

struct Effect1E732C {
    u8 _00[0xC];
    f32 _0C[4];
    Group1E732C* _1C[4];
    Node1E732C* _2C[4];
    igObject* _3C[4];
};

extern "C" void fn_1_1E732C(Effect1E732C* self) {
    fn_80058A38(self);
    u32 flags = 0;
    flags |= 1;
    flags |= 4;
    flags &= ~0xF0000;
    flags |= 0x10000;
    for (s32 i = 0; i < 4; i++) {
        ((void (*)(igObject*, u32*, s32, s32, s32))VSLOT(self->_3C[i], 0x54))(self->_3C[i], &flags, 4, 0, 0);
        igObject* child = self->_3C[i];
        Node1E732C* node = self->_2C[i];
        if (child)
            child->addRef();
        if (node->_0C)
            node->_0C->release();
        node->_0C = child;
        ((void (*)(igObject*, s32, s32, s32))VSLOT(self->_2C[i], 0x90))(self->_2C[i], 4, 1, 0);
        ((void (*)(igObject*, s32, s32))VSLOT(self->_2C[i], 0x94))(self->_2C[i], 0, 4);
        fn_8005B9F8(self->_1C[i]->_20, self->_2C[i]);
    }
    for (s32 j = 0; j < 4; j++)
        self->_0C[j] = 1.0f;
    lbl_1_bss_56B98 = self;
}

extern "C" void fn_1_1E7484(Effect1E732C* self) {
    for (s32 i = 0; i < 4; i++) {
        if (self->_3C[i])
            self->_3C[i]->release();
        self->_3C[i] = 0;
        if (self->_2C[i])
            self->_2C[i]->release();
        self->_2C[i] = 0;
        if (self->_1C[i])
            self->_1C[i]->release();
        self->_1C[i] = 0;
    }
    fn_80058A3C(self);
}

struct List1E7568 : public igObject {
    s32 _08;            // count
    s32 _0C;            // capacity
    void** _10;

    void append(void* const& value) {
        s32 n = _08;
        if (n < _0C)
            _08 = n + 1;
        else
            fn_800282F4(this, n + 1, 4);
        _10[n] = value;
    }

    // as a bit set, _08 counts words
    void setBit(u32 i) {
        u32 word = i >> 5;
        u32 value = ((u32*)_10)[word] | (1 << (i & 0x1F));
        if (_08 != 0 && (s32)word >= 0 && (s32)word < _08)
            ((u32*)_10)[word] = value;
    }
    void clearBit(u32 i) {
        u32 word = i >> 5;
        u32 value = ((u32*)_10)[word] & ~(1 << (i & 0x1F));
        if (_08 != 0 && (s32)word >= 0 && (s32)word < _08)
            ((u32*)_10)[word] = value;
    }
};

// One meta-object stack: saved depth at +0x18, pop callback at +0x1C.
struct Stack1E7568 : public List1E7568 {
    u32 _14;
    s32 _18;
    void (*_1C)(void*, void*);
};

struct Manager1E7568 {
    u8 _00[0x10];
    List1E7568* _10;    // Stack1E7568* entries
    u8 _14[0x1C];
    void* _30;
    u8 _34[0x10];
    s32* _44;           // meta index -> first stack
};
extern "C" void fn_800F7BCC(Manager1E7568* manager, Stack1E7568* stack, s32 slot);

struct Context1E7568 {
    u8 _00[0x34];
    Manager1E7568* _34;
    u8 _38[0xAC];
    u32 _E4;
};

struct Attr1E7568 {
    u8 _00[8];
    s16 _08;            // meta index
    s16 _0A;            // offset within the meta's stacks
};

struct Meta1E7568 {
    u8 _00[8];
    s32 _08;
};
extern "C" Meta1E7568* lbl_80239590;
extern "C" char lbl_802399F0[];

struct Queue1E7568 {
    u8 _00[9];
    u8 _09;             // set while drawing
    u8 _0A[0x46];
    s32 _50;            // queued entries
    List1E7568* _54;    // Attr1E7568* per entry
    List1E7568* _58;    // draw argument per entry
    List1E7568* _5C;    // bit set: entry pushes its attribute
};

// Owns one reference for the scope.
struct Temp1E7568 {
    igObject* _p;
    Temp1E7568(igObject* p) : _p(p) {}
    ~Temp1E7568() {
        if (_p)
            _p->release();
    }
};

extern "C" void fn_1_1E7568(Queue1E7568* self, Context1E7568* context, void* drawArg, u8 useAttr) {
    if (self->_50 == self->_58->_08) {
        Temp1E7568 attr(fn_80093924(fn_8005A8B4(self)));
        fn_8005B9F8(self->_54, attr._p);
        self->_58->append(0);
        fn_800FA234(self->_5C, 0, 0);
    }

    if (useAttr)
        self->_5C->setBit(self->_50);
    else
        self->_5C->clearBit(self->_50);

    if (useAttr) {
        Manager1E7568* manager = context->_34;
        Stack1E7568* stack = (Stack1E7568*)manager->_10->_10[manager->_44[lbl_80239590->_08]];
        igObject* target = (igObject*)self->_54->_10[self->_50];
        char* top = stack->_08 == 0 ? 0 : (char*)stack->_10[stack->_08 - 1];
        ((void (*)(igObject*, void*))VSLOT(target, 0x74))(target, top ? top + 0xC : lbl_802399F0);
    }

    s32 i = self->_50;
    s32 count = self->_58->_08;
    if (count != 0 && i >= 0 && i < count)
        self->_58->_10[i] = drawArg;
    self->_50++;
}

extern "C" void fn_1_1E77C4(Queue1E7568* self, Context1E7568* context) {
    u32 flags = context->_E4;
    context->_E4 = flags & ~0x200;
    u32 wasSet = flags & 0x200;
    Manager1E7568* manager = context->_34;
    self->_09 = 1;
    for (s32 i = 0; i < self->_50; i++) {
        if (((u32*)self->_5C->_10)[(u32)i >> 5] & (1 << (i & 0x1F))) {
            Attr1E7568* attr = (Attr1E7568*)self->_54->_10[i];
            s32 slot = attr->_0A + manager->_44[attr->_08];
            Stack1E7568* stack = (Stack1E7568*)manager->_10->_10[slot];
            if (stack->_18 < 0)
                stack->_18 = stack->_08;
            stack->append(attr);
            fn_800F7BCC(manager, stack, slot);
            ((void (*)(Context1E7568*, void*))VSLOT(context, 0x58))(context, self->_58->_10[i]);

            slot = attr->_0A + manager->_44[attr->_08];
            stack = (Stack1E7568*)manager->_10->_10[slot];
            void* top = stack->_10[stack->_08 - 1];
            if (stack->_1C && top == attr)
                stack->_1C(top, manager->_30);
            stack->_08--;
            if (stack->_08 == stack->_18)
                stack->_18 = -1;
            fn_800F7BCC(manager, stack, slot);
        } else {
            ((void (*)(Context1E7568*, void*))VSLOT(context, 0x58))(context, self->_58->_10[i]);
        }
    }
    self->_09 = 0;
    if (wasSet)
        context->_E4 |= 0x200;
    self->_50 = 0;
}

extern "C" s32* fn_1_1E79E8(void* self, s32 view) {
    Views1E7568* views = lbl_1_bss_58FB8;
    if (views->_10 > 0)
        return views->_14[view];
    return 0;
}

extern "C" s32 fn_1_1E7A18() {
    return lbl_1_bss_58FB8->_244;
}

static inline s32* currentView(Views1E7568* views) {
    if (views->_10 > 0)
        return views->_14[views->_244];
    return 0;
}

typedef void (*GetRect1E7568)(void*, s32*, s32*, s32*, s32*);

// Rectangle of the current view; `display` supplies it when the view has none.
extern "C" void fn_1_1E7A2C(void* self, s32* x, s32* y, s32* width, s32* height, void* display) {
    Views1E7568* views = lbl_1_bss_58FB8;
    if (views->_10 > 0) {
        s32* view = currentView(views);
        if (!view) {
            ((GetRect1E7568)VSLOT(display, 0x2D8))(display, x, y, width, height);
        } else {
            *x = view[3];
            *y = view[4];
            *width = view[5];
            *height = view[6];
        }
    } else {
        *x = 0;
        *y = 0;
        *width = (s32)lbl_1_bss_56B90;
        *height = (s32)lbl_1_bss_56B94;
    }
}

struct Vec2_1E7AFC {
    f32 x, y;
};

extern "C" void fn_1_1E7AFC(void* self, Vec2_1E7AFC* min, Vec2_1E7AFC* max, void* display) {
    s32 x, y, width, height;
    Views1E7568* views = lbl_1_bss_58FB8;
    if (views->_10 > 0) {
        s32* view = currentView(views);
        if (!view) {
            ((GetRect1E7568)VSLOT(display, 0x2D8))(display, &x, &y, &width, &height);
        } else {
            x = view[3];
            y = view[4];
            width = view[5];
            height = view[6];
        }
    } else {
        x = 0;
        y = 0;
        width = (s32)lbl_1_bss_566C8._4C8;
        height = (s32)lbl_1_bss_566C8._4CC;
    }
    Vec2_1E7AFC scale;
    ((void (*)(void*, Vec2_1E7AFC*))VSLOT(self, 0x64))(self, &scale);
    min->x = lbl_1_bss_566C8._4C0 * (scale.x * (f32)x);
    min->y = lbl_1_bss_566C8._4C4 * (scale.y * (f32)y);
    max->x = lbl_1_bss_566C8._4C0 * (scale.x * (f32)(x + width));
    max->y = lbl_1_bss_566C8._4C4 * (scale.y * (f32)(y + height));
}
