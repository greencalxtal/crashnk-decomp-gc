// main_rel unit .text 0x2B77D0-0x2B9334: Havok triangle-mesh validation
// (degenerate/duplicate triangles, edge manifoldness and winding, vertex
// valence) and the vector insert instantiations it uses.
#include "dolphin/types.h"

#pragma use_lmw_stmw on

struct Tri {
    u16 v[3];
};

struct Edge {
    u16 a;
    u16 b;
    u8 flip;
};

struct IntVec {
    u32 cap;
    u32 size;
    int* data;
};

struct EdgeVec {
    u32 cap;    // 0x00
    u32 size;   // 0x04
    Edge* data; // 0x08
};

struct KeyVec {
    u32 cap;
    u32 size;
    u64* data;
};

struct VecVec {
    u32 cap;
    u32 size;
    IntVec* data;
};

struct BitVec {
    u32 cap;    // in bits
    u32 size;   // in bits
    u32* data;
};

struct BitIter {
    BitVec* vec;
    u32 off;
};

struct Shape {
    u8 pad00[0x14];
    s32 nVerts; // 0x14
    u8 pad18[8];
    s32 nTris;  // 0x20
    Tri* tris;  // 0x24
};

struct ShapeInfo {
    s32 nVerts;         // 0x00
    IntVec valence;     // 0x04
    IntVec vec10;       // 0x10
    BitVec winding;     // 0x1C
    EdgeVec edges;      // 0x28
    VecVec edgeTris;    // 0x34
    IntVec degenerate;  // 0x40
    IntVec duplicate;   // 0x4C
    IntVec vec58;       // 0x58
    s32 badEdge;        // 0x64
    u8 edgeError;       // 0x68
    u8 pad69[3];
    s32 components;     // 0x6C
    s32 error;          // 0x70
    u8 failed;          // 0x74
    u8 hasBadEdge;      // 0x75
    u8 pad76[2];
    s32 vertState;      // 0x78: state words are 0 unchecked, 1 ok, 2 bad
    s32 valenceState;   // 0x7C
    s32 edgeState;      // 0x80
    s32 triState;       // 0x84
    s32 connState;      // 0x88
    s32 state8C;        // 0x8C
    s32 state90;        // 0x90
    s32 state94;        // 0x94
};

extern "C" {
extern s32 lbl_1_data_38B98; // 0
extern s32 lbl_1_data_38B9C; // 1
extern u8 lbl_1_data_38BA0[]; // true
extern char __files[];
extern char lbl_1_rodata_1C448[];

void abort(void);
int fprintf(void* stream, const char* fmt, ...);
void* fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void* p);
void fn_1_23A1C8(void* list, void* slot, int n, void* item);
void fn_1_247D70(void* self);
void fn_1_247E40(void* self);
void fn_1_247EC0(void* self, int flag);
void fn_1_2574E0(void* vec, u32 n, void* value);
void fn_1_278570(void* dest, void* src); // IntVec copy constructor
void* fn_1_28A67C(void* dest, void* src); // IntVec assignment
u8 fn_1_2B763C(Shape* self, ShapeInfo* info, u8 stop); // stop is ignored
void fn_1_2B9334(BitVec* v, BitIter* pos, u32 n, const u8* value);

u8 fn_1_2B77D0(Shape* self, ShapeInfo* info, u8 stop);
u8 fn_1_2B7A74(Shape* self, ShapeInfo* info, u8 stop);
void fn_1_2B7EB8(Shape* self, EdgeVec* out);
u8 fn_1_2B84E4(BitVec* s, u32 v);
void fn_1_2B8510(BitVec* s, u32 v, u8 set);
void fn_1_2B8558(BitIter* ret, BitVec* v, const BitIter* pos,
                 const u8* value);
void fn_1_2B85D8(KeyVec* v, u64* pos, u32 n, const u64* value);
void fn_1_2B8A00(EdgeVec* v, Edge* pos, u32 n, const Edge* value);
void fn_1_2B8FF8(VecVec* v, IntVec* pos, u32 n, IntVec* value);
}

static inline void SetEdge(Edge& e, u16 a, u16 b) {
    if (a < b) {
        e.a = a;
        e.b = b;
        e.flip = 0;
    } else {
        e.a = b;
        e.b = a;
        e.flip = 1;
    }
}

