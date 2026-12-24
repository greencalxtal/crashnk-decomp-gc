// ig unit .text 0x80105698-0x80106450
// Per-frame update of an animated object: writes the looked-up values, updates
// the drawables and composes the joint matrices (own or host pose).
// Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;

struct Meta {
    u8 _00[8];
    s32 _08;
};

struct Arr {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
};

struct IntArr {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    s32* _10;
};

struct Entry {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
    void* _14;
    s32 _18;
};

struct Mgr {
    u8 _00[0x10];
    Arr* _10;
    u8 _14[0x24 - 0x14];
    IntArr* _24;
    IntArr* _28;
    u8 _2C[0x44 - 0x2C];
    s32* _44;
};

struct Item {
    u8 _00[8];
    s16 _08;
    s16 _0A;
    u8 _0C[4];
    void* _10;
};

struct Pool {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
    s32 _14;
};

struct Node {
    u8 _00[0x0C];
    f32 mtx[16];
};

struct Joint {
    u8 _00[8];
    s32 _08;
    void* _0C;
    s32 _10;
    f32* _14;
    u8 _18[0x20 - 0x18];
    s32 _20;
};

struct MtxSet {
    u8 _00[0x0C];
    f32* _0C;
    s32 _10;
    u32 _14;
};

struct Skin {
    u8 _00[0x10];
    s32* _10;
    u32 _14;
};

struct Binding {
    u8 _00[8];
    Skin* _08;
    void** _0C;
};

struct Anim {
    u8 _00[0x20];
    Arr* _20;
    IntArr* _24;
    Arr* _28; /* of void** outputs */
    Arr* _2C;
    Arr* _30; /* of Binding* */
    u8 _34[4];
    Arr* _38;
    Arr* _3C;
    u8 _40[4];
    Arr* _44;
    Arr* _48; /* of Joint* */
    s32 _4C;
    s32 _50;
    u8 _54[4];
    Arr* _58;
};

struct Host {
    u8 _00[0x34];
    Mgr* _34;
    u8 _38[0x3C - 0x38];
    void* _3C;
    u8 _40[0x48 - 0x40];
    Pool* _48;
    u8 _4C[0x5C - 0x4C];
    Pool* _5C;
    u8 _60[0xF4 - 0x60];
    Arr* _F4;
    Arr* _F8;
    Arr* _FC;
    u8 _100[0x10C - 0x100];
    Pool* _10C;
};

extern "C" {
extern Meta* lbl_80239590;
extern void* lbl_80239530;
extern Meta* lbl_80242554;

void fn_800895E8();
void fn_80093924();
void fn_8013E608();
void fn_8012E2EC(void* pool, void* callback);
void fn_800282F4(void* array, s32 count, s32 elementSize);
void fn_8005A814(void* self, void* block);
void* fn_8005A688(void* self, u32 size, u32 align);
void fn_800A67F4(void* out, void* a, void* b);
void fn_800A6E3C(void* dst, void* src);
s32 fn_80105208(void* anim, void* arg);
}

#define VT(obj, off) ((*(void***)(obj))[(off) / 4])

typedef u64 (*HostTime)(void* self);
typedef void* (*GetMeta)(void* self);
typedef void (*Update)(void* self, void* host);
typedef void (*Draw)(void* self, void* mtx, u64 time);

static inline void* poolTake(Pool* pool, void (*callback)()) {
    if (pool->_14 >= pool->_08)
        fn_8012E2EC(pool, (void*)callback);
    s32 index = pool->_14;
    pool->_14 = index + 1;
    return pool->_10[index];
}

static inline void append(Arr* list, void* value) {
    s32 n = list->_08;
    if (n < list->_0C)
        list->_08 = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    list->_10[n] = value;
}

