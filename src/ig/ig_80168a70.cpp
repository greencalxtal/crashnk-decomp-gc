// Engine unit .text 0x80168A70..0x80168DD0: a dispatcher that keeps a list of
// keyed entries (self+0xC, or self+8) and forwards calls to their children.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct List {
    igU8 _00[8];
    igS32 count;     // 0x08
    igU32 _0C;
    void** items;    // 0x10
};

struct Node {
    void** vt;
    igU32 _04;
    List* list;      // 0x08
    List* list2;     // 0x0C
};

// View of the slots called here (never instantiated): 18 dummies put v50 at 0x50.
class SlotView {
public:
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03();
    virtual void d04(); virtual void d05(); virtual void d06(); virtual void d07();
    virtual void d08(); virtual void d09(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17();
    virtual igU8 v50(void* arg);
    virtual void v54(void* arg, void* entry);
    virtual void v58();
    virtual void v5C();
    virtual void v60(void* arg, void* entry);
};

extern "C" {
igU8 fn_8005A5AC(void* obj, void* meta);
igRef<igObject> fn_80168944(Node* self, igObject* key);
void* fn_80168908(Node* self, igObject* key);
void fn_8005BE88(void* list, void* value);
igResult fn_8005BC74(void* list, void* value, igS32 start);
}

extern "C" void fn_80168A70(Node* self, void* arg) {
    igS32 i;
    igS32 count = self->list2->count;
    for (i = 0; i < count; i++) {
        Node* child = (Node*)self->list2->items[i];
        if (((SlotView*)child)->v50(arg)) {
            igS32 n = child->list2->count;
            for (igS32 j = 0; j < n; j++) {
                void* o = child->list2->items[j];
                ((SlotView*)o)->v50(arg);
            }
        }
    }
}

extern "C" igU8 fn_80168B38(Node* self, void* obj) {
    return fn_8005A5AC(obj, self->list);
}

extern "C" void fn_80168B64(Node* self, void* arg, igObject* key) {
    igRef<igObject> entry(fn_80168944(self, key)._p);
    ((SlotView*)self)->v54(arg, entry._p);
}

extern "C" void fn_80168C30(Node* self, void* value, Node* obj) {
    fn_8005BE88(obj->list2, value);
    fn_8005BE88(self->list2, obj);
}

extern "C" void fn_80168C78(Node* self, void* arg, igObject* key) {
    void* entry = fn_80168908(self, key);
    if (entry)
        ((SlotView*)self)->v60(arg, entry);
}

extern "C" void fn_80168CD4(Node* self, void* arg) {
    for (igS32 i = self->list2->count - 1; i >= 0; i--)
        ((SlotView*)self)->v60(arg, self->list2->items[i]);
}

extern "C" void fn_80168D50(Node* self, void* value, Node* obj) {
    fn_8005BC74(obj->list2, value, 0);
    if (obj->list2->count == 0) {
        fn_8005BC74(self->list2, obj, 0);
        fn_8005BC74(self->list, obj, 0);
    }
}
