// REL unit .text 0xAAB9C..0xABAC0 (external animation manager: a table of
// 0xCC-byte entries, each owning an animation handle, plus a ring queue of
// delayed play requests). Names are local placeholders: only offsets and
// call targets are verified.
//
// fn_1_AB0E8 reads four floats at sp+0xC4..0xD0 that the function never
// writes (uninitialised stack in retail); they are zeroed here.

#pragma auto_inline off

struct Handle {
    char pad[0x18];
    int cur;  // 0x18
};

struct Ref {
    int pad;
    unsigned rc;  // 0x04
};

struct Entry {
    Handle* handle;   // 0x00
    char name[0x40];  // 0x04
    char name2[0x44]; // 0x44
    float pos[3];     // 0x88
    float rot[4];     // 0x94
    unsigned char loaded;  // 0xA4
    unsigned char flagA5;
    unsigned char flagA6;
    unsigned char padA7;
    unsigned char padA8[4];
    unsigned char flagAC;
    unsigned char padAD[0xF];
    int link;         // 0xBC
    Ref* ref;         // 0xC0
    void* arr;        // 0xC4 (array of 0x25C-byte elements with a cookie)
    int arrCount;     // 0xC8
};

struct QItem {
    int idx, anim, time, id, stamp;
};

struct Queue {
    int pad0;
    QItem* buf;     // 0x04
    unsigned cap;   // 0x08
    unsigned head;  // 0x0C
    unsigned tail;  // 0x10
};

struct Alloc;
struct AllocVt {
    char pad[0x2C];
    void (*free)(Alloc*, void*);
};
struct Alloc {
    AllocVt* vt;
};

struct Mgr {
    Alloc* alloc;     // 0x00
    Queue* q;         // 0x04
    int count;        // 0x08
    Entry* entries;   // 0x0C
    unsigned char dirty;  // 0x10
};

struct Clock {
    int pad[3];
    int frame;  // 0x0C
};
struct ClockHolder {
    int pad;
    Clock* clk;  // 0x04
};
struct Globals60 {
    char pad[0x60];
    int v;
};
struct Inner {
    int pad[2];
    unsigned short id;  // 0x08
};
struct Obj {
    int pad[2];
    Inner* inner;  // 0x08
};
struct Node {
    Node* next;
    int pad;
    Obj* obj;  // 0x08
};
struct Misc78 {
    char pad[0x78];
    unsigned char v;
};
struct Pool {
    char pad[8];
    int off;  // 0x08
};