static inline void product(f32* m, const f32* a, const f32* b) {
    for (s32 i = 0; i < 4; i++) {
        m[i] = a[0] * b[i] + a[1] * b[i + 4] + a[2] * b[i + 8] + a[3] * b[i + 12];
        m[i + 4] = a[4] * b[i] + a[5] * b[i + 4] + a[6] * b[i + 8] + a[7] * b[i + 12];
        m[i + 8] = a[8] * b[i] + a[9] * b[i + 4] + a[10] * b[i + 8] + a[11] * b[i + 12];
        m[i + 12] = a[12] * b[i] + a[13] * b[i + 4] + a[14] * b[i + 8] + a[15] * b[i + 12];
    }
}

/* dst = a * b (row-major 4x4); goes through a temporary when dst aliases. */
static inline void concat(f32* dst, const f32* a, const f32* b) {
    if (dst != a && dst != b) {
        product(dst, a, b);
    } else {
        f32 m[16];
        product(m, a, b);
        dst[0] = m[0];   dst[1] = m[1];   dst[2] = m[2];   dst[3] = m[3];
        dst[4] = m[4];   dst[5] = m[5];   dst[6] = m[6];   dst[7] = m[7];
        dst[8] = m[8];   dst[9] = m[9];   dst[10] = m[10]; dst[11] = m[11];
        dst[12] = m[12]; dst[13] = m[13]; dst[14] = m[14]; dst[15] = m[15];
    }
}

/* Position of key in the sorted list, or -1. */
static inline s32 findSorted(const IntArr* list, u32 key) {
    s32 count = list->_08;
    s32 lo = 0;
    s32 hi = count - 1;
    while (lo < hi) {
        s32 mid = (lo + hi) >> 1;
        u32 v = (u32)list->_10[mid];
        if (v < key)
            lo = mid + 1;
        else if (v > key)
            hi = mid - 1;
        else
            return mid;
    }
    if (count == 0 || key != (u32)list->_10[lo])
        return -1;
    return lo;
}

static inline s32 slotIndex(Mgr* mgr, Item* item) {
    if (lbl_80239530 == ((GetMeta)VT(item, 0x4C))(item)) {
        s32 pos = findSorted(mgr->_24, (u32)item->_10);
        return mgr->_28->_10[pos] + mgr->_44[item->_08];
    }
    return item->_0A + mgr->_44[item->_08];
}

static inline void* entryValue(Entry* entry) {
    if (entry->_18 >= 0)
        return entry->_10[entry->_18];
    if (entry->_08 != 0)
        return entry->_10[entry->_08 - 1];
    return entry->_14;
}

static inline void* lastOf(Arr* list) {
    if (list->_08 > 0)
        return list->_10[list->_08 - 1];
    return 0;
}

/* Sizes the matrix set of a binding for its skin. */
static inline MtxSet* takeMtxSet(Host* host, Skin* skin) {
    MtxSet* set = (MtxSet*)poolTake(host->_10C, fn_800895E8);
    u32 count = skin->_14;
    if (count > set->_14) {
        if (set->_0C != 0)
            fn_8005A814(set, set->_0C);
        set->_0C = (f32*)fn_8005A688(set, count << 6, 0x10);
        set->_14 = count;
    }
    set->_10 = count;
    return set;
}

