// REL unit .text 0x9DFA0..0x9E8EC (kart physics): three passes over the
// entries appended to a container by fn_1_2359C8 (each pass: the elements
// from the old count to the new count at +0x2C).
//
// Pass 1: for each new entry, looks up its name, finds the entry's twin by
//   the sprintf'd name (fn_1_235974), builds a 0xB8-byte object with
//   fn_1_CAF38 and attaches it (+0x98) to both entries; the twin's sub
//   objects get type 0x1B at +0x1D0.
// Pass 2: while the global state (lbl_1_bss_1ED2C) asks for a pending
//   placement (+0x108 != 0 or mode +0x188 == 2) and the 4-char tags of the
//   entry name match the state tags, builds a start/end ray from the entry's
//   rotation (rows 1 and 2 of its matrix), casts it with fn_1_232BAC, and
//   stores the result (position, rotation) in the state (+0x150..+0x17C).
// Pass 3: tags the new entries with the id at lbl_1_data_FE60+0xE4.
//
// The retail frame (0x3C0 bytes) also holds many dead copies of the vectors
// and quaternions; they are not reproduced. Uninitialised read in retail:
// the w lane (sp+0x6C) of the rotation axis in pass 2 is never written; it
// only feeds the dead output of fn_1_5AF9C, so it is cleared here.

#pragma auto_inline off

extern "C" {
int sprintf(char*, const char*, ...);
char* strncpy(char*, const char*, unsigned);
char* strcpy(char*, const char*);
double cos(double);
double sin(double);

struct V4 {
    float x, y, z, w;
};
// scalar at +0, vector at +0x10: the rotation block at object +0x40
struct Quat {
    float w;
    float pad[3];
    V4 v;
};

struct Obj {  // entry sub object (entry +0x94); vtable at +0
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();  // vtable +0x20
    char pad[0x2c];
    V4 pos;  // 0x30
    Quat rot;  // 0x40
    char pad2[0x22c];
    int childCount;  // 0x28C
    char** children;  // 0x290 (element: +0x1D0 = type)
};
struct Entry {
    char pad[0x94];
    Obj* obj;  // 0x94
    int tag;   // 0x98
};
struct Cont {
    char pad[0x2C];
    int count;  // 0x2C
};
struct NameRec {
    char* name;
    char pad[0x8];
    unsigned char flag;  // 0xC
    char pad2[0x1f];
};
struct NameTab {
    char pad[8];
    NameRec* recs;  // 8
    int count;      // 0xC
};
struct Alloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(int size);  // vtable +0x1C
};
struct State {
    char pad0[0x34];
    NameTab* names;  // 0x34
    char pad1[0x74];
    int mode;  // 0xAC
    char pad2[0x58];
    signed char pending;  // 0x108
    char pad3[0xb];
    char tagA[5];  // 0x114
    char tagB[5];  // 0x119
    char pad4[0x32];
    V4 hit;  // 0x150
    float qw;  // 0x160
    char pad5[0xc];
    V4 qv;  // 0x170
    unsigned char hasHit;  // 0x180
    char pad6[0x7];
    int kind;  // 0x188
};
struct Mgr {
    char pad[0x54];
    void* pool;  // 0x54
};
struct World {
    char pad[0x30];
    V4 hit;  // 0x30
};
struct Env {
    char pad[0x74];
    World* world;  // 0x74
};

int fn_8003D81C(const char*, const char*);
Entry* fn_1_235C98(Cont*, int);
char* fn_1_231510(void*, void*);
int fn_1_235974(Cont*, unsigned, const char*);
void fn_1_2359C8(Cont*, unsigned, const char*, int);
Alloc* fn_1_136A10(void*, int);
void* fn_1_CAF38(void* self, Alloc* a, V4* pos, Quat* rot, int idx, Cont* cont,
                 Obj* o2, Obj* o1);
void fn_1_CB56C(void*, unsigned char);
void fn_1_2D6E8(void*, void*);
void fn_1_2921D8(void*, unsigned);
void fn_1_9E8EC(V4* out, const Quat* in);
void fn_800A66FC(float* mtx);
void fn_800AAF98(const V4* q, float* mtx);
unsigned char fn_1_232BAC(void*, V4*, V4*, int, int);
void fn_1_5AF9C(Quat* out, Quat* a, Quat* b);

extern char lbl_1_data_FE60[];
extern Env* lbl_1_bss_60E68;
extern State* lbl_1_bss_1ED2C;
extern Mgr* lbl_1_bss_730;
extern void* lbl_1_bss_967C;
extern float lbl_1_rodata_14CC0;  // 1.0f
extern float lbl_1_rodata_14CC4;  // 8.0f
extern float lbl_1_rodata_14CC8;  // 3.0f
extern float lbl_1_rodata_14CCC;  // -20.0f
extern float lbl_1_rodata_14CD0;  // 0.0f
extern double lbl_1_rodata_14CD8; // 1.57075f as double