extern "C" {
extern ClockHolder* lbl_1_bss_84C0;
extern void* lbl_1_bss_16CB0;
extern Globals60* lbl_1_bss_730;
extern void* lbl_1_bss_14254;
extern unsigned char lbl_1_bss_2B3D8;
extern signed char lbl_1_bss_2B3D9;
extern int lbl_802408D8;
extern Pool* lbl_80242144;
extern char lbl_1_data_10958[];  // "extanim/%s"
extern float lbl_1_rodata_15004;  // -1.0f

void fn_1_13A2DC(char* buf, int n, const char* fmt, ...);
void* fn_1_68E30(void* ctx, char* path, int flag);
void fn_1_69010(void* ctx, Handle* handle);
void fn_1_6C160(Handle* h, int a, int b);
void fn_1_6C33C(Handle* h, float* v);
void fn_1_6C3A8(Handle* h, float* v);
void fn_1_6C4C0(Handle* h);
int fn_1_6C3DC(Handle* h, int a);
void fn_1_6C0D8(Handle* h);
void fn_1_61268(Obj* o, Ref** r, int t);
void fn_1_E340(Node** it, void* list);
void fn_1_1F9D8(Node** it, void* list);
Misc78* fn_1_258D0(ClockHolder* c);
void fn_1_AC02C(void* elem, Handle* h);
void fn_1_ABAF0(void* elem, int a);
unsigned char fn_8005A5AC(int v, int type);
void fn_800590E4(Ref* r);
Ref* fn_80130544(int v);
void fn_80112E94(int v, Ref* r);
void fn_800A6E3C(float* dst, float* src);
void fn_800AAAA8(float* out, float* in, float a, float b, float c);
int strcmp(const char* a, const char* b);

void fn_1_AAD14(Mgr* self, int idx, int anim, int time, unsigned id);
void fn_1_AAF60(Mgr* self, int idx);

inline void ReleaseRef(Ref* r) {
    if (r != 0) {
        r->rc--;
        if (!(r->rc & 0x7FFFFF)) fn_800590E4(r);
    }
}

// Loads the handle of entry i and attaches its sound reference.
inline void LoadEntry(Mgr* self, int i) {
    char path[0x40];
    fn_1_13A2DC(path, 0x40, lbl_1_data_10958, self->entries[i].name);
    self->entries[i].handle = (Handle*)fn_1_68E30(lbl_1_bss_16CB0, path, self->entries[i].flagA5 == 0);
    fn_1_6C160(self->entries[i].handle, 0, 1);
    fn_1_6C33C(self->entries[i].handle, self->entries[i].pos);
    fn_1_6C3A8(self->entries[i].handle, self->entries[i].rot);
    fn_1_6C4C0(self->entries[i].handle);
    self->entries[i].handle->cur = -1;
    if (self->entries[i].link != -1) {
        int v = fn_1_6C3DC(self->entries[i].handle, 0);
        if (v != 0 && fn_8005A5AC(v, lbl_802408D8)) {
        } else {
            v = 0;
        }
        Entry* es = self->entries;
        Ref* old = es[i].ref;
        int t = lbl_1_bss_730->v;
        ReleaseRef(old);
        es[i].ref = fn_80130544(t);
        fn_80112E94(v, self->entries[i].ref);
    }
}

Entry* fn_1_AAB9C(Mgr* self, unsigned key) {
    int n = self->count;
    int off = 0;
    for (int k = 0; k < n; k++) {
        Entry* e = (Entry*)((char*)self->entries + off);
        if ((unsigned)e->handle == key) return e;
        off += 0xCC;
    }
    return 0;
}

void fn_1_AABDC(Mgr* self, int a, int b, int c, int d) {
    Queue* q = self->q;
    int stamp = lbl_1_bss_84C0->clk->frame;
    QItem* it = &q->buf[q->tail];
    it->idx = a;
    it->anim = b;
    it->time = c;
    it->id = d;
    it->stamp = stamp;
    q->tail = (q->tail + 1) % q->cap;
}

void fn_1_AAC38(Mgr* self) {
    Queue* q = self->q;
    if (q->head != q->tail) {
        unsigned h = q->head;
        QItem* it = &q->buf[h];
        int idx = it->idx, anim = it->anim, time = it->time, id = it->id, stamp = it->stamp;
        q->head = (h + 1) % q->cap;
        int rest = lbl_1_bss_84C0->clk->frame - stamp;
        if (time + rest >= 0) {
            fn_1_AAD14(self, idx, anim, time + rest, id);
            return;
        }
        Queue* q2 = self->q;
        QItem* o = &q2->buf[q2->tail];
        o->idx = idx;
        o->anim = anim;
        o->time = time;
        o->id = id;
        o->stamp = stamp;
        q2->tail = (q2->tail + 1) % q2->cap;
    }
}

void fn_1_AAD14(Mgr* self, int idx, int anim, int time, unsigned id) {
    int off = idx * 0xCC;
    if (*(void**)((char*)self->entries + off) == 0 && ((Entry*)((char*)self->entries + off))->loaded == 1)
        fn_1_AAF60(self, idx);
    Handle* h = *(Handle**)((char*)self->entries + off);
    fn_1_6C160(h, anim, 1);
    h->cur = time;
    if (id != (unsigned)-1) {
        void* list = lbl_1_bss_14254;
        Node* it = 0;
        fn_1_E340(&it, list);
        for (;;) {
            Node* end;
            fn_1_1F9D8(&end, list);
            if (!(it != end)) break;
            Obj* o = it->obj;
            if (id == o->inner->id) {
                Entry* e = (Entry*)((char*)self->entries + off);
                if (e->ref == 0) {
                    int v = fn_1_6C3DC(e->handle, 0);
                    if (v != 0 && fn_8005A5AC(v, lbl_802408D8)) {
                    } else {
                        v = 0;
                    }
                    Entry* es = self->entries;
                    int o2 = off + 0xC0;
                    Ref* old = *(Ref**)((char*)es + o2);
                    int t = lbl_1_bss_730->v;
                    ReleaseRef(old);
                    *(Ref**)((char*)es + o2) = fn_80130544(t);
                    fn_80112E94(v, *(Ref**)((char*)self->entries + o2));
                }
                fn_1_61268(o, (Ref**)((char*)self->entries + off + 0xC0), time);
            }
            it = it->next;
        }
    }
}

void fn_1_AAED4(Mgr* self, int cur) {
    for (int i = 0; i < self->count; i++) {
        Entry* e = &self->entries[i];
        if (e->handle == 0) {
            if (e->loaded != 1) continue;
            fn_1_AAF60(self, i);
        }
        self->entries[i].handle->cur = cur;
    }
}

void fn_1_AAF60(Mgr* self, int idx) {
    LoadEntry(self, idx);
}

void fn_1_AB0E8(Mgr* self, unsigned key, unsigned char flip) {
    float uC4 = 0, uC8 = 0, uCC = 0, uD0 = 0;  // uninitialised in retail
    Entry* e = 0;
    int n = self->count;
    int off = 0;
    for (int k = 0; k < n; k++) {
        Entry* c = (Entry*)((char*)self->entries + off);
        if ((unsigned)c->handle == key) {
            e = c;
            break;
        }
        off += 0xCC;
    }
    if (e != 0 && e->link != -1) {
        if (e->ref == 0) return;
        float m[16], a[4], b[4];  // a/b: spare copies the retail frame keeps
        float p[16], q[16], r[3], s[16];
        fn_800A6E3C(p, (float*)((char*)e->ref + lbl_80242144->off));
        fn_800A6E3C(q, p);
        if (flip) {
            q[0x10 / 4] *= lbl_1_rodata_15004;
            q[0x14 / 4] *= lbl_1_rodata_15004;
            q[0x18 / 4] *= lbl_1_rodata_15004;
            q[0] *= lbl_1_rodata_15004;
            q[1] *= lbl_1_rodata_15004;
            q[2] *= lbl_1_rodata_15004;
        }
        a[0] = uC4; a[1] = uC8; a[2] = uCC; a[3] = uD0;
        b[0] = uC4; b[1] = uC8; b[2] = uCC; b[3] = uD0;
        m[0] = uC4; m[1] = uC8; m[2] = uCC; m[3] = uD0;
        r[0] = uC4; r[1] = uC8; r[2] = uCC;
        fn_800AAAA8(s, q, uCC, uC8, uC4);
        fn_1_6C33C(self->entries[e->link].handle, r);
        fn_1_6C3A8(self->entries[e->link].handle, s);
    }
}

void fn_1_AB280(Mgr* self, const char* name, int arr, int count) {
    int off;
    int i = off = 0;
    while (i < self->count) {
        if (strcmp((char*)self->entries + off + 0x44, name) == 0) goto found;
        i++;
        off += 0xCC;
    }
    i = -1;
found:
    if (i != -1) {
        self->entries[i].arr = (void*)arr;
        self->entries[i].arrCount = count;
    }
}

void fn_1_AB324(Mgr* self) {
    for (int i = 0; i < self->count; i++) {
        Entry* e = &self->entries[i];
        if (e->handle == 0) {
            if (e->loaded != 1) continue;
            LoadEntry(self, i);
        }
        self->entries[i].handle->cur = 0;
    }
    self->dirty = 1;
}

void fn_1_AB4F8(Mgr* self) {
    fn_1_AAC38(self);
    for (int i = 0; i < self->count; i++) {
        Entry* e = &self->entries[i];
        if (e->handle == 0) {
            if (e->loaded != 1) continue;
            LoadEntry(self, i);
        }
        if (self->entries[i].flagA6) {
            if (lbl_1_bss_2B3D9 == 0) {
                lbl_1_bss_2B3D9 = 1;
                lbl_1_bss_2B3D8 = 0;
            }
            if (lbl_1_bss_2B3D8 != 0 || fn_1_258D0(lbl_1_bss_84C0)->v == 0)
                fn_1_AAD14(self, i, 0xA, 0, -1);
        }
        if (self->entries[i].flagAC) fn_1_AAD14(self, i, 0xA, 0, -1);
        fn_1_6C0D8(self->entries[i].handle);
        Entry* e2 = &self->entries[i];
        if (e2->arr != 0 && e2->flagAC == 0) {
            for (int k = 0; k < self->entries[i].arrCount; k++)
                fn_1_AC02C((char*)self->entries[i].arr + k * 0x25C, self->entries[i].handle);
        }
    }
    if (self->dirty != 0) {
        self->dirty = 0;
        for (int i = 0; i < self->count; i++) {
            Entry* e = &self->entries[i];
            if (e->handle == 0) {
                if (e->loaded != 1) continue;
                LoadEntry(self, i);
            }
            self->entries[i].handle->cur = 0;
        }
    }
}

void fn_1_AB974(Mgr* self) {
    if (self->entries != 0) {
        for (int i = 0; i < self->count; i++) {
            if (self->entries[i].handle != 0) {
                fn_1_69010(lbl_1_bss_16CB0, self->entries[i].handle);
                self->entries[i].handle = 0;
            }
            if (self->entries[i].arr != 0) {
                char* cookie = (char*)self->entries[i].arr - 8;
                char* el = cookie + 8;
                for (int k = 0; k < *(int*)(cookie + 4); k++) {
                    fn_1_ABAF0(el, -1);
                    el += 0x25C;
                }
                Alloc* a = *(Alloc**)cookie;
                a->vt->free(a, cookie);
            }
            Entry* es = self->entries;
            if (es[i].ref != 0) {
                ReleaseRef(es[i].ref);
                es[i].ref = 0;
            }
        }
        self->alloc->vt->free(self->alloc, self->entries);
    }
    self->entries = 0;
    self->count = 0;
}
}