static inline Edge* FindEdge(EdgeVec* v, u16 a, u16 b) {
    Edge* it = v->data;
    Edge* end = v->data + v->size;
    for (; it != end; it++) {
        u8 same = 0;
        if ((it->a == a && it->b == b) || (it->a == b && it->b == a)) {
            same = 1;
        }
        if (same) {
            break;
        }
    }
    return it;
}

extern "C" u8 fn_1_2B77D0(Shape* self, ShapeInfo* info, u8 stop) {
    if (info->triState != 0) {
        return 0;
    }
    u32 nTris = self->nTris;
    s32 nVerts = self->nVerts;
    KeyVec keys;
    keys.cap = 0;
    keys.size = 0;
    Tri* tris = self->tris;
    keys.data = 0;
    for (u32 i = 0; i < nTris; i++) {
        u16 a = tris[i].v[0];
        u16 b = tris[i].v[1];
        u16 c = tris[i].v[2];
        u16 lo = a < b ? (a < c ? a : c) : (b < c ? b : c);
        u16 hi = a > b ? (a > c ? a : c) : (b > c ? b : c);
        u16 mid = a + b + c - lo - hi;
        if (lo >= nVerts || mid >= nVerts || hi >= nVerts || lo == mid ||
            mid == hi) {
            fn_1_23A1C8(&info->degenerate,
                        info->degenerate.data + info->degenerate.size, 1, &i);
            if (stop) {
                info->triState = 2;
                if (keys.data != 0) {
                    fn_1_236D24(keys.data);
                }
                return 0;
            }
        }
        u64 key = lo + ((u64)mid << 16) + ((u64)hi << 32);
        u64* it = keys.data;
        u64* end = keys.data + keys.size;
        for (; it != end; it++) {
            if (*it == key) {
                break;
            }
        }
        if (it == end) {
            fn_1_2B85D8(&keys, keys.data + keys.size, 1, &key);
        } else {
            fn_1_23A1C8(&info->duplicate,
                        info->duplicate.data + info->duplicate.size, 1, &i);
            if (stop) {
                info->triState = 2;
                if (keys.data != 0) {
                    fn_1_236D24(keys.data);
                }
                return 0;
            }
        }
    }
    if (info->degenerate.size != 0 || info->duplicate.size != 0) {
        info->triState = 2;
        if (keys.data != 0) {
            fn_1_236D24(keys.data);
        }
        return 0;
    }
    info->triState = 1;
    if (keys.data != 0) {
        fn_1_236D24(keys.data);
    }
    return 1;
}

extern "C" u8 fn_1_2B7A74(Shape* self, ShapeInfo* info, u8 stop) {
    if (info->edgeState != 0) {
        return 0;
    }
    u32 nTris = self->nTris;
    Tri* tris = self->tris;
    IntVec counts;
    counts.cap = 0;
    counts.size = 0;
    counts.data = 0;
    for (u32 i = 0; i < nTris; i++) {
        u16 a = tris[i].v[0];
        u16 b = tris[i].v[1];
        u16 c = tris[i].v[2];
        Edge e[3];
        SetEdge(e[0], a, b);
        SetEdge(e[1], b, c);
        SetEdge(e[2], c, a);
        for (int j = 0; j < 3; j++) {
            Edge cur = e[j];
            Edge* it = FindEdge(&info->edges, cur.a, cur.b);
            if (it == info->edges.data + info->edges.size) {
                fn_1_2B8A00(&info->edges, it, 1, &cur);
                fn_1_23A1C8(&counts, counts.data + counts.size, 1,
                            &lbl_1_data_38B9C);
                BitIter pos;
                pos.vec = &info->winding;
                pos.off = info->winding.size;
                BitIter inserted;
                fn_1_2B8558(&inserted, &info->winding, &pos, lbl_1_data_38BA0);
                IntVec list;
                int tri = i;
                list.cap = 0;
                list.size = 0;
                list.data = 0;
                fn_1_23A1C8(&list, list.data, 1, &tri);
                fn_1_2B8FF8(&info->edgeTris,
                            info->edgeTris.data + info->edgeTris.size, 1,
                            &list);
                if (list.data != 0) {
                    fn_1_236D24(list.data);
                }
            } else {
                int k = it - info->edges.data;
                counts.data[k]++;
                int tri = i;
                IntVec* list = &info->edgeTris.data[k];
                fn_1_23A1C8(list, list->data + list->size, 1, &tri);
                if (cur.flip == it->flip) {
                    fn_1_2B8510(&info->winding, k, 0);
                }
                if (counts.data[k] > 2 || !fn_1_2B84E4(&info->winding, k)) {
                    if (stop) {
                        info->hasBadEdge = 1;
                        info->edgeError = 1;
                        info->badEdge = k;
                        info->edgeState = 2;
                        if (counts.data != 0) {
                            fn_1_236D24(counts.data);
                        }
                        return 0;
                    }
                }
            }
        }
    }
    for (u32 k = 0; k < counts.size; k++) {
        if (counts.data[k] != 2) {
            if (stop) {
                info->hasBadEdge = 1;
                info->badEdge = k;
            }
            info->edgeError = 1;
            info->edgeState = 2;
            if (counts.data != 0) {
                fn_1_236D24(counts.data);
            }
            return 0;
        }
        if (!fn_1_2B84E4(&info->winding, k)) {
            info->edgeError = 1;
            info->edgeState = 2;
            if (counts.data != 0) {
                fn_1_236D24(counts.data);
            }
            return 0;
        }
    }
    info->edgeState = 1;
    if (counts.data != 0) {
        fn_1_236D24(counts.data);
    }
    return 1;
}

