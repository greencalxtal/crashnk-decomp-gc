// Engine unit .text 0x80150BFC..0x80151270 (10 functions): the item list of a
// container object. Self holds a Ctl (the sub-object at +0x08, read through
// fn_80150C74/fn_80150C9C/fn_80150E4C/fn_80151184) and an item array (+0x30).
// fn_80150BFC and fn_80150C74 also live here. Retail reads several globals
// (lbl_8024289C..lbl_802428A4) as message tags.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80242888;
extern char lbl_80221288[];
extern igU32 lbl_802428A0;
extern igU32 lbl_8024289C;
extern igU32 lbl_802428A4;
extern igU32 lbl_80242894;
extern igU32 lbl_80242898;
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* table, igS32 count);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void fn_800286D8(void* container, igS32 index, igS32 count, void** ref);
void fn_800288A4(void* list, igS32 index);
void fn_8014F1B4(void* node, void* msg);
void fn_80142500(void* self, void* item);
void fn_80142630(void* self, igS32 index);
void fn_8014252C(void* self, igS32 a, void* elem, igS32 b);
void fn_80151184(void* ctl);
void fn_801486B4(void* p, igS32 flag);
void fn_80148C68(void* self, const void* ev);
igS32 fn_80150C74(void* self);
void fn_80150C9C(void* self);
void fn_80150E4C(void* self);
}

struct Arr {          // item list
    igU8 _00[8];
    igS32 count;      // 0x08
    igS32 cap;        // 0x0C
    void** items;     // 0x10
};

struct Ctl {          // sub-object at Self+0x08
    igU8 _00[0x24];
    Arr* _24;         // list whose count bounds the pending range
    void* _28;        // optional item, released by fn_80150E4C
    void* _2C;        // optional item, released by fn_80150E4C
    Arr* _30;         // item list
    igS32 _34;        // current count
    igS32 _38;        // base index
};

struct Self {
    igU8 _00[8];
    Ctl* _08;
    Ctl* _0C;
    igS32 _10;
    igS32 _14;        // last synchronised count
    igU8 _18[0x18];
    Arr* _30;         // item list
};

struct Msg3 {         // message passed to fn_8014F1B4
    igU32 type;       // 0x00
    void* a;          // 0x04
    igU32 tag;        // 0x08
    igU32 b;          // 0x0C
};

static inline void relRef(void* p) {
    if (p)
        ((igObject*)p)->release();
}

extern "C" void fn_80150BFC() {
    void* g = lbl_80242888;
    igS32 n = fn_80056B18(g);
    fn_800566BC(g, lbl_80221288 + 0x10, 1);
    fn_80056738(g, lbl_80221288 + 0x24, lbl_80221288 + 0x28, lbl_80221288 + 0x2C, (void*)n);
}

extern "C" igS32 fn_80150C74(void* selfp) {
    Self* self = (Self*)selfp;
    Ctl* A = self->_08;
    igS32 d = A->_30->count - A->_34;
    return d >= A->_38 ? A->_38 : d;
}

extern "C" void fn_80150C9C(void* selfp) {
    Self* self = (Self*)selfp;
    Ctl* A = self->_08;
    if (A->_34 < 0) {
        A->_34 = 0;
        Msg3 m = {2, self, lbl_802428A0, 0};
        fn_8014F1B4(A, &m);
    }
    igS32 F = A->_30->count - A->_38;
    if (A->_34 > F && F >= 0) {
        A->_34 = F;
        Msg3 m = {2, self, lbl_802428A0, 0};
        fn_8014F1B4(A, &m);
    }
    igS32 cur = A->_34;
    igS32 R = self->_14;
    if (cur == R)
        return;
    if (R < 0) {
        fn_80150E4C(self);
        return;
    }
    igS32 flag = A->_28 != 0;
    if (R < cur) {
        for (igS32 i = 0; i < A->_34 - self->_14; i++) {
            fn_8014252C(A, flag + A->_38, A->_30->items[self->_14 + A->_38 + i], self->_14);
            fn_80142630(A, flag);
        }
    } else {
        for (igS32 i = 0; i < self->_14 - A->_34; i++) {
            // r6 is not set on this path in retail: the fourth argument is garbage there.
            fn_8014252C(A, flag, A->_30->items[self->_14 - 1 - i], 0);
            fn_80142630(A, flag + A->_38);
        }
    }
    self->_14 = A->_34;
    fn_80151184(A);
}

extern "C" void fn_80150E4C(void* selfp) {
    Self* self = (Self*)selfp;
    Ctl* A = self->_08;
    igS32 n = fn_80150C74(self);
    for (igS32 i = A->_24->count - 1; i >= 0; i--)
        fn_80142630(A, i);
    if (A->_28)
        fn_80142500(A, A->_28);
    for (igS32 i = 0; i < n; i++)
        fn_80142500(A, A->_30->items[A->_34 + i]);
    if (A->_2C)
        fn_80142500(A, A->_2C);
    self->_14 = A->_34;
    fn_80151184(A);
}

extern "C" void fn_80150F1C(void* selfp, void* msgp) {
    Msg3* m = (Msg3*)msgp;
    if (m->tag == lbl_802428A0) {
        fn_80150C9C(selfp);
    } else if (m->tag == lbl_8024289C || m->tag == lbl_802428A4 || m->tag == lbl_80242894 ||
               m->tag == lbl_80242898) {
        fn_80150E4C(selfp);
    } else {
        if (m->type == 0) {
            fn_80148C68(selfp, msgp);
            fn_80150E4C(selfp);
        } else {
            fn_80148C68(selfp, msgp);
        }
    }
}

extern "C" void fn_80150FF8(void* selfp, igS32 index, void* x) {
    Self* self = (Self*)selfp;
    if (x)
        ((igObject*)x)->addRef();
    void* slot = x;
    fn_800286D8(self->_30, index, 1, &slot);
    Msg3 m = {3, 0, lbl_8024289C, (igU32)index};
    fn_8014F1B4(self, &m);
}

extern "C" void fn_80150FCC(void* selfp, void* arg) {
    Self* self = (Self*)selfp;
    fn_80150FF8(self, self->_30->count, arg);
}

extern "C" void fn_80151084(void* selfp, igS32 index) {
    Self* self = (Self*)selfp;
    void* x = self->_30->items[index];
    if (x)
        ((igObject*)x)->addRef();
    relRef(self->_30->items[index]);
    fn_800288A4(self->_30, index);
    self->_30->items[self->_30->count] = 0;
    Msg3 m = {4, 0, lbl_8024289C, (igU32)index};
    fn_8014F1B4(self, &m);
    relRef(x);
}

extern "C" void fn_80151184(void* ctlp) {
    Ctl* A = (Ctl*)ctlp;
    if (A->_28)
        fn_801486B4(A->_28, A->_34 != 0);
    if (A->_2C)
        fn_801486B4(A->_2C, A->_34 + A->_38 < A->_30->count);
}

extern "C" void fn_80151214(void* selfp) {
    Self* self = (Self*)selfp;
    Ctl* c = self->_0C;
    c->_34 += self->_10;
    Msg3 m = {2, 0, lbl_802428A0, 0};
    fn_8014F1B4(c, &m);
}
