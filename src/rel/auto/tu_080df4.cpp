// REL unit .text 0x80DF4..0x811B8: records the finishing places of the racers
// (cup standings) and triggers the cup follow-ups.

#include "rel/progress_state.h"

struct Object {
    u8 pad0[8];
    u8 id; // 0x08
    u8 pad9[0x38 - 9];
    u32 flags; // 0x38
};

struct Node {
    Node* next;     // 0x00
    s32 unk4;
    Object* object; // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);

static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask; // 0x08
    u8 type;  // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) {
        ListIt::operator=(o);
        mask = o.mask;
        type = o.type;
        return *this;
    }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Object* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->id) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" {
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_53058;
Iterator fn_1_2D79C(void* manager, s32 a, s32 b);
s32 fn_1_57474(void* o);
u8 fn_1_8ABD4(void* p, s32 id);
void fn_1_8A930(void* p, s32 id, s32 value);
void fn_1_8A970(void* p, void* arg);
u8 fn_1_8AAF8(void* p);
s32 fn_1_8AAA8(void* p, s32 id);
void fn_1_8ABE0(void* p);
void fn_1_855F4(void* p, s32 a, Object* player);
void fn_1_808DC(Self* self, s32 a, s32 type, s32 kind);
u8 fn_1_811B8(Self* self);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
u8 fn_1_87758(void* a, char* name);
void fn_1_87878(void* a);
void fn_1_1D4984(void* a);
}

// fn_1_80114, inlined by retail
static inline void CheckGhost(Self* self, char* name, char* strings) {
    if (fn_1_87758(self->x38, name)) {
        if (strncmp(strings + 0x18C, name, 11) == 0 ||
            strncmp(strings + 0x198, name, 13) == 0) {
            fn_1_1D4984(lbl_1_bss_53058);
        }
    }
    fn_1_87878(self->x38);
}

static inline void SetPlace(Self* self, s32 id, s32 place) {
    if (!fn_1_8ABD4(self->x30, id)) {
        fn_1_8A930(self->x30, id, place);
    }
}

extern "C" {
s32 fn_1_80DF4(Self* self) {
    return self->x30->xC8;
}

void fn_1_80E00(Self* self, s32 id, s32 place, u8 keep) {
    if (!fn_1_8ABD4(self->x30, id)) {
        fn_1_8A930(self->x30, id, place);
        if (keep) {
            self->x1B0 = id;
        }
    }
}

void fn_1_80E68(Self* self, void* arg) {
    char* strings = lbl_1_data_EA78;
    void* manager = lbl_1_bss_967C;
    Iterator it;
    it = fn_1_2D79C(manager, 4, 255);
    u8 type = it.type;
    u32 mask = it.mask;
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        Object* object = it.cur.node->object;
        s32 place = fn_1_57474(object) - 1;
        SetPlace(self, object->id - 1, place);
        it.next(mask, type);
    }
    fn_1_8A970(self->x30, arg);
    if (lbl_1_bss_28B0->x180 == 0 && fn_1_8AAF8(self->x30) &&
        fn_1_8AAA8(self->x30, self->x1B0) == 1) {
        self->x183 = 1;
        Iterator it2;
        it2 = fn_1_2D79C(manager, 4, 255);
        u8 type2 = it2.type;
        u32 mask2 = it2.mask;
        while (!Test(it2.cur == fn_1_2B4A0(it2.list))) {
            Object* object = it2.cur.node->object;
            if (self->x1B0 == object->id) {
                fn_1_855F4(self->x10, self->x30->xC4, object);
            }
            it2.next(mask2, type2);
        }
        fn_1_808DC(self, self->x30->xC4 + 2, lbl_1_bss_28B0->x184, 0);
    }
    if (fn_1_811B8(self) && fn_1_8AAA8(self->x30, self->x1B0) == 1) {
        char name[0x50];
        fn_1_13A2DC(name, 0x50, strings + 0x1B8, self->x30->xC8); // "Cup%d"
        CheckGhost(self, name, strings);
    }
    fn_1_8ABE0(self->x30);
}
}
