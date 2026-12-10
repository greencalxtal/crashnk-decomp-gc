// Engine unit .text 0x80053808..0x80053B2C: igObjectRefMetaField operations.
// A word-wise and a byte-wise comparison of the referenced objects, the lookup
// that rebinds a serialized id to the live object and the field constructor.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern igObject* lbl_80233394;   // global object whose v0x0C4 is called
extern igObject* lbl_802335B4;   // igObjectRefMetaField class meta
extern igMetaObject* lbl_80233850; // igObject class meta
extern char lbl_801F9B50[];      // igObjectRefMetaField vtable

void fn_80045CE0();
void* fn_8002ACB4(void* owner, igS32 value);
igS32 fn_8004B34C(void* p);
igU8 fn_8005A0CC(igU32 a, igU32 b);
igU8 fn_8005A5AC(void* object, igMetaObject* meta);
void fn_800614BC(void* self);
}

// The meta field: the member offset it handles at +8 and the meta object of the
// class it references at +0x3C. The constructor also writes the ready flag
// (+0x42) and the field kind (+0x24) and size (+0x14) words.
struct MetaField {
    void* _00;              // vtable
    igU8 _04[4];
    igS32 _08;              // offset of the handled member in an object
    igU8 _0C[0x14 - 0x0C];
    igU16 _14;
    igU8 _16[0x24 - 0x16];
    igU8 _24;
    igU8 _25[0x38 - 0x25];
    void* _38;
    igObject* _3C;
    igU8 _40;
    igU8 _41;
    igU8 _42;
    igU8 _43;
    igS32 _44;
    void* _48;
};

// An engine object as seen through the members this unit reads.
struct Entry {
    igU8 _00[0x18];
    igS32 _18;
    igU8 _1C[0x24 - 0x1C];
    igObject* _24;
};

extern "C" igS32 fn_80053808(MetaField* self, void* a, void* b) {
    if (!fn_8005A5AC(self->_3C, lbl_80233850))
        return (igS32)((igObjectVt2*)self)->v0x0B0(a, b);

    igU8* x = *(igU8**)((igU8*)a + self->_08);
    igU8* y = *(igU8**)((igU8*)b + self->_08);
    if (x == y)
        return 1;
    if (!x || !y)
        return 0;
    igS32 n = fn_8004B34C(x);
    if (n != fn_8004B34C(y))
        return 0;
    for (igS32 i = 0, off = 0; i < n; i++, off += 4) {
        if (!fn_8005A0CC(*(igU32*)(x + off), *(igU32*)(y + off)))
            return 0;
    }
    return 1;
}

extern "C" igS32 fn_8005390C(MetaField* self, igS32* dst, igS32* src,
                             void* owner, igU8 flag) {
    igS32 id;
    if (owner && (id = *src) != -1) {
        if (flag) {
            if (!lbl_80233394)
                fn_80045CE0();
            ((igObjectVt2*)lbl_80233394)->v0x0C4(&id, (void*)1);
        }
        Entry* entry = (Entry*)fn_8002ACB4(owner, id);
        if (entry) {
            *dst = entry->_18;
            if (!self->_3C && self != (MetaField*)lbl_802335B4)
                self->_3C = entry->_24;
        } else {
            *dst = 0;
        }
    } else {
        *dst = 0;
    }
    return 4;
}

extern "C" igS32 fn_800539F4(MetaField* self, void* a, void* b) {
    igU8* x = *(igU8**)((igU8*)a + self->_08);
    igU8* y = *(igU8**)((igU8*)b + self->_08);
    if (x == y)
        return 1;
    if (!x || !y)
        return 0;
    igS32 n = fn_8004B34C(x);
    if (n != fn_8004B34C(y))
        return 0;
    for (igS32 i = 0; i < n; i++) {
        if ((igS8)*x != (igS8)*y)
            return 0;
        x++;
        y++;
    }
    return 1;
}

extern "C" void* fn_80053AB8(MetaField* self) {
    fn_800614BC(self);
    self->_00 = lbl_801F9B50;
    self->_48 = 0;
    self->_42 = 1;
    self->_38 = 0;
    self->_3C = 0;
    self->_14 = 4;
    self->_24 = 3;
    self->_41 = 0;
    self->_40 = 0;
    self->_44 = -1;
    return self;
}
