// Engine unit .text 0x8012AE14..0x8012BADC (7 functions, 3272 bytes).
//
// A list owner (arg0) that collects entries into three vectors
// (+0x18/+0x20/+0x1C), optionally deferring through a pooled entry
// (+0x74, depth counter +0x78) when its +0x70 flag is set:
//   fn_8012AE14  reset: clear the three vectors, clear every pooled
//                entry's +0x1C vector, rewind the pool, call the +0x64
//                slot on the seven holder objects, fn_8012AD5C push,
//                clear +0x68/+0x6C and the last entry (+0x7C).
//   fn_8012AF7C add a source object: fast path appends straight to the
//                holder vector at +0x08 when no flag bits/deferral apply;
//                otherwise allocate/reuse a pooled entry (fn_8012B60C),
//                optionally compute a squared distance into entry+0x18,
//                and push the entry to the deferred (+0x74->+0x1C), +0x18
//                or +0x1C vector.
//   fn_8012B440 append a source object's entry, or its 1/2/many list
//                elements, to a vector.
//   fn_8012B60C init a fresh pooled entry from the scene table for the
//                lazily cached meta at lbl_80241FB8, then fn_8012B440
//                into its +0x10 vector.
//   fn_8012B714 push the scene table's last element (meta lbl_80239590,
//                used directly) onto owner+0x24's vector, then append
//                the source's +0x1C vector to it.
//   fn_8012B7F0 begin a deferred group (depth++): allocate a pooled
//                entry into +0x74 and clear its +0x1C vector.
//   fn_8012B8F8 end a deferred group: on depth reaching 0, take the
//                deferred entry's first +0x1C element's +0x14/+0x18,
//                push the deferred entry to the +0x18/+0x20/+0x1C
//                vector selected by +0x71/+0x72, release and clear it.
//
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The vector push/clear and refcount release shapes
// are the inlined helpers used throughout the engine (compare
// src/rel/rel_1f96fc.cpp). EQUIVALENT, not matching (docs/EQUIVALENT.md).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;
typedef igS8 s8;

struct Vec {
    u8 _00[8];
    s32 size08;   // +0x08 element count
    s32 cap0C;    // +0x0C capacity
    void** data10; // +0x10 elements
};

struct Table {
    u8 _00[8];
    s32 size08;
    s32 cap0C;
    void** data10;
    void* fallback14; // +0x14
    s32 cur18;        // +0x18 signed current index (-1 = unset)
};

struct Ref {
    u8 _00[4];
    s32 count04; // +0x04
};

#define VSLOT(n) virtual void v##n();
class Holder {
public:
    VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16)
    VSLOT(17) VSLOT(18) VSLOT(19) VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23)
    VSLOT(24)
    virtual void vf_064();
    s32 count04;   // +0x04
    void* f08;     // +0x08
    Vec* vec0C;    // +0x0C
};
#undef VSLOT

struct Entry {
    u8 _00[4];
    s32 count04;   // +0x04 refcount
    void* f08;     // +0x08
    void* f0C;     // +0x0C
    Vec* vec10;    // +0x10
    void* f14;     // +0x14
    f32 dist18;    // +0x18
    Vec* vec1C;    // +0x1C
};

struct Pool {
    u8 _00[8];
    s32 size08;    // +0x08 allocated entry count
    s32 cap0C;     // +0x0C capacity
    Entry** data10; // +0x10
    s32 next14;    // +0x14 next allocation index
};

struct Owner {
    u8 _00[8];
    Holder* holder08; // +0x08
    u32 flags0C;      // +0x0C
    Pool* pool10;     // +0x10
    u32 _14;
    Vec* vec18;       // +0x18
    Vec* vec1C;       // +0x1C
    Vec* vec20;       // +0x20
    Holder* holder24; // +0x24
    Holder* holder28; // +0x28
    Holder* holder2C; // +0x2C
    Holder* holder30; // +0x30
    u8 _34[0x5C - 0x34];
    Holder* holder5C; // +0x5C
    Holder* holder60; // +0x60
    u32 _64;
    Vec* vec68;       // +0x68
    Vec* vec6C;       // +0x6C
    u8 flag70;        // +0x70 deferred-active flag
    u8 flag71;        // +0x71 route to vec18 on group end
    u8 flag72;        // +0x72 route to vec20 on group end
    u8 _73;
    Entry* current74; // +0x74 deferred entry
    s32 depth78;      // +0x78 deferred group depth
    Entry* last7C;    // +0x7C last entry added
    u8 flag80;        // +0x80
    u8 onlyZ81;       // +0x81 distance uses only the z component
    u8 forceVar82;    // +0x82 forces the var29 route in fn_8012AF7C
    u8 _83;
};