extern "C" void fn_1_2B7EB8(Shape* self, EdgeVec* out) {
    s32 nTris = self->nTris;
    Tri* tris = self->tris;
    for (s32 i = 0; i < nTris; i++) {
        u16 a = tris[i].v[0];
        u16 b = tris[i].v[1];
        u16 c = tris[i].v[2];
        Edge e;
        SetEdge(e, a, b);
        Edge* it = FindEdge(out, e.a, e.b);
        if (it == out->data + out->size) {
            fn_1_2B8A00(out, it, 1, &e);
        }
        SetEdge(e, b, c);
        it = FindEdge(out, e.a, e.b);
        if (it == out->data + out->size) {
            fn_1_2B8A00(out, it, 1, &e);
        }
        SetEdge(e, c, a);
        it = FindEdge(out, e.a, e.b);
        if (it == out->data + out->size) {
            fn_1_2B8A00(out, it, 1, &e);
        }
    }
}

static inline u8 CheckVerts(Shape* self, ShapeInfo* info) {
    if (info->vertState == 0) {
        info->nVerts = self->nVerts;
        if (info->nVerts < 4) {
            info->vertState = 2;
        } else {
            info->vertState = 1;
            return 1;
        }
    }
    return 0;
}

static inline u8 CheckValence(Shape* self, ShapeInfo* info) {
    if (info->valenceState != 0) {
        return 0;
    }
    fn_1_2574E0(&info->valence, self->nVerts, &lbl_1_data_38B98);
    s32 nTris = self->nTris;
    Tri* tris = self->tris;
    for (s32 i = 0; i < nTris; i++) {
        info->valence.data[tris[i].v[0]]++;
        info->valence.data[tris[i].v[1]]++;
        info->valence.data[tris[i].v[2]]++;
    }
    for (s32 v = 0; v < self->nVerts; v++) {
        if (info->valence.data[v] < 3) {
            info->valenceState = 2;
            return 0;
        }
    }
    info->valenceState = 1;
    return 1;
}

extern "C" u8 fn_1_2B8118(Shape* self, ShapeInfo* info, u8 stop) {
    info->valence.size = 0;
    info->vec10.size = 0;
    info->winding.size = 0;
    fn_1_247D70(&info->edges);
    fn_1_247E40(&info->edgeTris);
    info->degenerate.size = 0;
    info->duplicate.size = 0;
    fn_1_247D70(&info->vec58);
    info->error = 0;
    info->failed = 0;
    info->hasBadEdge = 0;
    info->nVerts = 0;
    info->edgeError = 0;
    info->badEdge = -1;
    info->components = -1;
    info->vertState = 0;
    info->valenceState = 0;
    info->edgeState = 0;
    info->triState = 0;
    info->connState = 0;
    info->state8C = 0;
    info->state90 = 0;
    info->state94 = 0;
    if (!CheckVerts(self, info) && stop) {
        info->error = 1;
        info->failed = 1;
        return 0;
    }
    if (!CheckValence(self, info) && stop) {
        info->error = 2;
        info->failed = 1;
        return 0;
    }
    if (!fn_1_2B7A74(self, info, stop) && stop) {
        info->error = 3;
        info->failed = 1;
        return 0;
    }
    if (!fn_1_2B77D0(self, info, stop) && stop) {
        info->error = 4;
        info->failed = 1;
        return 0;
    }
    if (!fn_1_2B763C(self, info, stop) && stop) {
        info->error = 5;
        info->failed = 1;
        return 0;
    }
    if (info->vertState == 1 && info->valenceState == 1 &&
        info->edgeState == 1 && info->triState == 1 && info->connState == 1) {
        return 1;
    }
    return 0;
}

