// Engine unit .text 0x801428F4..0x801431F0 (8 functions): the link sync between a node and
// the child list of its box (fn_801428F4 rebuilds the links, fn_80142A58 clears them,
// fn_80142C48 / fn_80142D9C / fn_80142E94 add, remove and move one link), the message
// hook fn_80142B78 and the box update fn_80142FB8 (sum or maximum per mode).
// Reference counts sit at +4 and an object is freed when its masked count reaches 0.
#include "ig/ig_types.h"

#define F32(p, off) (*(float*)((char*)(p) + (off)))
#define VSLOT(obj, off) (((void**)*(void***)(obj))[(off) / 4])

extern "C" {
void fn_800282F4(void* vec, igS32 n, igS32 elem);
void fn_800286D8(void* container, igS32 index, igS32 count, void** ref);
void fn_800288A4(void* list, igS32 index);
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* value);
void fn_800A66FC(void* p);
void fn_800A6EE0(void* m, void* v);
void fn_80112E94(void* a, void* b);
void fn_8011302C(void** out, void* x, igS32 index);
void* fn_80134B3C(void* a);
void* fn_801440B8(void* a);
void fn_8014F1B4(void* self, void* msg);
void fn_80151E38(void* object, void* value);
void* fn_80148798(void* id);
void* fn_801496CC(void* self);
extern igU32 lbl_80242728;
extern igU32 lbl_802425FC;
extern float lbl_801E7F70;
}

struct List {
    void* vtable;      /* 0x00 */
    igU32 refCount;    /* 0x04 */
    igS32 count;       /* 0x08 */
    igS32 capacity;    /* 0x0C */
    void** items;      /* 0x10 */
};

/* A link: owner at +8 (set by fn_80151E38), parent node at +0xC, child list at +0x1C. */
struct Link {
    void* vtable;        /* 0x00 */
    igU32 refCount;      /* 0x04 */
    void* owner;         /* 0x08 */
    void* parent;        /* 0x0C */
    void* value;         /* 0x10 */
    igU8 _14[8];
    struct List* list1C; /* 0x1C */
};

struct Box {
    void* vtable;      /* 0x00 */
    igU32 refCount;    /* 0x04 */
    igU8 _08[8];
    float box[3];      /* 0x10 */
    igU8 _1C[8];
    struct List* hdr;  /* 0x24 */
};

/* The node: its box at +8, a child link at +0xC, the accumulated box at +0x10, mode at +0x28,
 * the link lists at +0x2C and +0x30. */
struct Node {
    void* vtable;        /* 0x00 */
    igU32 refCount;      /* 0x04 */
    struct Box* box;     /* 0x08 */
    struct Link* child;  /* 0x0C */
    float acc[3];        /* 0x10 */
    igU8 _1C[0xC];
    igS32 mode;          /* 0x28 */
    struct List* list2C; /* 0x2C */
    struct List* list30; /* 0x30 */
};

struct Msg {
    igS32 kind;          /* 0x00 */
    igS32 _04;
    igU32 id;            /* 0x08 */
    igS32 payload;       /* 0x0C */
};

extern "C" {
void fn_80142E94(Node* self, igS32 index);
void fn_80142C48(Node* self, igS32 index);
void fn_80142D9C(Node* self, igS32 index);
}

static void addRef(void* p) {
    if (p != 0)
        *(igU32*)((char*)p + 4) += 1;
}