struct SceneHolder {
    u8 _00[0x10];
    Table** data10; // +0x10
};

struct Scene {
    u8 _00[8];
    u8 flag08; // +0x08
    u8 _09[7];
    SceneHolder* holder10; // +0x10
    u8 _14[0x44 - 0x14];
    s32* index44; // +0x44
};

struct Meta {
    u8 _00[8];
    s32 id08; // +0x08
    u8 _0C[0x24 - 0xC];
    u32 flags24; // +0x24
};

struct SrcObj {
    u8 _00[0x0C];
    u32 pos0C;    // +0x0C position id for fn_800B1220
    u32 _10;
    u32 flags14;  // +0x14
    u32 _18;
    Vec* vec1C;   // +0x1C
    void* list20; // +0x20 list (Vec shape) or refcounted object
};

struct SrcEntry {
    u8 _00[0x14];
    Ref* ref14; // +0x14
};

struct LazyGlob {
    u8 _00[0x358];
    Meta* meta358; // +0x358 cached lbl_80239350
    s8 flag35C;    // +0x35C
    u8 _35D[3];
    Meta* meta360; // +0x360 cached lbl_80239590
    s8 flag364;    // +0x364
};

extern "C" {
void fn_800282F4(Vec* vec, s32 count, s32 size);
void fn_8002878C(Vec* vec, s32 count, void** data);
void fn_800590E4(Ref* ref);
void fn_8008A040();
void fn_800939EC();
void fn_80098398();
void fn_800B1220(u32 id, f32* out);
void fn_800AD8E4(f32* out, f32* in, void* pivot);
void fn_800F6B40(Scene* scene, Vec* vec);
void fn_800F6D38(Scene* scene, void* arg);
void fn_8012973C(Owner* owner, Scene* scene);
void fn_8012AD5C(Owner* owner);
void fn_8012B440(Vec* vec, SrcObj* src);
void fn_8012B60C(Entry* entry, SrcObj* src, Scene* scene);
void fn_8012E2EC(Pool* pool, void* callback);
void fn_8012BAEC();

extern Meta* lbl_80239350;
extern Meta* lbl_80239590;
extern Meta* lbl_802396C8;
extern Meta* lbl_802408A0;
extern LazyGlob lbl_80241C50;
extern Meta* lbl_80241FB8;
extern s8 lbl_80241FBC;
extern igVec3f lbl_80239B10;
}

#pragma auto_inline off

static inline void vecPush(Vec* vec, void* elem) {
    s32 count = vec->size08;
    if (count < vec->cap0C) {
        vec->size08 = count + 1;
    } else {
        fn_800282F4(vec, count + 1, 4);
    }
    vec->data10[count] = elem;
}

static inline void vecClear(Vec* vec) {
    if (vec->cap0C >= 0) {
        vec->size08 = 0;
    } else {
        fn_800282F4(vec, 0, 4);
    }
}

static inline void addRef(Ref* ref) {
    if (ref != 0) {
        ref->count04 += 1;
    }
}

static inline void releaseRef(Ref* ref) {
    if (ref != 0) {
        ref->count04 -= 1;
        if ((ref->count04 & 0x7FFFFF) == 0) {
            fn_800590E4(ref);
        }
    }
}

static inline Table* sceneTable(Scene* scene, Meta* meta) {
    return scene->holder10->data10[scene->index44[meta->id08]];
}

static inline void* lastElement(Table* table) {
    if (table->size08 == 0) {
        return 0;
    }
    return table->data10[table->size08 - 1];
}

static inline Meta* ensureMeta358() {
    if ((s8)lbl_80241C50.flag35C == 0) {
        if (lbl_80239350 == 0 || !(lbl_80239350->flags24 & 4)) {
            fn_8008A040();
        }
        lbl_80241C50.flag35C = 1;
        lbl_80241C50.meta358 = lbl_80239350;
    }
    return lbl_80241C50.meta358;
}