extern "C" u8 fn_1_2B84E4(BitVec* s, u32 v) {
    return (s->data[v >> 5] & (1 << (v & 31))) != 0;
}

extern "C" void fn_1_2B8510(BitVec* s, u32 v, u8 set) {
    u32 mask = 1 << (v & 31);
    u32 word = v >> 5;
    if (set) {
        s->data[word] |= mask;
    } else {
        s->data[word] &= ~mask;
    }
}

extern "C" void fn_1_2B8558(BitIter* ret, BitVec* v, const BitIter* pos,
                            const u8* value) {
    u32 off = pos->off;
    BitIter at = *pos;
    fn_1_2B9334(v, &at, 1, value);
    ret->vec = v;
    ret->off = off;
}

extern "C" void fn_1_2B85D8(KeyVec* v, u64* pos, u32 n, const u64* value) {
    if (n != 0) {
        if (n > 0x1FFFFFFF || v->size > 0x1FFFFFFF - n) {
            fprintf(&__files[0xa0], lbl_1_rodata_1C448);
            abort();
        }
        u32 newSize = v->size + n;
        if (newSize <= v->cap) {
            u64* end = v->data + v->size;
            u32 after = end - pos;
            // retail only rebases a value at or past pos + n
            if (pos + n <= value && value < end) {
                value += n;
            }
            if (after != 0) {
                for (u64* src = end; src > pos;) {
                    --src;
                    src[n] = *src;
                }
            }
            for (u32 i = 0; i < n; i++) {
                pos[i] = *value;
            }
            v->size += n;
        } else {
            u64* old = v->data;
            u32 at = pos - old;
            u32 cap = v->cap != 0 ? v->cap : 1;
            while (newSize > cap) {
                if (cap < 0x0FFFFFFF) {
                    cap <<= 1;
                } else {
                    cap = 0x1FFFFFFF;
                }
            }
            v->data = (u64*)fn_1_236CD0(cap * 8, 0xe);
            u64* dst = v->data + at;
            for (u32 i = 0; i < n; i++) {
                dst[i] = *value;
            }
            if (old != 0) {
                u64* src = old;
                u64* out = v->data;
                u64* mid = old + at;
                while (src < mid) {
                    *out++ = *src++;
                }
                u64* end = old + v->size;
                out = v->data + at + n;
                while (mid < end) {
                    *out++ = *mid++;
                }
                fn_1_236D24(old);
            }
            v->size = newSize;
            v->cap = cap;
        }
    }
}

static inline void Construct(Edge* dst, const Edge* src) {
    if (dst != 0) {
        *dst = *src;
    }
}