extern "C" s32 fn_80105698(void* animArg, void* hostArg) {
    Anim* anim = (Anim*)animArg;
    Host* host = (Host*)hostArg;

    if (anim->_50 != 0)
        return anim->_50;
    if (anim->_20->_08 <= 0) {
        s32 r = fn_80105208(anim, host->_3C);
        if (r != 0)
            return r;
    }

    Mgr* mgr = host->_34;
    Entry* rootEntry = (Entry*)mgr->_10->_10[mgr->_44[lbl_80239590->_08]];
    void* root = rootEntry->_08 == 0 ? 0 : rootEntry->_10[rootEntry->_08 - 1];
    f32* rootMtx = ((Node*)root)->mtx;
    u64 time = ((HostTime)VT(host, 0x5C))(host);

    anim->_2C->_08 = 0;
    s32 i;
    s32 count = anim->_38->_08;
    for (i = 0; i < count; i++) {
        Item* item = (Item*)anim->_3C->_10[i];
        if (lbl_80239530 != ((GetMeta)VT(item, 0x4C))(item)) {
            s32 slot = slotIndex(host->_34, item);
            void** out = (void**)anim->_38->_10[i];
            *out = entryValue((Entry*)host->_34->_10->_10[slot]);
        }
    }

    count = anim->_58->_08;
    for (i = 0; i < count; i++) {
        void* obj = anim->_58->_10[i];
        ((Update)VT(obj, 0xA8))(obj, host);
    }

    Arr* pose = (Arr*)lastOf(host->_F8);
    s32 outCount = anim->_24->_08;
    s32 jointCount = anim->_44->_08;
    s32 out = 0;

    if (pose == 0) {
        Arr* mats = host->_F4;
        mats->_08 = 0;
        Pool* pool = host->_5C;
        s32 n = anim->_4C;
        for (i = 0; i < n; i++)
            append(mats, poolTake(pool, fn_8013E608));

        Node* node = (Node*)poolTake(host->_48, fn_80093924);
        append(anim->_2C, node);
        fn_800A6E3C(node->mtx, rootMtx);
        while (out < outCount && anim->_24->_10[out] == 0) {
            *(void**)anim->_28->_10[out] = node;
            out++;
        }

        for (i = 1; i < jointCount; i++) {
            Node* src = (Node*)anim->_44->_10[i];
            Joint* joint = (Joint*)anim->_48->_10[i];
            node = (Node*)poolTake(host->_48, fn_80093924);
            append(anim->_2C, node);
            if (joint->_0C != 0)
                ((Draw)VT(joint->_0C, 0x50))(joint->_0C, src->mtx, time);
            if (joint->_08 >= 0)
                concat(node->mtx, src->mtx, ((Node*)anim->_2C->_10[joint->_08])->mtx);
            else
                fn_800A6E3C(node->mtx, src->mtx);
            while (out < outCount && anim->_24->_10[out] == i) {
                *(void**)anim->_28->_10[out] = node;
                out++;
            }
            if (joint->_14 != 0)
                concat((f32*)((u8*)mats->_10[joint->_10] + lbl_80242554->_08), joint->_14, node->mtx);
        }

        s32 bindings = anim->_30->_08;
        for (i = 0; i < bindings; i++) {
            Binding* binding = (Binding*)anim->_30->_10[i];
            Skin* skin = binding->_08;
            MtxSet* set = takeMtxSet(host, skin);
            s32* index = skin->_10;
            f32* dst = set->_0C;
            for (u32 k = 0; k < skin->_14; k++) {
                s32 idx = *index++;
                fn_800A6E3C(dst, (u8*)mats->_10[idx] + lbl_80242554->_08);
                dst += 16;
            }
            *binding->_0C = set;
        }
    } else {
        for (i = 0; i < jointCount; i++) {
            Joint* joint = (Joint*)anim->_48->_10[i];
            Node* node = (Node*)poolTake(host->_48, fn_80093924);
            append(anim->_2C, node);
            if (joint->_20 < 1)
                fn_800A6E3C(node->mtx, pose);
            else
                fn_800A67F4(node->mtx, (u8*)pose + (joint->_20 << 6), pose);
            while (out < outCount && anim->_24->_10[out] == i) {
                *(void**)anim->_28->_10[out] = node;
                out++;
            }
        }

        s32 bindings = anim->_30->_08;
        u8* skinPose = (u8*)lastOf(host->_FC);
        for (i = 0; i < bindings; i++) {
            Binding* binding = (Binding*)anim->_30->_10[i];
            Skin* skin = binding->_08;
            MtxSet* set = takeMtxSet(host, skin);
            s32* index = skin->_10;
            f32* dst = set->_0C;
            for (u32 k = 0; k < skin->_14; k++) {
                s32 idx = *index++;
                fn_800A6E3C(dst, skinPose + (idx << 6));
                dst += 16;
            }
            *binding->_0C = set;
        }
    }
    return 0;
}
