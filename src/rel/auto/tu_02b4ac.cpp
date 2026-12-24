// main_rel unit .text 0x2B4AC-0x2B63C
// Advances an iterator and removes the object it was on from the list.

#include "rel/slot_mgr.h"

extern "C" void fn_1_2B4AC(ListHolder* self, Iterator* it) {
    Iterator saved = *it;
    it->next();
    Remove(self->list, saved.cur.node->object);
}
