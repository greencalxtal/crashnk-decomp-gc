// REL unit .text 0x1F96FC..0x1F9964.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Reference-counted handle bookkeeping for a scene entry. arg1's pool (+0x48)
// hands out a handle (refcount at +4, s16 key at +8, s16 slot at +0xA); the
// handle is registered in the scene's object table (arg1+0x34: index array at
// +0x44, holder at +0x10 whose +0x10 is the object array), stored in arg0's
// current handle (+0xC, released before each assignment), passed through
// fn_8012AF7C(arg1+0x44, ...), then unregistered again through the object's
// +0x1C callback. Names are local placeholders: only offsets, call targets and
// the refcount protocol are verified from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
void fn_8012E2EC(void* pool, void* callback);
void fn_80093924();
void fn_800282F4(void* obj, s32 count, s32 size);
void fn_800F7BCC(void* scene, void* obj, s32 index);
void fn_8012AF7C(void* list, void* arg0, void* scene);
void fn_800A66FC(void* p);
void fn_800590E4(void*);
}

struct Ref {
    s32 pad00;  // 0x00
    s32 count;  // 0x04
};

struct Pool {
    u8 pad00[8];
    s32 f08;   // 0x08
    u32 f0C;   // 0x0C
    Ref** f10;  // 0x10
    s32 f14;   // 0x14
};

struct Handle {
    u8 pad00[4];
    s32 count;  // 0x04
    s16 f08;    // 0x08
    s16 f0A;    // 0x0A
    u8 pad0C[4];
    void* f10;  // 0x10
};

struct ObjTable {
    u8 pad00[8];
    s32 f08;    // 0x08
    s32 f0C;    // 0x0C
    void** f10;  // 0x10
    u8 pad14[8];
    void (*f1C)(void*, s32);  // 0x1C
};

struct Scene {
    u8 pad00[0x10];
    struct SceneHolder* f10;  // 0x10
    u8 pad14[0x1C];
    s32 f30;  // 0x30
    u8 pad34[0x10];
    s32* f44;  // 0x44
};

struct SceneHolder {
    u8 pad00[0x10];
    ObjTable** f10;  // 0x10
};

struct Arg1 {
    u8 pad00[0x34];
    Scene* f34;  // 0x34
    u8 pad38[0xC];
    void* f44;  // 0x44
    Pool* f48;  // 0x48
};

// Owning handle: assignment takes a reference and releases the old object.
struct HandleRef {
    Ref* p;
    HandleRef() : p(0) {}
    ~HandleRef() { release(); }
    void release() {
        if (p != 0) {
            p->count -= 1;
            if ((p->count & 0x7FFFFF) == 0) {
                fn_800590E4(p);
            }
        }
    }
    void operator=(Ref* o) {
        if (o != 0) {
            o->count += 1;
        }
        release();
        p = o;
    }
};

struct Arg0 {
    u8 pad00[0x0C];
    HandleRef f0C;  // 0x0C
};

extern "C" s32 fn_1_1F96FC(Arg0* arg0, Arg1* arg1, Ref* arg2) {
    Pool* pool = arg1->f48;
    HandleRef current;
    if (pool->f14 >= pool->f08) {
        fn_8012E2EC(pool, (void*)fn_80093924);
    }
    s32 index = pool->f14;
    pool->f14 = index + 1;
    Handle* handle = (Handle*)pool->f10[index];
    current = (Ref*)handle;

    fn_800A66FC((u8*)handle + 0xC);

    Scene* scene = arg1->f34;
    void* list = arg1->f44;
    s32 slot = handle->f0A + scene->f44[handle->f08];
    ObjTable* table = scene->f10->f10[slot];
    s32 count = table->f08;
    if (count < table->f0C) {
        table->f08 = count + 1;
    } else {
        fn_800282F4(table, count + 1, 4);
    }
    table->f10[count] = handle;
    fn_800F7BCC(scene, table, slot);

    arg0->f0C = arg2;
    fn_8012AF7C(list, arg0, scene);
    arg0->f0C = 0;

    handle = (Handle*)current.p;
    s32 slot2 = handle->f0A + scene->f44[handle->f08];
    ObjTable* table2 = scene->f10->f10[slot2];
    void* last = table2->f10[table2->f08 - 1];
    if (table2->f1C != 0) {
        table2->f1C(last, scene->f30);
    }
    s32 old = table2->f08;
    table2->f08 = old - 1;
    fn_800F7BCC(scene, table2, slot2);
    return 1;
}