static inline Meta* ensureMeta360() {
    if ((s8)lbl_80241C50.flag364 == 0) {
        if (lbl_80239590 == 0 || !(lbl_80239590->flags24 & 4)) {
            fn_800939EC();
        }
        lbl_80241C50.flag364 = 1;
        lbl_80241C50.meta360 = lbl_80239590;
    }
    return lbl_80241C50.meta360;
}

static inline Meta* ensureMetaFB8() {
    if ((s8)lbl_80241FBC == 0) {
        if (lbl_802396C8 == 0 || !(lbl_802396C8->flags24 & 4)) {
            fn_80098398();
        }
        lbl_80241FBC = 1;
        lbl_80241FB8 = lbl_802396C8;
    }
    return lbl_80241FB8;
}

// Allocate the next pooled entry (growing the pool through fn_8012E2EC
// when the next index reaches the allocated count). Retail copies
// entry->f08 into entry->f0C as part of handing the entry out.
static inline Entry* poolAlloc(Pool* pool) {
    if (pool->next14 >= pool->size08) {
        fn_8012E2EC(pool, (void*)fn_8012BAEC);
    }
    s32 index = pool->next14;
    pool->next14 = index + 1;
    Entry* entry = pool->data10[index];
    entry->f0C = entry->f08;
    return entry;
}

extern "C" void fn_8012AE14(Owner* arg0) {
    if (arg0->flag70 != 0) {
        arg0->flag70 = 0;
    }
    arg0->flag80 = 0;
    arg0->vec20->size08 = 0;
    arg0->vec18->size08 = 0;
    arg0->vec1C->size08 = 0;
    s32 i = 0;
    while (i < arg0->pool10->size08) {
        vecClear(arg0->pool10->data10[i]->vec1C);
        i += 1;
    }
    arg0->pool10->next14 = 0;
    arg0->holder28->vf_064();
    arg0->holder2C->vf_064();
    arg0->holder30->vf_064();
    arg0->holder5C->vf_064();
    arg0->holder60->vf_064();
    arg0->holder24->vf_064();
    arg0->holder08->vf_064();
    fn_8012AD5C(arg0);
    arg0->vec68->size08 = 0;
    arg0->vec6C->size08 = 0;
    arg0->last7C = 0;
}

extern "C" void fn_8012AF7C(Owner* arg0, SrcObj* arg1, Scene* arg2) {
    if (arg1 == 0) {
        fn_8012973C(arg0, arg2);
        return;
    }
    if (arg2 == 0) {
        return;
    }
    u8 var29 = 0;
    if (arg0->flags0C & 0xD) {
        Table* table = sceneTable(arg2, ensureMeta358());
        void* elem;
        if (table->cur18 >= 0) {
            elem = table->data10[table->cur18];
        } else if (table->size08 != 0) {
            elem = table->data10[table->size08 - 1];
        } else {
            elem = table->fallback14;
        }
        if (((u8*)elem)[0xC] == 1) {
            var29 = 1;
        }
    }
    if (arg0->forceVar82 != 0) {
        var29 = 1;
    }
    u32 flags = arg0->flags0C;
    if (!(flags & 0x72) && arg0->flag70 == 0 && var29 == 0) {
        fn_800F6B40(arg2, arg0->holder08->vec0C);
        fn_8012B440(arg0->holder08->vec0C, arg1);
        return;
    }
    u8 var30 = 1;
    if ((flags & 0x50) == 0) {
        u8 tmp = 0;
        if ((flags & 4) != 0 && var29 != 0) {
            tmp = 1;
        }
        if (tmp == 0) {
            var30 = 0;
        }
    }
    Entry* entry = 0;
    if (arg2->flag08 == 0 && arg0->last7C != 0) {
        if (var30 == 0) {
            fn_8012B440(arg0->last7C->vec10, arg1);
            return;
        }
        entry = poolAlloc(arg0->pool10);
        entry->vec10->size08 = 0;
        fn_8012B440(entry->vec10, arg1);
        entry->f0C = arg0->last7C->f0C;
        entry->f14 = arg0->last7C->f14;
    } else {
        entry = poolAlloc(arg0->pool10);
        fn_8012B60C(entry, arg1, arg2);
    }
    arg0->last7C = entry;
    if (var30 != 0) {
        u32 posId = arg1->pos0C;
        Table* table = sceneTable(arg2, ensureMeta360());
        void* last = lastElement(table);
        f32 src[3];
        f32 dst[3];
        if (posId != 0) {
            fn_800B1220(posId, &src[0]);
        } else {
            src[0] = lbl_80239B10.x;
            src[1] = lbl_80239B10.y;
            src[2] = lbl_80239B10.z;
        }
        if (last != 0) {
            fn_800AD8E4(&dst[0], &src[0], (u8*)last + 0xC);
        } else {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
        }
        if (arg0->onlyZ81 != 0) {
            entry->dist18 = dst[2] * dst[2];
        } else {
            entry->dist18 = dst[2] * dst[2] + dst[0] * dst[0] + dst[1] * dst[1];
        }
    }
    if (arg0->flag70 != 0) {
        vecPush(arg0->current74->vec1C, entry);
        return;
    }
    if (var29 != 0) {
        vecPush(arg0->vec18, entry);
        return;
    }
    vecPush(arg0->vec1C, entry);
}

