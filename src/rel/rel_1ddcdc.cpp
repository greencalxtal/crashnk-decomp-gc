// REL unit .text 0x1DDCDC..0x1DE540: sprite pool with an active and a free
// list (ticked by rel_1ddbf4.cpp): render callback, quad emission, setup and
// spawn. Names are placeholders: only offsets and call targets are verified
// from retail.

typedef unsigned char u8;
typedef signed short s16;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

extern "C" void fn_800590E4(void* p);

struct Node {
    Node* next;  // 0x00
    Node* prev;  // 0x04
    f32 x, y, z;  // 0x08
    f32 alpha;    // 0x14
    f32 size;     // 0x18
    f32 s;        // 0x1C
    f32 c;        // 0x20
    u8 active;    // 0x24
    u8 pad25[3];
    f32 max;  // 0x28
};

struct List {
    Node* next;
    Node* prev;
    Node* end() { return (Node*)this; }
    bool empty() { return prev == end() && next == end(); }
    void reset() {
        next = end();
        prev = end();
    }
    void push(Node* n) {
        n->next = next;
        n->prev = end();
        next->prev = n;
        next = n;
    }
};

static inline void unlink(Node* n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->next = 0;
    n->prev = 0;
}

struct Obj {
    u8 pad00[0x20];
    f32 field20;  // 0x20
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    u32 count;    // 0x3C
    Node* nodes;  // 0x40
    List used;    // 0x44
    List spare;   // 0x4C
    u8* geom;     // 0x54
    f32 wait;     // 0x58
};

struct Fx {
    void* obj;  // 0x0
    u32 n;      // 0x4
    f32 f[7];   // 0x8
};

struct Lock {  // fn_800D84A4 descriptor
    u32 w0, w1, w2;
    void* buf;  // 0x0C
    u8* ptr;    // 0x10
    u32 stride;  // 0x14
    u32 w6;
};

struct RefObj {
    void** vt;  // 0x00
    u32 rc;     // 0x04
    s16 h8;     // 0x08
    s16 hA;     // 0x0A
};

struct Ref {
    RefObj* p;
    Ref() { p = 0; }
    Ref& operator=(RefObj* n) {
        if (n) n->rc++;
        release();
        p = n;
        return *this;
    }
    ~Ref() { release(); }
    void release() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};

struct Vec {
    u32 pad0[2];
    s32 count;  // 0x08
    s32 cap;    // 0x0C
    RefObj** data;  // 0x10
    u32 pad14[2];
    void (*cb)(RefObj*, void*);  // 0x1C
};

struct Pool {
    u8 pad0[8];
    s32 cap;        // 0x08
    u32 pad0C;
    RefObj** data;  // 0x10
    s32 count;      // 0x14
};

struct Table {
    u8 pad0[0x10];
    Vec** data;  // 0x10
};

struct State {
    u8 pad0[0x10];
    Table* table;  // 0x10
    u8 pad14[0x1C];
    void* arg;  // 0x30
    u8 pad34[0x10];
    s32* base;  // 0x44
};

struct Ctx {
    u8 pad0[0x34];
    State* state;  // 0x34
    u8 pad38[0x10];
    Pool* pool;  // 0x48
    u8 pad4C[0x18];
    u8 field64[4];  // 0x64
};

