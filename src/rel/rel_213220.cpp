// REL unit .text 0x213220..0x213B50: animation manager of a scene object.
//   fn_1_213220: creates the blend tree and one channel per list entry.
//   fn_1_213380: tears the state down again.
//   fn_1_213410 / fn_1_213450: begin and per-frame update; the update drops
//     the finished players and ticks the channels.
//   fn_1_213578 / fn_1_213748: create a player / a loader and return null when
//     its start method fails.
//   fn_1_213888: creates a named blend node, as root or as child of `parent`.
//   fn_1_2139AC / fn_1_213A6C: insert into and search the name-sorted list.
//   fn_1_213ACC: init; publishes the manager and keeps its pool.
//
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

#include "ig/ig_object.h"

typedef int (*Compare)(const void* a, const void* b);
extern "C" void fn_800288A4(void* list, igS32 index);
extern "C" igS32 fn_80028924(void* list, void* key, Compare compare);

class Base : public igObject {
public:
    virtual void v50();
    virtual void v54();
};

class Node : public igObject {
public:
    char* name;         // 0x08
};

class Channel : public igObject {
public:
    igU32 _08;
    igS32 index;        // 0x0C
};

class Player : public igObject {
public:
    virtual void v50();
    virtual bool v54(void* arg);

    igObject* source;   // 0x08
    igU8 _0C[0xC];
    igU32 flags;        // 0x18
    igU8 _1C[0x2C];
    igObject* owner;    // 0x48
};

class Loader : public igObject {
public:
    virtual bool v50(void* arg);

    igObject* target;   // 0x08
};

template <class T>
class List : public igContainer {
public:
    void set(igS32 i, T* value) {
        if (items[i])
            items[i]->release();
        if (_08 != 0 && i >= 0 && i < _08)
            items[i] = value;
    }

    void remove(igS32 i) {
        if (items[i])
            items[i]->release();
        fn_800288A4(this, i);
        items[_08] = 0;
    }

    T** items;          // 0x10
};

class Manager : public igObject {
public:
    igU32 flags;                // 0x08
    igU32 _0C;
    Base* driver;               // 0x10
    Node* root;                 // 0x14
    List<Node>* nodes;          // 0x18
    List<Channel>* channels;    // 0x1C
    igObject* pool;             // 0x20
    List<Player>* players;      // 0x24
};

// Local owner of a freshly created object: adopts the first reference.
template <class T>
struct Owner {
    Owner(T* p) : _p(p) {}
    ~Owner() { if (_p) _p->release(); }
    T* _p;
};

template <class T>
inline void assign(T*& slot, T* value) {
    if (value)
        value->addRef();
    if (slot)
        slot->release();
    slot = value;
}

extern "C" {
extern char* lbl_1_data_30708;
extern const float lbl_1_rodata_176F0;
extern Manager* lbl_1_bss_5D550;

igObject* fn_8005A8B4(void* object);
void fn_80057B94(void* object, const char* name);
void fn_80058A38(void* object);
void fn_8005B960(void* list);
void fn_800286D8(void* list, igS32 index, igS32 count, void* value);
igS32 fn_800289FC(void* list, void* key, Compare compare);
int fn_1_214858(const void* a, const void* b);
int fn_1_214888(const void* a, const void* b);

Node* fn_1_20EDE0(void* pool);
Node* fn_1_20F870(void* pool);
Loader* fn_1_20FCB8(void* pool);
Channel* fn_1_210314(void* pool);
Player* fn_1_210C8C(void* pool);
igU8 fn_1_214034(Player* player);
void fn_1_2142D0(Channel* channel);
void fn_1_214A84(Node* node, float scale);
void fn_1_214D54(Node* parent, Node* child);

int fn_1_213220(Manager* self) {
    void* pool = fn_8005A8B4(self);
    if (self->root)
        self->root->release();
    self->root = fn_1_20EDE0(pool);
    fn_80057B94(self->root, lbl_1_data_30708);
    igS32 n = self->channels->_08;
    for (igS32 i = 0; i < n; i++) {
        Channel* channel = fn_1_210314(fn_8005A8B4(self));
        channel->index = i;
        List<Channel>* channels = self->channels;
        igRef<Channel> ref(channel);
        channels->set(i, channel);
    }
    self->flags = (self->flags & ~1) | 1;
    return 1;
}

void fn_1_213380(Manager* self) {
    self->flags &= ~1;
    fn_8005B960(self->channels);
    if (self->root)
        self->root->vf14();
    if (self->root)
        self->root->release();
    self->root = 0;
    fn_8005B960(self->nodes);
}

void fn_1_213410(Manager* self) {
    self->flags = (self->flags & ~2) | 2;
    self->driver->v50();
}

void fn_1_213450(Manager* self) {
    fn_1_214A84(self->root, lbl_1_rodata_176F0);
    igS32 n = self->players->_08;
    for (igS32 i = 0; i < n; i++) {
        if (!fn_1_214034(self->players->items[i])) {
            self->players->remove(i);
            i--;
            n = self->players->_08;
        }
    }
    igS32 j;
    igS32 m = self->channels->_08;
    for (j = 0; j < m; j++)
        fn_1_2142D0(self->channels->items[j]);
    self->driver->v54();
    self->flags &= ~2;
}

igRef<Player> fn_1_213578(Manager* self, void* arg, igU8 a, igU8 b, igU8 c,
                          igObject* source, igObject* owner) {
    Owner<Player> player(fn_1_210C8C(fn_8005A8B4(self)));
    player._p->flags = (player._p->flags & ~1) | a;
    player._p->flags = (player._p->flags & ~2) | (b << 1);
    player._p->flags = (player._p->flags & ~4) | (c << 2);
    assign(player._p->source, source);
    assign(player._p->owner, owner);
    if (!player._p->v54(arg))
        return igRef<Player>(0);
    return igRef<Player>(player._p);
}

igRef<Loader> fn_1_213748(Manager* self, void* arg, igObject* target) {
    Owner<Loader> loader(fn_1_20FCB8(fn_8005A8B4(self)));
    assign(loader._p->target, target);
    if (!loader._p->v50(arg))
        return igRef<Loader>(0);
    return igRef<Loader>(loader._p);
}

Node* fn_1_213888(Manager* self, const char* name, Node* parent) {
    Owner<Node> node(fn_1_20EDE0(fn_8005A8B4(self)));
    fn_80057B94(node._p, name);
    if (parent == 0) {
        if (self->root)
            self->root->vf14();
        assign(self->root, node._p);
        return node._p;
    }
    fn_1_214D54(parent, node._p);
    return node._p;
}

Node* fn_1_2139AC(Manager* self, const char* name) {
    Owner<Node> node(fn_1_20F870(fn_8005A8B4(self)));
    fn_80057B94(node._p, name);
    List<Node>* nodes = self->nodes;
    Node* item = node._p;
    if (item)
        item->addRef();
    fn_800286D8(nodes, fn_800289FC(nodes, &item, fn_1_214858), 1, &item);
    return node._p;
}

Node* fn_1_213A6C(Manager* self, const char* name) {
    Compare compare = fn_1_214888;
    List<Node>* nodes = self->nodes;
    const char* key = name;
    igS32 i = fn_80028924(nodes, &key, compare);
    if (i != -1)
        return self->nodes->items[i];
    return 0;
}

void fn_1_213ACC(Manager* self) {
    fn_80058A38(self);
    lbl_1_bss_5D550 = self;
    assign(self->pool, fn_8005A8B4(self));
}
}
