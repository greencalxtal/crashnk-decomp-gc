// Engine unit .text 0x80056D98..0x80057158: meta object bookkeeping. Field
// and child references, registration of a value and its ancestors in the
// context array, the count of unregistered fields and the class registration
// result store.
#include "ig/ig_meta_class.h"

extern "C" {
extern igResult lbl_802339D8; // success
extern igResult lbl_802339DC; // failure

void fn_800567D0(void* node);
igS32 fn_80056A68(void* self);
void* fn_800569BC(void* self, igS32 target);
void fn_800286D8(void* self, igS32 index, igS32 count, void* value);
void fn_8001E83C(void* context, void* object);
}

// The meta object members read here.
struct MetaEx {
    igU8 _00[8];
    igS32 _08;          // context array count
    igS32 _0C;
    void** _10;         // context array data
    igU8 _14[0x18 - 0x14];
    igU8 _1A;           // abstract flag
    igU8 _1B[0x28 - 0x1B];
    igMetaList* _28;    // field list
    igU8 _2C[8];
    void* _34;          // child list
    igMetaObject* _38;  // parent class
    igU8 _3C[0x60 - 0x3C];
    void* _60;          // default value
};

// A meta field: link to its owner at +0x18, flags at +0x24, ready byte +0x25.
struct MetaFieldEx {
    igU8 _00[0x18];
    void* _18;
    igU8 _1C[0x24 - 0x1C];
    igU32 _24;
    igU8 _25;
};

// An object with an index slot at +0xC.
struct Indexed {
    igU8 _00[0xC];
    igS32 _0C;
};

// The context members used by fn_80057028.
struct ContextEx {
    igU8 _00[0x18];
    igMetaList* _18;
};

extern "C" void fn_80056D98(void* self) {
    igS32 n = fn_80056A68(self);
    for (igS32 i = 0; i < n; i++)
        fn_800567D0(fn_800569BC(self, i));
}

extern "C" void fn_80056DF4(MetaEx* self) {
    if (self->_34)
        ((igObject*)self->_34)->addRef();
    if (self->_28) {
        ((igObject*)self->_28)->addRef();
        igMetaObject* meta = (igMetaObject*)self;
        for (igS32 i = 0; i < fn_80056B18(meta); i++) {
            MetaFieldEx* field = (MetaFieldEx*)fn_80056674(meta, i);
            if (field->_18 == (void*)self)
                ((igObject*)field)->addRef();
        }
    }
}

extern "C" igS32 fn_80056EA0(MetaEx* self, igObject* value) {
    igS32 n = self->_08;
    igS32 i;
    for (i = 0; i < n; i++)
        if (self->_10[i] == value)
            return i;
    if (!value)
        return self->_08 - 1;
    for (;;) {
        value->addRef();
        igObject* tmp = value;
        fn_800286D8(self, n, 1, &tmp);
        igObject* parent = *(igObject**)((char*)value + 0x38);
        value = parent;

        igS32 m = self->_08;
        igS32 j;
        for (j = 0; j < m; j++)
            if (self->_10[j] == parent)
                break;
        if (j != m)
            return self->_08 - 1;
        if (!value)
            return self->_08 - 1;
    }
}

extern "C" igS32 fn_80056FB8(igMetaObject* self) {
    igS32 count = 0;
    for (igS32 i = 0; i < fn_80056B18(self); i++) {
        MetaFieldEx* field = (MetaFieldEx*)fn_80056674(self, i);
        if (!field->_25)
            count++;
    }
    return count;
}

extern "C" void fn_80057028(Indexed* object) {
    ContextEx* ctx = (ContextEx*)lbl_802329D0;
    igS32 index = ctx->_18->indexOf(object);
    object->_0C = index;
    if (index == -1) {
        fn_8001E83C(ctx, object);
        object->_0C = ctx->_18->indexOf(object);
    }
}

extern "C" void fn_80057110(igResult* result, MetaEx* meta) {
    if (!meta->_60) {
        *result = lbl_802339DC;
        return;
    }
    if (meta->_1A) {
        *result = lbl_802339DC;
        return;
    }
    *result = lbl_802339DC;
}