extern "C" {
extern const f32 lbl_1_rodata_17318;  // 0.0f
extern const f32 lbl_1_rodata_1731C;  // 1.0f
extern const f32 lbl_1_rodata_17320[];  // { 255.0f, 0.0f }
extern s32 lbl_1_bss_58960;
void fn_80093924();
void fn_8012E2EC(Pool* p, void (*cb)());
void fn_800282F4(Vec* v, s32 n, s32 size);
void fn_800F7BCC(State* s, Vec* v, s32 idx);
void* fn_801362B8(Ctx* ctx, Obj* self);
void fn_800D84A4(Lock* l);
void fn_1_1E92BC(void* geom, Lock* l, s32 a);
void fn_1_1E92FC(void* geom, Lock* l, s32 a);
void* fn_8005A648(void* self, u32 size);
int fn_1_1DDA18(Obj* self, Fx* fx);
void fn_80112E94(void* a, void* b);

void fn_1_1DDF1C(Obj* self, Ctx* ctx);
void fn_1_1DE064(Obj* self, Node* n, s32* count, u8** pos, u32 posStride, u8** col, u32 colStride);

void* fn_1_1DDCDC(Ctx* ctx, Obj* self) {
    if (self->used.empty()) {
        return 0;
    }
    fn_1_1DDF1C(self, ctx);
    Pool* pool = ctx->pool;
    Ref h;
    if (pool->count >= pool->cap) {
        fn_8012E2EC(pool, fn_80093924);
    }
    h = pool->data[pool->count++];
    ((void (*)(RefObj*, void*))h.p->vt[0x74 / 4])(h.p, ctx->field64);

    State* st = ctx->state;
    RefObj* obj = h.p;
    s32 idx = st->base[obj->h8] + obj->hA;
    Vec* v = st->table->data[idx];
    RefObj* item = obj;
    s32 n = v->count;
    if (n < v->cap) {
        v->count = n + 1;
    } else {
        fn_800282F4(v, n + 1, 4);
    }
    v->data[n] = item;
    fn_800F7BCC(st, v, idx);

    void* result = fn_801362B8(ctx, self);

    idx = st->base[h.p->h8] + h.p->hA;
    v = st->table->data[idx];
    RefObj* last = v->data[v->count - 1];
    if (v->cb != 0) {
        v->cb(last, st->arg);
    }
    v->count--;
    fn_800F7BCC(st, v, idx);
    return result;
}

void fn_1_1DDF1C(Obj* self, Ctx* ctx) {
    Lock col;
    Lock pos;
    fn_800D84A4(&col);
    fn_800D84A4(&pos);
    void* buf = *(void**)(*(u8**)(self->geom + 0x34 + lbl_1_bss_58960 * 4) + 0xC);
    col.w1 = 2;
    col.w0 = 0;
    col.w2 = 0;
    col.buf = buf;
    pos.w1 = 0;
    pos.w0 = 0;
    pos.w2 = 0;
    pos.buf = buf;
    fn_1_1E92BC(self->geom, &col, 1);
    fn_1_1E92BC(self->geom, &pos, 1);
    u8* colPtr = col.ptr;
    u8* posPtr = pos.ptr;
    s32 count = 0;
    for (Node* n = self->used.next; n != self->used.end(); n = n->next) {
        fn_1_1DE064(self, n, &count, &posPtr, pos.stride, &colPtr, col.stride);
    }
    fn_1_1E92FC(self->geom, &col, 0);
    fn_1_1E92FC(self->geom, &pos, 0);
    void* g = self->geom;
    ((void (*)(void*, s32, u32, s32))(*(void***)g)[0x90 / 4])(g, 3, ((u32)count / 6) * 2, 0);
}
}

static inline void emit(f32 x, f32 y, Node* n, u8** pos, u32 posStride, u8** col, u32 colStride, u32 color) {
    ((f32*)*pos)[0] = n->x + x;
    ((f32*)*pos)[1] = n->y + y;
    ((f32*)*pos)[2] = n->z;
    *pos += posStride;
    *(u32*)*col = color;
    *col += colStride;
}

extern "C" {
void fn_1_1DE064(Obj* self, Node* n, s32* count, u8** pos, u32 posStride, u8** col, u32 colStride) {
    s32 a = (s32)(lbl_1_rodata_17320[0] * n->alpha);
    if (a >= 255) a = 255;
    if (a < 0) a = 0;
    u32 color = (a << 24) | 0xFFFFFF;
    f32 c = n->size * n->c;
    f32 s = n->size * n->s;
    f32 lo = -c - s;
    f32 mid = c - s;
    f32 hi = c + s;
    f32 neg = -c + s;
    emit(neg, lo, n, pos, posStride, col, colStride, color);
    emit(lo, mid, n, pos, posStride, col, colStride, color);
    emit(mid, hi, n, pos, posStride, col, colStride, color);
    emit(mid, hi, n, pos, posStride, col, colStride, color);
    emit(hi, neg, n, pos, posStride, col, colStride, color);
    emit(neg, lo, n, pos, posStride, col, colStride, color);
    *count += 6;
}

int fn_1_1DE2B8(Obj* self, Fx* fx) {
    if (self->count != 0 || fx->n == 0) {
        return 0;
    }
    self->count = fx->n;
    self->field20 = fx->f[0];
    self->field24 = fx->f[1];
    self->field30 = fx->f[2];
    self->field34 = fx->f[3];
    self->field28 = fx->f[4];
    self->field2C = fx->f[5];
    self->field38 = fx->f[6];
    self->nodes = (Node*)fn_8005A648(self, self->count * sizeof(Node) );
    self->used.reset();
    self->spare.reset();
    for (u32 i = 0; i < self->count; i++) {
        Node* m = &self->nodes[i];
        m->next = 0;
        m->prev = 0;
        self->spare.push(&self->nodes[i]);
    }
    fn_1_1DDA18(self, fx);
    if (fx->obj != 0) {
        fn_80112E94(fx->obj, self);
    }
    return 1;
}

int fn_1_1DE3EC(Obj* self, f32* dir, f32* at, f32 scale) {
    if (self->wait > lbl_1_rodata_17318) {
        return 1;
    }
    self->wait = self->field38;
    if (self->spare.empty()) {
        // No free node: recycle the oldest live one.
        Node* old = self->used.prev;
        unlink(old);
        self->spare.push(old);
    }
    Node* n = self->spare.prev;
    unlink(n);
    self->used.push(n);
    n->x = at[0];
    n->y = at[1];
    n->z = at[2];
    n->max = self->field34 * scale;
    n->alpha = self->field30;
    n->size = self->field20;
    n->active = 1;
    n->c = lbl_1_rodata_1731C * dir[0] + lbl_1_rodata_17318 * dir[1];
    n->s = lbl_1_rodata_1731C * dir[1] - lbl_1_rodata_17318 * dir[0];
    return 1;
}
}