extern "C" void fn_1_2B8A00(EdgeVec* v, Edge* pos, u32 n, const Edge* value) {
    if (n != 0) {
        if (n > 0x2AAAAAAA || v->size > 0x2AAAAAAA - n) {
            fprintf(&__files[0xa0], lbl_1_rodata_1C448);
            abort();
        }
        u32 newSize = v->size + n;
        if (newSize <= v->cap) {
            Edge* end = v->data + v->size;
            u32 after = end - pos;
            if (n > after) {
                Edge* out = end;
                while (n > after) {
                    Construct(out, value);
                    out++;
                    n--;
                    v->size++;
                }
                for (Edge* src = pos; src < end; src++, out++) {
                    Construct(out, src);
                    v->size++;
                }
            } else {
                Edge* out = end;
                for (Edge* src = end - n; src < end; src++, out++) {
                    Construct(out, src);
                    v->size++;
                }
                Edge* stopAt = pos + (after - n);
                if (pos + n <= value && value < end) {
                    value += n;
                }
                Edge* dst = end;
                for (Edge* src = stopAt; src > pos;) {
                    *--dst = *--src;
                }
            }
            for (u32 i = 0; i < n; i++) {
                pos[i] = *value;
            }
        } else {
            EdgeVec tmp;
            tmp.cap = 0;
            tmp.size = 0;
            tmp.data = 0;
            u32 cap = v->cap != 0 ? v->cap : 1;
            while (newSize > cap) {
                if (cap < 0x15555555) {
                    cap <<= 1;
                } else {
                    cap = 0x2AAAAAAA;
                }
            }
            Edge* out = (Edge*)fn_1_236CD0(cap * 6, 0xe);
            tmp.cap = cap;
            tmp.data = out;
            Edge* src = v->data;
            Edge* end = src + v->size;
            for (; src < pos; src++, out++) {
                Construct(out, src);
                tmp.size++;
            }
            for (u32 i = 0; i < n; i++, out++) {
                Construct(out, value);
                tmp.size++;
            }
            for (; src < end; src++, out++) {
                Construct(out, src);
                tmp.size++;
            }
            if (&tmp != v) {
                u32 c = tmp.cap;
                tmp.cap = v->cap;
                v->cap = c;
                Edge* d = tmp.data;
                tmp.data = v->data;
                v->data = d;
                u32 s = tmp.size;
                tmp.size = v->size;
                v->size = s;
            }
            tmp.size = 0;
            if (tmp.data != 0) {
                fn_1_236D24(tmp.data);
            }
        }
    }
}

extern "C" void fn_1_2B8FF8(VecVec* v, IntVec* pos, u32 n, IntVec* value) {
    if (n != 0) {
        if (n > 0x15555555 || v->size > 0x15555555 - n) {
            fprintf(&__files[0xa0], lbl_1_rodata_1C448);
            abort();
        }
        u32 newSize = v->size + n;
        if (newSize <= v->cap) {
            IntVec* end = v->data + v->size;
            u32 after = end - pos;
            if (n > after) {
                IntVec* out = end;
                while (n > after) {
                    if (out != 0) {
                        fn_1_278570(out, value);
                    }
                    out++;
                    n--;
                    v->size++;
                }
                for (IntVec* src = pos; src < end; src++, out++) {
                    if (out != 0) {
                        fn_1_278570(out, src);
                    }
                    v->size++;
                }
            } else {
                IntVec* out = end;
                for (IntVec* src = end - n; src < end; src++, out++) {
                    if (out != 0) {
                        fn_1_278570(out, src);
                    }
                    v->size++;
                }
                IntVec* src = pos + (after - n);
                if (pos + n <= value && value < end) {
                    value += n;
                }
                IntVec* dst = end;
                while (src > pos) {
                    fn_1_28A67C(--dst, --src);
                }
            }
            for (IntVec* dst = pos; n != 0; dst++, n--) {
                fn_1_28A67C(dst, value);
            }
        } else {
            VecVec tmp;
            tmp.cap = 0;
            tmp.size = 0;
            tmp.data = 0;
            u32 cap = v->cap != 0 ? v->cap : 1;
            while (newSize > cap) {
                if (cap < 0x0AAAAAAA) {
                    cap <<= 1;
                } else {
                    cap = 0x15555555;
                }
            }
            IntVec* out = (IntVec*)fn_1_236CD0(cap * 12, 0xe);
            tmp.cap = cap;
            tmp.data = out;
            IntVec* src = v->data;
            IntVec* end = src + v->size;
            for (; src < pos; src++, out++) {
                if (out != 0) {
                    fn_1_278570(out, src);
                }
                tmp.size++;
            }
            for (; n != 0; out++, n--) {
                if (out != 0) {
                    fn_1_278570(out, value);
                }
                tmp.size++;
            }
            for (; src < end; src++, out++) {
                if (out != 0) {
                    fn_1_278570(out, src);
                }
                tmp.size++;
            }
            if (&tmp != v) {
                u32 c = tmp.cap;
                tmp.cap = v->cap;
                v->cap = c;
                IntVec* d = tmp.data;
                tmp.data = v->data;
                v->data = d;
                u32 s = tmp.size;
                tmp.size = v->size;
                v->size = s;
            }
            fn_1_247EC0(&tmp, -1);
        }
    }
}
