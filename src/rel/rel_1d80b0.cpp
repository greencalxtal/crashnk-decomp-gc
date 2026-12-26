// REL unit .text 0x1D80B0..0x1D8454 (head of auto/tu_1d80b0): spatial query of
// a list of positions against the collision table, collecting the hit ids in a
// keyed set.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// For each position (last to first) it filters the global object at
// lbl_1_bss_53298+0x380 through fn_8005A5AC(obj, lbl_1_bss_53290), scans that
// object's +0x1C->+0x10 table for the first entry whose +0x3C collision (built
// once by fn_1_1D7844 from the +0x40 handle) reports a hit through
// fn_1_2BA3D4(collision, &{x,z,y,w}, &{c0,c1,c1}, 0), and notifies the found
// entry with fn_1_1D947C(entry, arg). The found id (or -1) is appended to a
// 0x58-byte key {handle, 20 ints, count} that is inserted with fn_8002836C
// into the container at lbl_1_bss_53298+0x660 after a fn_1_1DA230 lookup says
// it is not there. Returns 1, or 0 when the global object is null.
// fn_1_1DA200 brackets the table accesses; handles are refcounted.

typedef unsigned int u32;

struct RefObj {
    void* vt;  // 0x0
    int count; // 0x4
};

struct Key {
    RefObj* ptr; // 0x0
    int ids[20]; // 0x4
    int count;   // 0x54
};

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Node {
    char pad00[0x20];
    int id;           // 0x20
    char pad24[0x18];
    void* collision;  // 0x3C
    RefObj* handle;   // 0x40
};

struct Table {
    char pad[0x10];
    Node** entries; // 0x10
};

struct Obj380 {
    char pad[0x1C];
    Table* table; // 0x1C
};

struct Container {
    char pad[8];
    int count;    // 0x8
    int padC;
    Key* entries; // 0x10
};

struct Globals53298 {
    char pad0[0x380];
    Obj380* obj380;  // 0x380
    int count384;    // 0x384
    char pad388[0x660 - 0x388];
    Container* c660; // 0x660
};

extern "C" {
void fn_1_1DA200();
void* fn_1_1D7844(RefObj** h, int arg);
int fn_1_2BA3D4(void* collision, Vec4* a, Vec3* b, int c);
void fn_1_1D947C(Node* n, void* arg);
int fn_1_1DA230(Container* c, Key* key);
void fn_8002836C(Container* c, int pos, int n, Key* key, int size);
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* a, void* b);
extern Globals53298 lbl_1_bss_53298;
extern void* lbl_1_bss_53290;
extern void* lbl_1_bss_53260;
extern float lbl_1_rodata_172C0;
extern float lbl_1_rodata_172C4;
}

static void release(RefObj* p) {
    if (!p)
        return;
    p->count--;
    if ((p->count & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static void keep(RefObj* p) {
    if (p)
        p->count++;
}

extern "C" int fn_1_1D80B0(RefObj* arg, Vec3* positions, int count) {
    fn_1_1DA200();
    if (!lbl_1_bss_53298.obj380)
        return 0;

    Key a;
    a.ptr = 0;
    a.count = 0;
    for (int i = 0; i < 20; i++)
        a.ids[i] = -1;
    keep(arg);
    release(a.ptr);
    a.ptr = arg;

    for (int i = count - 1; i >= 0; i--) {
        Vec3 v = positions[i];
        Vec4 v20;
        Vec3 v30;
        v20.x = v.x;
        v20.y = v.z;
        v20.z = v.y;
        v20.w = 0.0f;
        v30.x = lbl_1_rodata_172C0;
        v30.y = lbl_1_rodata_172C4;
        v30.z = lbl_1_rodata_172C4;

        Obj380* base = lbl_1_bss_53298.obj380;
        if (base && !fn_8005A5AC(base, lbl_1_bss_53290))
            base = 0;
        int found = -1;
        for (int k = 0; k < lbl_1_bss_53298.count384; k++) {
            Node* n = base->table->entries[k];
            if (n && !fn_8005A5AC(n, lbl_1_bss_53260))
                n = 0;
            if (!n)
                continue;
            if (!n->collision) {
                fn_1_1DA200();
                RefObj* h = n->handle;
                keep(h);
                n->collision = fn_1_1D7844(&h, 0);
                release(h);
            }
            if (fn_1_2BA3D4(n->collision, &v20, &v30, 0)) {
                found = n->id;
                break;
            }
        }
        if (found != -1) {
            Node* n = lbl_1_bss_53298.obj380->table->entries[found];
            if (n && !fn_8005A5AC(n, lbl_1_bss_53260))
                n = 0;
            if (n)
                fn_1_1D947C(n, arg);
        }
        a.ids[a.count] = found;
        a.count++;
        fn_1_1DA200();
    }

    Container* c = lbl_1_bss_53298.c660;
    int pos = fn_1_1DA230(c, &a);
    if (pos == c->count || c->entries[pos].ptr != a.ptr)
        fn_8002836C(c, pos, 1, &a, 0x58);

    release(a.ptr);
    a.ptr = 0;
    return 1;
}