void fn_1_9DFA0(Cont* self, unsigned key) {
    char* d = lbl_1_data_FE60;
    char buf[256];
    int i = self->count;
    fn_1_2359C8(self, key, d + 0xE8, 1);
    int n = self->count;
    for (; i < n; i++) {
        Entry* e = fn_1_235C98(self, i);
        char* nm = fn_1_231510(lbl_1_bss_60E68, e->obj);
        sprintf(buf, d + 0xF8, nm + 14);
        Entry* e2 = fn_1_235C98(self, fn_1_235974(self, key, buf));
        NameTab* tab = lbl_1_bss_1ED2C->names;
        NameRec* found = 0;
        for (int j = 0; j < tab->count; j++) {
            if (fn_8003D81C(tab->recs[j].name, nm + 14) == 0) {
                found = &tab->recs[j];
                break;
            }
        }
        int idx = found ? (int)(found - tab->recs) : -1;
        Obj* o2 = e2->obj;
        unsigned char flag = lbl_1_bss_1ED2C->names->recs[idx].flag;
        Obj* o1 = e->obj;
        Quat q2 = o2->rot;
        V4 p2 = o2->pos;
        Alloc* a = fn_1_136A10(lbl_1_bss_730->pool, 1);
        void* o = a->alloc(0xB8);
        if (o != 0)
            o = fn_1_CAF38(o, a, &p2, &q2, idx, self, o2, o1);
        fn_1_CB56C(o, flag);
        fn_1_2D6E8(lbl_1_bss_967C, o);
        e->tag = (int)o;
        fn_1_2921D8(e->obj, 0x800);
        e2->tag = (int)o;
        fn_1_2921D8(e2->obj, 0x800);
        e2->obj->v6();
        for (int k = 0; k < e2->obj->childCount; k++)
            *(int*)(e2->obj->children[k] + 0x1D0) = 0x1B;
    }

    i = self->count;
    fn_1_2359C8(self, key, d + 0x104, 1);
    n = self->count;
    for (; i < n; i++) {
        Entry* e = fn_1_235C98(self, i);
        State* g = lbl_1_bss_1ED2C;
        unsigned char two = g->kind == 2;
        if (g->pending != 0 || two) {
            char* nm = fn_1_231510(lbl_1_bss_60E68, e->obj);
            char a0[8], a1[8], b0[8], b1[8];  // a0/a1: tags of the entry, b0/b1: expected
            strncpy(a0, nm + 12, 4);
            a0[4] = 0;
            strncpy(a1, nm + 17, 4);
            a1[4] = 0;
            int ok = 1;
            if (two) {
                switch (lbl_1_bss_1ED2C->mode) {
                case 14:
                    strcpy(b0, d + 0x114);
                    strcpy(b1, d + 0x11C);
                    break;
                case 15:
                    strcpy(b0, d + 0x11C);
                    strcpy(b1, d + 0x124);
                    break;
                case 16:
                    strcpy(b0, d + 0x124);
                    strcpy(b1, d + 0x12C);
                    break;
                case 17:
                    strcpy(b0, d + 0x12C);
                    strcpy(b1, d + 0x134);
                    break;
                default:
                    ok = 0;
                    break;
                }
            } else {
                State* s = lbl_1_bss_1ED2C;
                strncpy(b1, s->tagA, 4);
                b1[4] = 0;
                strncpy(b0, s->tagB, 4);
                b0[4] = 0;
            }
            if (ok && fn_8003D81C(b0, a0) == 0 && fn_8003D81C(a1, b1) == 0) {
                Obj* o = e->obj;
                Quat rq = o->rot;
                V4 qv;
                fn_1_9E8EC(&qv, &rq);
                float mtx[16];
                fn_800A66FC(mtx);
                fn_800AAF98(&qv, mtx);
                // rows 1 (up) and 2 (forward) of the rotation matrix
                float* up = &mtx[4];
                float* fw = &mtx[8];
                float s8 = lbl_1_rodata_14CC4;
                float s3 = lbl_1_rodata_14CC8;
                float sm = lbl_1_rodata_14CCC;
                V4 from, to;
                from.x = up[0] * s8 + fw[0] * s3 + o->pos.x;
                from.y = up[1] * s8 + fw[1] * s3 + o->pos.y;
                from.z = up[2] * s8 + fw[2] * s3 + o->pos.z;
                from.w = lbl_1_rodata_14CC0;
                to.x = fw[0] * sm + from.x;
                to.y = fw[1] * sm + from.y;
                to.z = fw[2] * sm + from.z;
                to.w = lbl_1_rodata_14CC0;
                World* w = lbl_1_bss_60E68->world;
                if (fn_1_232BAC(w, &from, &to, 0, 0) != 0)
                    to = w->hit;
                Quat r = e->obj->rot;
                if (two) {
                    Quat q;
                    V4 axis;
                    axis.x = lbl_1_rodata_14CD0;
                    axis.y = lbl_1_rodata_14CD0;
                    axis.z = lbl_1_rodata_14CC0;
                    axis.w = 0.0f;
                    q.w = (float)cos(lbl_1_rodata_14CD8);
                    float sn = (float)sin(lbl_1_rodata_14CD8);
                    q.v.x = axis.x * sn;
                    q.v.y = axis.y * sn;
                    q.v.z = axis.z * sn;
                    q.v.w = axis.w;
                    Quat out;
                    fn_1_5AF9C(&out, &r, &q);
                }
                State* st = lbl_1_bss_1ED2C;
                st->hasHit = 1;
                st->hit = to;
                st->qw = r.w;
                st->qv = r.v;
                lbl_1_bss_1ED2C->pending = 0;
            }
        }
        e->tag = *(int*)(d + 0xD0);
        fn_1_2921D8(e->obj, 0x800);
    }

    i = self->count;
    fn_1_2359C8(self, key, d + 0x13C, 1);
    n = self->count;
    for (; i < n; i++) {
        Entry* e = fn_1_235C98(self, i);
        e->tag = *(int*)(d + 0xE4);
        fn_1_2921D8(e->obj, 0x800);
    }
}
}
