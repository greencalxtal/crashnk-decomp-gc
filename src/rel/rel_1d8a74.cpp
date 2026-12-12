// REL unit .text 0x1D8A74..0x1D947C (fn_1_1D8A74): revalidate the stored
// hit ids of one handle's key against the current scene.
// Looks the handle up in the container at lbl_1_bss_53298+0x660
// (fn_1_1D8728), copies its 0x58 key, then walks the ids backwards: for a
// stored id it asks fn_1_1D75B0 for the current hit and, when the flag
// byte argument is set and the answer is -1, rescans the +0x380 object's
// collision table (fn_1_2BA3D4 over the {x,z,y} vector); for an empty slot
// it rescans directly. A changed hit removes the handle from the old
// node (fn_1_1D951C), rewrites the container entry's id at that slot and
// notifies the new node (fn_1_1D947C). Returns 0 when the +0x380 object
// or the key is missing, else 1. Layouts follow rel_1d80b0/rel_1d8728.
// Type and member names are local placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Key {
    Rt* ptr;
    s32 ids[20];
    s32 count;
};

struct Container {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    Key* entries;     // +0x10
};

struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 x, y, z, w;
};

struct Node {
    u8 pad00[0x20];
    s32 id;           // +0x20
    u8 pad24[0x18];
    void* collision;  // +0x3C
    Rt* handle;       // +0x40
};

struct Table {
    u8 pad00[0x10];
    Node** entries;   // +0x10
};

struct Obj380 {
    u8 pad00[0x1C];
    Table* table;     // +0x1C
};

struct State {
    u8 pad000[0x380];
    Obj380* obj380;   // +0x380
    s32 count384;     // +0x384
    u8 pad388[0x660 - 0x388];
    Container* container;  // +0x660
};

extern "C" {
void fn_1_1DA200();
s32 fn_1_1D75B0(Vec3* v, void* obj, s32 id);
void* fn_1_1D7844(Rt** h, int* arg);
s32 fn_1_1D8728(Container* c, Key* key);
void fn_1_1D947C(Node* n, void* arg);
void fn_1_1D951C(Node* n, void* arg);
u8 fn_1_2BA3D4(void* collision, Vec4* a, Vec3* b, s32 c);
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
extern State lbl_1_bss_53298;
extern void* lbl_1_bss_53260;
extern void* lbl_1_bss_53290;
extern f32 lbl_1_rodata_172C0;
extern f32 lbl_1_rodata_172C4;
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline Node* castNode(void* p, void* meta) {
    if (p && fn_8005A5AC(p, meta) != 0)
        return (Node*)p;
    return 0;
}

static inline s32 scanFound(Vec3* v) {
    Obj380* base = lbl_1_bss_53298.obj380;
    if (base && fn_8005A5AC(base, lbl_1_bss_53290) != 0) {
    } else {
        base = 0;
    }
    Vec4 a;
    a.x = v->x;
    a.y = v->z;
    a.z = v->y;
    for (int k = 0; k < lbl_1_bss_53298.count384; k++) {
        Node* n = castNode(base->table->entries[k], lbl_1_bss_53260);
        if (!n)
            continue;
        if (!n->collision) {
            fn_1_1DA200();
            Rt* h = n->handle;
            keepRef(h);
            n->collision = fn_1_1D7844(&h, 0);
            releaseRef(h);
        }
        Vec3 b;
        b.x = lbl_1_rodata_172C0;
        b.y = lbl_1_rodata_172C4;
        b.z = lbl_1_rodata_172C4;
        if (fn_1_2BA3D4(n->collision, &a, &b, 0))
            return n->id;
    }
    return -1;
}

extern "C" s32 fn_1_1D8A74(Rt* arg, Vec3* positions, s32 count, s32 flag) {
    (void)count;
    fn_1_1DA200();
    if (!lbl_1_bss_53298.obj380)
        return 0;

    Key a;
    a.ptr = 0;
    a.count = 0;
    for (int i = 0; i < 20; i++)
        a.ids[i] = -1;
    keepRef(arg);
    releaseRef(a.ptr);
    a.ptr = arg;

    s32 pos = fn_1_1D8728(lbl_1_bss_53298.container, &a);
    fn_1_1DA200();
    if (pos == -1) {
        releaseRef(a.ptr);
        a.ptr = 0;
        return 0;
    }

    Key b;
    Key* entry = &lbl_1_bss_53298.container->entries[pos];
    b.ptr = entry->ptr;
    keepRef(b.ptr);
    for (int i = 0; i < 20; i++)
        b.ids[i] = entry->ids[i];
    b.count = entry->count;
    fn_1_1DA200();

    for (int i = b.count - 1; i >= 0; i--) {
        Vec3 v = positions[i];
        s32 found;
        if (b.ids[i] != -1) {
            Node* oldNode = castNode(lbl_1_bss_53298.obj380->table->entries[b.ids[i]], lbl_1_bss_53260);
            fn_1_1DA200();
            found = fn_1_1D75B0(&v, lbl_1_bss_53298.obj380, b.ids[i]);
            if ((u8)flag != 0 && found == -1)
                found = scanFound(&v);
            if (found != -1) {
                if (found != b.ids[i])
                    fn_1_1D951C(oldNode, arg);
                Key c;
                c.ptr = 0;
                c.count = 0;
                for (int j = 0; j < 20; j++)
                    c.ids[j] = -1;
                keepRef(b.ptr);
                releaseRef(c.ptr);
                c.ptr = b.ptr;
                for (int j = 0; j < b.count; j++)
                    c.ids[j] = b.ids[j];
                c.count = b.count;
                c.ids[i] = found;
                Container* cont = lbl_1_bss_53298.container;
                if (cont->count != 0 && pos >= 0 && pos < cont->count) {
                    Key* e = &cont->entries[pos];
                    keepRef(c.ptr);
                    releaseRef(e->ptr);
                    e->ptr = c.ptr;
                    for (int j = 0; j < c.count; j++)
                        e->ids[j] = c.ids[j];
                    e->count = c.count;
                }
                Node* newNode = castNode(lbl_1_bss_53298.obj380->table->entries[found], lbl_1_bss_53260);
                fn_1_1DA200();
                fn_1_1D947C(newNode, arg);
                releaseRef(c.ptr);
                c.ptr = 0;
            }
        } else {
            found = scanFound(&v);
            if (found != -1) {
                Node* newNode = castNode(lbl_1_bss_53298.obj380->table->entries[found], lbl_1_bss_53260);
                fn_1_1DA200();
                fn_1_1D947C(newNode, arg);
                Key c;
                c.ptr = 0;
                c.count = 0;
                for (int j = 0; j < 20; j++)
                    c.ids[j] = -1;
                keepRef(b.ptr);
                releaseRef(c.ptr);
                c.ptr = b.ptr;
                for (int j = 0; j < b.count; j++)
                    c.ids[j] = b.ids[j];
                c.count = b.count;
                c.ids[i] = found;
                Container* cont = lbl_1_bss_53298.container;
                if (cont->count != 0 && pos >= 0 && pos < cont->count) {
                    Key* e = &cont->entries[pos];
                    keepRef(c.ptr);
                    releaseRef(e->ptr);
                    e->ptr = c.ptr;
                    for (int j = 0; j < c.count; j++)
                        e->ids[j] = c.ids[j];
                    e->count = c.count;
                }
                releaseRef(c.ptr);
                c.ptr = 0;
            }
        }
    }

    releaseRef(b.ptr);
    b.ptr = 0;
    releaseRef(a.ptr);
    a.ptr = 0;
    return 1;
}