extern "C" void fn_8012B440(Vec* arg0, SrcObj* arg1) {
    if (arg1->flags14 & 0xC) {
        SrcEntry* entry = *(SrcEntry**)((u8*)arg1 + lbl_802408A0->id08);
        if (entry->ref14 == 0) {
            Ref* ref = (Ref*)arg1->list20;
            addRef(ref);
            releaseRef(entry->ref14);
            entry->ref14 = ref;
        }
        vecPush(arg0, entry);
        return;
    }
    Vec* list = (Vec*)arg1->list20;
    switch (list->size08) {
    case 1:
        vecPush(arg0, list->data10[0]);
        break;
    case 2:
        vecPush(arg0, list->data10[0]);
        vecPush(arg0, list->data10[1]);
        break;
    default:
        fn_8002878C(arg0, list->size08, list->data10);
        break;
    }
}

extern "C" void fn_8012B60C(Entry* arg0, SrcObj* arg1, Scene* arg2) {
    Table* table = sceneTable(arg2, ensureMetaFB8());
    arg0->f14 = lastElement(table);
    fn_800F6D38(arg2, arg0->f08);
    arg0->vec10->size08 = 0;
    fn_8012B440(arg0->vec10, arg1);
}

extern "C" void fn_8012B714(Owner* arg0, SrcObj* arg1, Scene* arg2) {
    Table* table = sceneTable(arg2, lbl_80239590);
    void* last = lastElement(table);
    Vec* vec = arg0->holder24->vec0C;
    vecPush(vec, last);
    fn_8002878C(vec, arg1->vec1C->size08, arg1->vec1C->data10);
}

extern "C" void fn_8012B7F0(Owner* arg0, s8 arg1, s8 arg2) {
    arg0->depth78 += 1;
    if (arg0->flag70 == 0) {
        arg0->flag70 = 1;
        arg0->flag71 = arg1;
        arg0->flag72 = arg2;
        Entry* entry = poolAlloc(arg0->pool10);
        addRef((Ref*)entry);
        releaseRef((Ref*)arg0->current74);
        arg0->current74 = entry;
        vecClear(arg0->current74->vec1C);
    }
}

extern "C" void fn_8012B8F8(Owner* arg0) {
    if (arg0->depth78 != 0) {
        arg0->depth78 -= 1;
        if (arg0->depth78 <= 0) {
            arg0->flag70 = 0;
            Entry* deferred = arg0->current74;
            Vec* vec = deferred->vec1C;
            if (vec->size08 != 0) {
                Entry* first = (Entry*)vec->data10[0];
                vecClear(vec);
                vecClear((Vec*)deferred->f08);
                deferred->f14 = first->f14;
                deferred->dist18 = first->dist18;
                if (arg0->flag71 != 0) {
                    vecPush(arg0->vec18, deferred);
                } else if (arg0->flag72 != 0) {
                    vecPush(arg0->vec20, deferred);
                } else {
                    vecPush(arg0->vec1C, deferred);
                }
                releaseRef((Ref*)arg0->current74);
                arg0->current74 = 0;
            }
        }
    }
}
