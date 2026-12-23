// REL unit .text 0x1D8A74..0x1D947C: moves an object between the scene nodes.
// self is looked up in the sorted handle table; each of its entry's ids (high
// to low) is re-resolved from the matching point, the object is moved from the
// old node's list to the new one's and the table entry is rewritten.

typedef unsigned char u8;

extern "C" void fn_800590E4(void* object);

struct RefObj {
    void* vt;   // 0x0
    int count;  // 0x4
    int unk8;   // 0x8
};

static inline void release(RefObj* p) {
    if (p != 0) {
        p->count--;
        if ((p->count & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Owning handle.
struct Ref {
    RefObj* p;
    Ref(RefObj* o) : p(o) { if (p != 0) p->count++; }
    Ref(const Ref& o) : p(o.p) { if (p != 0) p->count++; }
    ~Ref() { release(p); }
    Ref& operator=(RefObj* n) {
        if (n != 0) n->count++;
        release(p);
        p = n;
        return *this;
    }
    Ref& operator=(const Ref& o) { return *this = o.p; }
};

// 0x58-byte entry of the sorted table: handle, up to 20 ids, id count.
struct Key {
    Ref ptr;     // 0x0
    int ids[20]; // 0x4
    int count;   // 0x54

    Key() : ptr((RefObj*) 0), count(0) {
        ptr = (RefObj*) 0;
        for (int i = 0; i < 20; i++) ids[i] = -1;
    }
    ~Key() { ptr = (RefObj*) 0; }
    Key& operator=(const Key& o) {
        ptr = o.ptr;
        for (int i = 0; i < o.count; i++) ids[i] = o.ids[i];
        count = o.count;
        return *this;
    }
};

struct Container {
    u8 pad0[8];
    int count;    // 0x8
    u8 padC[4];
    Key* entries; // 0x10
};

struct List {
    u8 pad0[8];
    int count;    // 0x8
    u8 padC[4];
    void** items; // 0x10
};

struct Obj {
    u8 pad00[0x1C];
    List* list;     // 0x1C
    int index;      // 0x20
    u8 pad24[8];
    int unk2C;      // 0x2C
    int unk30;      // 0x30
    int unk34;      // 0x34
    u8 pad38[4];
    void* loaded;   // 0x3C
    RefObj* handle; // 0x40
};

extern "C" {
void* fn_1_1D7844(Ref handle, int arg);
int fn_1_1DA200();
}

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};
struct Vec4 { float x, y, z, w; } __attribute__((aligned(16)));

struct Scene {
    u8 pad00[0x1C];
    List* list; // 0x1C
};

struct SceneState {
    u8 pad000[0x380];
    Scene* scene;    // 0x380
    int nodeCount;   // 0x384
    u8 pad388[0x660 - 0x388];
    Container* table; // 0x660
};

extern "C" {
extern SceneState lbl_1_bss_53298;
extern void* lbl_1_bss_53260;
extern void* lbl_1_bss_53290;
u8 fn_8005A5AC(void* object, void* meta);
int fn_1_1D8728(Container* c, Ref* key);
int fn_1_1D75B0(Vec3* pos, Scene* scene, int id);
u8 fn_1_2BA3D4(void* mesh, Vec4* from, Vec3* dir, int flag);
void fn_1_1D947C(Obj* node, RefObj* item);
void fn_1_1D951C(Obj* node, RefObj* item);
}

static inline void* cast(void* o, void*& meta) {
    return (o != 0 && fn_8005A5AC(o, meta)) ? o : 0;
}

static inline Obj* node(int id) {
    return (Obj*) cast(lbl_1_bss_53298.scene->list->items[id], lbl_1_bss_53260);
}

// Id of the first node whose mesh is hit from pos, or -1.
static inline int findNode(const Vec3& pos, float w) {
    Scene* scene = (Scene*) cast(lbl_1_bss_53298.scene, lbl_1_bss_53290);
    Vec4 from;
    from.x = pos.x;
    from.y = pos.z;
    from.z = pos.y;
    from.w = w;
    for (int i = 0; i < lbl_1_bss_53298.nodeCount; i++) {
        Obj* n = (Obj*) cast(scene->list->items[i], lbl_1_bss_53260);
        if (n != 0) {
            if (n->loaded == 0) {
                fn_1_1DA200();
                n->loaded = fn_1_1D7844(n->handle, 0);
            }
            Vec3 dir;
            dir.x = 1.0f;
            dir.y = 0.0f;
            dir.z = 0.0f;
            if (fn_1_2BA3D4(n->loaded, &from, &dir, 0)) return n->index;
        }
    }
    return -1;
}

static inline void store(Container* c, int index, const Key& v) {
    if (c->count != 0 && index >= 0 && index < c->count) {
        c->entries[index] = v;
    }
}

extern "C" int fn_1_1D8A74(RefObj* self, Vec3* pts, int count, u8 search) {
    fn_1_1DA200();
    if (lbl_1_bss_53298.scene == 0) return 0;
    Key key;
    key.ptr = self;
    int index = fn_1_1D8728(lbl_1_bss_53298.table, &key.ptr);
    fn_1_1DA200();
    if (index == -1) return 0;
    Key entry = lbl_1_bss_53298.table->entries[index];
    fn_1_1DA200();
    float w; // uninitialised: retail stores an unset register (f31) in Vec4::w
    for (int i = entry.count - 1; i >= 0; i--) {
        Vec3 pos = pts[i];
        if (entry.ids[i] != -1) {
            Obj* old = node(entry.ids[i]);
            fn_1_1DA200();
            int id = fn_1_1D75B0(&pos, lbl_1_bss_53298.scene, entry.ids[i]);
            if (search && id == -1) id = findNode(pos, w);
            if (id != -1) {
                if (id != entry.ids[i]) fn_1_1D951C(old, self);
                Key moved;
                moved = entry;
                moved.ids[i] = id;
                store(lbl_1_bss_53298.table, index, moved);
                if (id != -1) {
                    Obj* n = node(id);
                    fn_1_1DA200();
                    fn_1_1D947C(n, self);
                }
            }
        } else {
            int id = findNode(pos, w);
            if (id != -1) {
                Obj* n = node(id);
                fn_1_1DA200();
                fn_1_1D947C(n, self);
                Key moved;
                moved = entry;
                moved.ids[i] = id;
                store(lbl_1_bss_53298.table, index, moved);
            }
        }
    }
    return 1;
}
