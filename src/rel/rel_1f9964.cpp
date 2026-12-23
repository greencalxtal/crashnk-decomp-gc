// Only .text 0x1F9964..0x1F9FBC; the neighbours live in other units.
// REL unit .text 0x1F9964..0x1FA2E0: key interning table
// (fn_1_1F9964/fn_1_1F9B34 over 0x20-byte float keys), chunk pool
// allocation (fn_1_1F9FBC) and chunk lookup (fn_1_1FA114/
// fn_1_1FA1A0), plus the ready gate (fn_1_1FA1F4/fn_1_1FA22C).
// Verified against the retail disassembly.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt { void** vt; u32 rc; };

struct Key {
    f32 v[8];   // 0x20 bytes
};

struct Chunk {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    u32 count8;       // +0x08
    void* baseC;      // +0x0C
};

struct Elem {
    u8 pad00[8];
    f32 f8;    // +0x08 (init word stores below are via struct tail)
    u8 pad0C_[0x34 - 0x0C];
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x2C - 4];
    u32 f2C;          // +0x2C
    u32 count30;      // +0x30
    Key* arr34;       // +0x34
    void* f38;        // +0x38 (chunk list)
    u8 pad3C[0x4C - 0x3C];
    u32 f4C;          // +0x4C
    u8 byte50[0x54 - 0x50];
    u8 byte54;        // +0x54
};

struct ChunkList {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    s32 count8;       // +0x08
    s32 capC;         // +0x0C
    Chunk** items10;  // +0x10
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A648(void* self, u32 size);
void* fn_8005A728(void* self, void* old, u32 bytes);
void* fn_8005A8B4(void* arg0);
void fn_8005B9F8(void* list, void* item);
Rt* fn_1_1F7BE4(void* ctx);
void fn_1_1F8C4C(void* arg0);
void fn_1_1F8FD8(void* arg0, s32 a, u32 b);
void fn_1_1F96FC(void* arg0, s32 a, u32 b);
extern u32 lbl_1_bss_5A1E4;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline bool keyEqual(const Key* a, const Key* b) {
    return a->v[0] == b->v[0] && a->v[1] == b->v[1] && a->v[2] == b->v[2] && a->v[3] == b->v[3] &&
           a->v[4] == b->v[4] && a->v[5] == b->v[5] && a->v[6] == b->v[6] && a->v[7] == b->v[7];
}

static inline s32 findKey(Self* t, const Key* key) {
    for (u32 i = 0; i < t->count30; i++) {
        if (keyEqual(&t->arr34[i], key))
            return (s32)i;
    }
    return -1;
}

extern "C" s32 fn_1_1F9964(Self* arg0, Key* arg1) {
    s32 idx = findKey(arg0, arg1);
    if (idx >= 0)
        return idx;
    arg0->count30 = arg0->count30 + 1;
    arg0->arr34 = (Key*)fn_8005A728(arg0, arg0->arr34, arg0->count30 << 5);
    arg0->arr34[arg0->count30 - 1] = *arg1;
    return (s32)arg0->count30 - 1;
}

extern "C" s32 fn_1_1F9B34(Self* arg0, u32 arg1, Key* arg2, s32* arg3) {
    u32 newCount = 0;
    for (u32 i = 0; i < arg1; i++) {
        const Key* key = &arg2[i];
        s32 found = findKey(arg0, key);
        if (found >= 0) {
            arg3[i] = found;
        } else {
            bool repeated = false;
            for (u32 j = i + 1; j < arg1; j++) {
                if (keyEqual(key, &arg2[j])) {
                    repeated = true;
                    break;
                }
            }
            if (!repeated)
                newCount++;
        }
    }
    if (newCount == 0)
        return 1;
    arg0->arr34 = (Key*)fn_8005A728(arg0, arg0->arr34, (arg0->count30 + newCount) << 5);
    for (u32 i = 0; i < arg1; i++) {
        const Key* key = &arg2[i];
        s32 idx = findKey(arg0, key);
        if (idx < 0) {
            idx = (s32)arg0->count30;
            arg0->arr34[arg0->count30] = *key;
            arg0->count30 = arg0->count30 + 1;
        }
        arg3[i] = idx;
    }
    return 1;
}

struct ChunkElem {
    u32 f0;    // +0x00
    u32 f4;    // +0x04
    u32 f8;    // +0x08
    f32 fC;    // +0x0C
    f32 f10;   // +0x10
    f32 f14;   // +0x14
    f32 f18;   // +0x18
    f32 f1C;   // +0x1C
    f32 f20;   // +0x20
    f32 f24;   // +0x24
    f32 f28;   // +0x28
    f32 f2C;   // +0x2C
    u32 f30;   // +0x30
};

struct ChunkObj {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    u32 count8;       // +0x08
    ChunkElem* arrC;  // +0x0C
};

extern "C" s32 fn_1_1F9FBC(Self* arg0, u32 arg1);

extern "C" s32 fn_1_1FA114(Self* arg0, u32 arg1);

extern "C" s32 fn_1_1FA1A0(Self* arg0, u32 arg1);

extern "C" void fn_1_1FA1F4(Self* arg0);

extern "C" void fn_1_1FA22C(Self* arg0, s32 arg1, u32 arg2);