static void releaseRef(void* p) {
    if (p == 0)
        return;
    igU32 rc = *(igU32*)((char*)p + 4) - 1;
    *(igU32*)((char*)p + 4) = rc;
    if ((rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

extern "C" void fn_801428F4(Node* self) {
    struct Box* box = self->box;
    struct List* hdr = box->hdr;
    igS32 n = hdr->count;
    for (igS32 i = 0; i < n; i++) {
        void* b = fn_80134B3C(fn_8005A8B4(self));
        fn_80112E94(b, ((struct Link*)hdr->items[i])->list1C);
        struct List* l30 = self->list30;
        igS32 cnt = l30->count;
        if (cnt < l30->capacity)
            l30->count = cnt + 1;
        else
            fn_800282F4(l30, cnt + 1, 4);
        l30->items[cnt] = b;
        fn_80112E94(self->child, b);
        void* c = fn_801440B8(fn_8005A8B4(self));
        ((struct Link*)c)->parent = self;
        fn_8005B9F8(self->list2C, c);
        fn_80151E38(c, ((struct Link*)hdr->items[i])->value);
        releaseRef(c);
        releaseRef(b);
    }
    if (n > 0)
        ((void (*)(void*))VSLOT(self, 0x64))(self);
}

extern "C" void fn_80142A58(Node* self) {
    struct List* l30 = self->list30;
    l30->count = 0;
    struct Link* y = self->child;
    igS32 n = 0;
    if (y->list1C != 0)
        n = y->list1C->count;
    for (igS32 i = n - 1; i >= 0; i--) {
        void* tmp = 0;
        fn_8011302C(&tmp, y, i);
        releaseRef(tmp);
    }
    struct List* l2c = self->list2C;
    igS32 m = l2c->count;
    for (igS32 j = 0; j < m; j++)
        releaseRef(l2c->items[j]);
    for (igS32 j = 0; j < m; j++)
        l2c->items[j] = 0;
    l2c->count = 0;
}

extern "C" void fn_80142B78(Node* self, Msg* msg) {
    struct Box* box = self->box;
    if (msg->id == lbl_80242728) {
        void* o = fn_801496CC(self->child);
        F32(o, 0x14) = box->box[0];
        F32(o, 0x18) = box->box[1];
        F32(o, 0x1C) = box->box[2];
        ((void (*)(void*))VSLOT(self, 0x68))(self);
    } else if (msg->id == lbl_802425FC) {
        igS32 kind = msg->kind;
        if (kind == 2)
            fn_80142E94(self, msg->payload);
        else if (kind == 3)
            fn_80142C48(self, msg->payload);
        else if (kind == 4)
            fn_80142D9C(self, msg->payload);
    }
}

extern "C" void fn_80142C48(Node* self, igS32 index) {
    struct Box* box = self->box;
    struct List* hdr = box->hdr;
    void* b = fn_80134B3C(fn_8005A8B4(self));
    ((void (*)(void*, igS32, void*))VSLOT(self->child, 0x80))(self->child, index, b);
#ifdef PORT
    if (((struct Link*)hdr->items[index]) != 0)
#endif
    fn_80112E94(b, ((struct Link*)hdr->items[index])->list1C);
    void* tmp = b;
    fn_800286D8(self->list30, index, 1, &tmp);
    void* c = fn_801440B8(fn_8005A8B4(self));
    ((struct Link*)c)->parent = self;
    void* c8 = c;
    addRef(c);
    fn_800286D8(self->list2C, index, 1, &c8);
#ifdef PORT
    if (((struct Link*)hdr->items[index]) != 0)
#endif
    fn_80151E38(c, ((struct Link*)hdr->items[index])->value);
    ((void (*)(void*))VSLOT(self, 0x64))(self);
    releaseRef(c);
    releaseRef(b);
}

extern "C" void fn_80142D9C(Node* self, igS32 index) {
    void* tmp = 0;
    fn_8011302C(&tmp, self->child, index);
    releaseRef(tmp);
    fn_800288A4(self->list30, index);
    struct List* l2c = self->list2C;
    fn_80151E38(l2c->items[index], 0);
    releaseRef(l2c->items[index]);
    fn_800288A4(l2c, index);
    l2c->items[l2c->count] = 0;
    ((void (*)(void*))VSLOT(self, 0x64))(self);
}

extern "C" void fn_80142E94(Node* self, igS32 index) {
    struct List* l30 = self->list30;
    struct List* hdr = self->box->hdr;
    void* o = l30->items[index];
    addRef(o);
    void* tmp = 0;
    fn_8011302C(&tmp, o, 0);
    releaseRef(tmp);
    fn_80112E94(o, ((struct Link*)hdr->items[index])->list1C);
    fn_80151E38(self->list2C->items[index], ((struct Link*)hdr->items[index])->value);
    releaseRef(o);
}

extern "C" void fn_80142F88(Node* self, igS32 mode) {
    self->mode = mode;
    ((void (*)(void*))VSLOT(self, 0x64))(self);
}

/* Box update: per mode one component is summed over the box's items, starting from the
 * constant lbl_801E7F70 (mode 0 = x, 1 = y, 2 = z); the other two keep the maximum. The
 * result goes to the node and to the box, then fn_8014F1B4 gets the message with id 2. */
extern "C" void fn_80142FB8(Node* self) {
    struct Box* box = self->box;
    struct List* hdr = box->hdr;
    igS32 count = hdr->count;
    float c = lbl_801E7F70;
    float v[3] = {c, c, c};
    float vtx[16]; /* a 4x4 matrix */
    float accX = box->box[0];
    float accY = box->box[1];
    float accZ = box->box[2];
    igS32 mode = self->mode;
    if (mode == 0)
        accX = c;
    else if (mode == 1)
        accY = c;
    else if (mode == 2)
        accZ = c;
    fn_800A66FC(vtx);
    fn_800A66FC(vtx);
    for (igS32 i = 0; i < count; i++) {
        float* src = (float*)fn_80148798(hdr->items[i]);
        fn_800A6EE0(vtx, v);
        void* o = self->list30->items[i];
        ((void (*)(void*, float*))VSLOT(o, 0x88))(o, vtx);
        if (mode == 0) {
            accX = v[0] + src[0];
            v[0] = accX;
            if (src[1] > accY)
                accY = src[1];
            if (src[2] > accZ)
                accZ = src[2];
        } else if (mode == 1) {
            accY = v[1] + src[1];
            v[1] = accY;
            if (src[0] > accX)
                accX = src[0];
            if (src[2] > accZ)
                accZ = src[2];
        } else if (mode == 2) {
            accZ = v[2] + src[2];
            v[2] = accZ;
            if (src[0] > accX)
                accX = src[0];
            if (src[1] > accY)
                accY = src[1];
        }
    }
    self->acc[0] = accX;
    self->acc[1] = accY;
    self->acc[2] = accZ;
    box->box[0] = accX;
    box->box[1] = accY;
    box->box[2] = accZ;
    Msg msg = {2, 0, lbl_80242728, 0};
    fn_8014F1B4(box, &msg);
}
