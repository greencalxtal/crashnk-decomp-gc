// REL unit .text 0x2148B4..0x214A84: a limited list of objects (+0x0C) and two
// flagged float setters.
//   fn_1_2148B4: reserves room for `count` entries and empties the list.
//   fn_1_21491C: adds an entry once; false when the list is full.
//   fn_1_2149E4: removes an entry.
//   fn_1_214A54 / fn_1_214A6C: store +0x10 / +0x14 and mark them as set.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

#include "ig/ig_object.h"

extern "C" void fn_800282F4(void* list, igS32 count, igS32 elementSize);
extern "C" void fn_800288A4(void* list, igS32 index);

class List : public igContainer {
public:
    void setCount(igS32 n) {
        if (n <= _0C)
            _08 = n;
        else
            fn_800282F4(this, n, 4);
    }

    igS32 find(igObject* value) {
        for (igS32 i = 0; i < _08; i++) {
            if (value == items[i])
                return i;
        }
        return -1;
    }

    void append(igObject* value) {
        igS32 n = _08;
        if (n < _0C)
            _08++;
        else
            fn_800282F4(this, n + 1, 4);
        items[n] = value;
    }

    void remove(const void* key) {
        igS32 i = find(*(igObject* const*)key);
        if (i >= 0)
            fn_800288A4(this, i);
    }

    igObject** items;   // 0x10
};

struct Group {
    igU8 _00[0xC];
    List* list;         // 0x0C
};

struct Settings {
    igU8 _00[0xC];
    igU32 flags;        // 0x0C, bit 0: _10 set, bit 1: _14 set
    float _10;
    float _14;
};

extern "C" {

void fn_1_2148B4(Group* self, igS32 count) {
    if (count >= self->list->_08)
        fn_800281F0(self->list, count, 4);
    self->list->setCount(0);
}

bool fn_1_21491C(Group* self, igObject* value) {
    List* list = self->list;
    if (list->_0C - list->_08 <= 0)
        return false;
    if (list->find(value) == -1)
        list->append(value);
    return true;
}

void fn_1_2149E4(Group* self, igObject* value) {
    self->list->remove(&value);
}

void fn_1_214A54(Settings* self, float value) {
    self->_10 = value;
    self->flags = (self->flags & ~1) | 1;
}

void fn_1_214A6C(Settings* self, float value) {
    self->_14 = value;
    self->flags = (self->flags & ~2) | 2;
}

}
