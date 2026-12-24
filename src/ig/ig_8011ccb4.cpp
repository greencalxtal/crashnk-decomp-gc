// ig unit .text 0x8011CCB4-0x8011CDF8 (2 functions): removes a value from the
// list at +0x10, and sets flag bits down a node tree.

#include "ig/ig_object.h"

#pragma auto_inline off

extern "C" igU32 lbl_80219D10; /* mask of the flag bits that can be set */

struct ValueList : igContainer {
    void** _10;
    igS32 indexOf(void* const& value) {
        for (igS32 i = 0; i < _08; i++) {
            if (_10[i] == value)
                return i;
        }
        return -1;
    }
};

extern "C" void fn_800288A4(void* list, igS32 index);

struct ListOwner {
    igU8 _00[0x10];
    ValueList* _10;
};

static inline igResult removeValue(ValueList* list, void* value) {
    igS32 i = list->indexOf(value);
    if (i >= 0) {
        fn_800288A4(list, i);
        return lbl_802339D8;
    }
    return lbl_802339DC;
}

extern "C" igS32 fn_8011CCB4(ListOwner* self, void* value) {
    if (self->_10)
        return removeValue(self->_10, value).value == lbl_802339D8.value;
    return 0;
}

struct FlagNode : igObject {
    virtual igS32 childCount();        /* 0x50 */
    virtual FlagNode* child(igS32 i); /* 0x54 */
    igU8 _08[0x14 - 0x08];
    igU32 flags;                       /* 0x14 */
};

extern "C" void fn_8011CD5C(FlagNode* self, igU32 value) {
    value &= lbl_80219D10;
    if (value != (value & self->flags)) {
        self->flags |= value;
        for (igS32 i = 0; i < self->childCount(); i++)
            fn_8011CD5C(self->child(i), self->flags);
    }
}
