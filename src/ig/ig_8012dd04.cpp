// ig unit (fn_8012DD04..fn_8012DDB4): three list operations that then report the new
// child count (+0x1C list, +8) to the record at +0x20.
#include "ig/ig_object.h"

extern "C" void* fn_80112E94(void* self, void* child);
extern "C" void* fn_80112EF8(void* self, void* child, void* obj);
extern "C" void fn_8011302C(igObject** out, void* self, void* child);
extern "C" void fn_800FA0E8(void* rec, igS32 n);

struct ChildList {
    igU8 _00[8];
    igS32 count;
};

struct Node {
    igU8 _00[0x1C];
    ChildList* children;
    void* record;

};

static inline void sync(Node* self) {
    fn_800FA0E8(self->record, self->children != 0 ? self->children->count : 0);
}

extern "C" void* fn_8012DD04(Node* self, void* child) {
    void* r = fn_80112E94(self, child);
    sync(self);
    return r;
}

extern "C" void* fn_8012DD5C(Node* self, void* child, void* obj) {
    void* r = fn_80112EF8(self, child, obj);
    sync(self);
    return r;
}

extern "C" igObject* fn_8012DDB4(Node* self, void* child) {
    igObject* r;
    fn_8011302C(&r, self, child);
    // The returned reference is a temporary: drop its count, keep the pointer.
    igObject* result = r;
    if (result != 0)
        r->release();
    sync(self);
    return result;
}
