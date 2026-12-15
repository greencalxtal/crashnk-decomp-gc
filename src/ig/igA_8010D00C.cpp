// Engine unit .text 0x8010D00C..0x8010E2E8: frustum culling of an object's
// world box (7 functions). fn_8010D00C caches the two matrices whose product
// is stored at +0x1DC and refreshes that product; fn_8010D054 transforms the
// eight corners of a box by a matrix; fn_8010D2B8 classifies the corners
// against the six clip planes (2 = outside, 1 = inside, 3 = straddling,
// 5 = inside after scaling by lbl_80218260); fn_8010DE98 ties them together
// for the bounds behind the meta objects at lbl_80239590/lbl_802395D0;
// fn_8010E02C, fn_8010E1A8 and fn_8010E2A8 dispatch through the function
// table at +0x10 of the object at lbl_8023F720, swapping that object into
// the +0x1C holder for modes 1 and 5. Retail names unknown; the functions
// keep their fn_ symbols. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
void fn_800A67F4(void* out, void* a, void* b);
void fn_800B106C(void* self, void* other, void* limit);
extern igF32 __float_max;
extern igF32 lbl_801E7C00; /* 1.0f */
extern igF32 lbl_80218260;
extern void* lbl_80239928;
}

/* The object reached through the +0x10 dispatch table of lbl_8023F720. */
struct DispatchOwner {
    void* vtable;       // +0x00
    igU32 refCount;     // +0x04
    igU8 _08[8];        // +0x08
    void** funcs;       // +0x10

    void addRef() { refCount++; }
    void release() {
        refCount--;
        if ((refCount & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)this);
    }
};

extern "C" DispatchOwner* lbl_8023F720;

typedef igS32 (*DispatchFn)(void* self, void* other, void** funcs);

/* Call funcs[other's +0x18 index] with the table itself as third argument,
 * exactly as the retail register setup passes it. */
struct DispatcherContext {
    igU8 _00[0x0C];
    void* object;            // +0x0C
    igU8 _10[0x18 - 0x10];
    igS32 index;             // +0x18
};

static inline igS32 dispatchCall(void* self, DispatcherContext* other) {
    void** funcs = lbl_8023F720->funcs;
    return ((DispatchFn)funcs[other->index])(self, other, funcs);
}

/* An axis-aligned box: lo at +0x08, hi at +0x14. */
struct CullBox {
    igU8 _00[8];
    igF32 lo[3];   // +0x08
    igF32 hi[3];   // +0x14
};

/* The meta object whose word at +8 indexes the +0x44 table. */
struct MetaSlot {
    void* vtable;    // +0x00
    igU32 refCount;  // +0x04
    igS32 slot;      // +0x08
};

extern "C" {
extern MetaSlot* lbl_80239590;
extern MetaSlot* lbl_802395D0;
}

/* obj->+0x10 -> +0x10: array of entries; obj->+0x44: entry indexes. */
struct EntryTableMid {
    igU8 _00[0x10];
    void** entries;   // +0x10
};

struct EntryTables {
    igU8 _00[0x10];
    EntryTableMid* mid;   // +0x10
    igU8 _14[0x44 - 0x14];
    igS32* indexes;       // +0x44
};

/* One entry: current word selected from its array, the fallback word at
 * +0x14, the selection index at +0x18. */
struct CullEntry {
    igU8 _00[8];
    igS32 count;       // +0x08
    igU32 _0C;         // +0x0C
    void** items;      // +0x10
    void* fallback;    // +0x14
    igS32 index;       // +0x18
};

static inline void* pickCurrent(CullEntry* entry) {
    if (entry->index >= 0)
        return entry->items[entry->index];
    if (entry->count != 0)
        return entry->items[entry->count - 1];
    return entry->fallback;
}

/* The culled object. */
struct CullObject {
    igU8 _00[0x1C];
    DispatchOwner* holder;     // +0x1C
    igU8 _20[0x34 - 0x20];
    EntryTables* tables;       // +0x34
    igU8 _38[0xE4 - 0x38];
    igU32 flags;               // +0xE4: bit 0x200 enables the box test
    igU8 _E8[0x1D8 - 0xE8];
    CullBox* box;              // +0x1D8
    igF32 matrix[16];          // +0x1DC
    void* cachedA;             // +0x21C
    void* cachedB;             // +0x220
};

// 0x8010D00C: store the product of a and b into the +0x1DC matrix and cache
// the two source pointers. Retail registers r4/r5 still hold a and b at the
// call, so the matrix multiply reads them as its second and third arguments.
extern "C" void fn_8010D00C(CullObject* self, void* a, void* b) {
    fn_800A67F4(&self->matrix[0], a, b);
    self->cachedA = a;
    self->cachedB = b;
}

// 0x8010D054: transform the eight corners of the box (point p extended by
// d along each axis) by the row basis of m plus its translation row, in
// corner order (row0 bit, then row1 bit, then row2 bit, most significant
// first). Each corner is formed with the same fold order as retail.
extern "C" void fn_8010D054(igF32* out, const igF32* p, const igF32* d,
                            const igF32* m) {
    igF32 b0 = m[12] + ((m[8] * p[2]) + ((m[0] * p[0]) + (m[4] * p[1])));
    igF32 b1 = m[13] + ((m[9] * p[2]) + ((m[1] * p[0]) + (m[5] * p[1])));
    igF32 b2 = m[14] + ((m[10] * p[2]) + ((m[2] * p[0]) + (m[6] * p[1])));
    igF32 b3 = m[15] + ((m[11] * p[2]) + ((m[3] * p[0]) + (m[7] * p[1])));
    out[0] = b0;
    out[1] = b1;
    out[2] = b2;
    out[3] = b3;
    out[4] = b0 + m[8] * d[2];
    out[5] = b1 + m[9] * d[2];
    out[6] = b2 + m[10] * d[2];
    out[7] = b3 + m[11] * d[2];
    out[8] = b0 + m[4] * d[1];
    out[9] = b1 + m[5] * d[1];
    out[10] = b2 + m[6] * d[1];
    out[11] = b3 + m[7] * d[1];
    out[12] = m[8] * d[2] + (b0 + m[4] * d[1]);
    out[13] = m[9] * d[2] + (b1 + m[5] * d[1]);
    out[14] = m[10] * d[2] + (b2 + m[6] * d[1]);
    out[15] = m[11] * d[2] + (b3 + m[7] * d[1]);
    out[16] = b0 + m[0] * d[0];
    out[17] = b1 + m[1] * d[0];
    out[18] = b2 + m[2] * d[0];
    out[19] = b3 + m[3] * d[0];
    out[20] = m[8] * d[2] + (b0 + m[0] * d[0]);
    out[21] = m[9] * d[2] + (b1 + m[1] * d[0]);
    out[22] = m[10] * d[2] + (b2 + m[2] * d[0]);
    out[23] = m[11] * d[2] + (b3 + m[3] * d[0]);
    out[24] = m[4] * d[1] + (b0 + m[0] * d[0]);
    out[25] = m[5] * d[1] + (b1 + m[1] * d[0]);
    out[26] = m[6] * d[1] + (b2 + m[2] * d[0]);
    out[27] = m[7] * d[1] + (b3 + m[3] * d[0]);
    out[28] = m[8] * d[2] + (m[4] * d[1] + (b0 + m[0] * d[0]));
    out[29] = m[9] * d[2] + (m[5] * d[1] + (b1 + m[1] * d[0]));
    out[30] = m[10] * d[2] + (m[6] * d[1] + (b2 + m[2] * d[0]));
    out[31] = m[11] * d[2] + (m[7] * d[1] + (b3 + m[3] * d[0]));
}

/* Sign bit of a float, read through its bit pattern so a -0.0 or a negative
 * NaN counts as negative, like the retail byte load of the stored float. */
static inline igU32 floatSignBit(igF32 value) {
    union {
        igF32 f;
        igU32 u;
    } bits;
    bits.f = value;
    return bits.u >> 31;
}

/* Which of the six clip planes a corner passes, one bit per plane
 * (-w <= x, x <= w, -w <= y, y <= w, -w <= z, z <= w). Retail sets a bit
 * from the sign bit of (-w - coord) / (coord + -w), so the bit is set
 * exactly when that difference is negative (or -0.0). */
static inline igU32 cornerMask(igF32 x, igF32 y, igF32 z, igF32 w) {
    igF32 negW = -w;
    igU32 mask = 0;
    if (floatSignBit(negW - x))
        mask |= 1;
    if (floatSignBit(x + negW))
        mask |= 2;
    if (floatSignBit(negW - y))
        mask |= 4;
    if (floatSignBit(y + negW))
        mask |= 8;
    if (floatSignBit(negW - z))
        mask |= 16;
    if (floatSignBit(z + negW))
        mask |= 32;
    return mask;
}

// 0x8010D2B8: classify the eight transformed corners (4 floats each)
// against the clip volume. Returns 2 when every corner w is negative or
// some plane has no corner passing it, 1 when every corner passes every
// plane, 5 when that holds after scaling xyz by lbl_80218260 (skipped
// when the scale equals 1.0f), and 3 otherwise.
extern "C" igS32 fn_8010D2B8(const igF32* corners) {
    if ((floatSignBit(corners[3]) & floatSignBit(corners[7]) &
         floatSignBit(corners[11]) & floatSignBit(corners[15]) &
         floatSignBit(corners[19]) & floatSignBit(corners[23]) &
         floatSignBit(corners[27]) & floatSignBit(corners[31])) != 0)
        return 2;

    igU32 orMask = 0;
    igU32 andMask = 0x3F;
    igU32 mask;
    mask = cornerMask(corners[0], corners[1], corners[2], corners[3]);
    orMask |= mask;
    andMask &= mask;
    mask = cornerMask(corners[4], corners[5], corners[6], corners[7]);
    orMask |= mask;
    andMask &= mask;
    mask = cornerMask(corners[8], corners[9], corners[10], corners[11]);
    orMask |= mask;
    andMask &= mask;
    mask = cornerMask(corners[12], corners[13], corners[14], corners[15]);
    orMask |= mask;
    andMask &= mask;
    mask = cornerMask(corners[16], corners[17], corners[18], corners[19]);
    orMask |= mask;
    andMask &= mask;
    mask = cornerMask(corners[20], corners[21], corners[22], corners[23]);
    orMask |= mask;
    andMask &= mask;
    mask = cornerMask(corners[24], corners[25], corners[26], corners[27]);
    orMask |= mask;
    andMask &= mask;
    mask = cornerMask(corners[28], corners[29], corners[30], corners[31]);
    orMask |= mask;
    andMask &= mask;
    if ((orMask & 0x3F) != 0x3F)
        return 2;
    if ((andMask & 0x3F) == 0x3F)
        return 1;

    if (lbl_80218260 == lbl_801E7C00)
        return 3;

    andMask = 0x3F;
    mask = cornerMask(corners[0] * lbl_80218260, corners[1] * lbl_80218260,
                                corners[2] * lbl_80218260, corners[3]);
    andMask &= mask;
    mask = cornerMask(corners[4] * lbl_80218260, corners[5] * lbl_80218260,
                                corners[6] * lbl_80218260, corners[7]);
    andMask &= mask;
    mask = cornerMask(corners[8] * lbl_80218260, corners[9] * lbl_80218260,
                                corners[10] * lbl_80218260, corners[11]);
    andMask &= mask;
    mask = cornerMask(corners[12] * lbl_80218260, corners[13] * lbl_80218260,
                                corners[14] * lbl_80218260, corners[15]);
    andMask &= mask;
    mask = cornerMask(corners[16] * lbl_80218260, corners[17] * lbl_80218260,
                                corners[18] * lbl_80218260, corners[19]);
    andMask &= mask;
    mask = cornerMask(corners[20] * lbl_80218260, corners[21] * lbl_80218260,
                                corners[22] * lbl_80218260, corners[23]);
    andMask &= mask;
    mask = cornerMask(corners[24] * lbl_80218260, corners[25] * lbl_80218260,
                                corners[26] * lbl_80218260, corners[27]);
    andMask &= mask;
    mask = cornerMask(corners[28] * lbl_80218260, corners[29] * lbl_80218260,
                                corners[30] * lbl_80218260, corners[31]);
    andMask &= mask;
    if ((andMask & 0x3F) == 0x3F)
        return 5;
    return 3;
}

/* Defined after fn_8010E1A8 on purpose: with only these declarations
 * visible, mwcc cannot inline them into it, and retail calls both. */
extern "C" igS32 fn_8010DE98(CullObject* self, CullBox* bounds);
extern "C" igS32 fn_8010E02C(CullObject* self, DispatcherContext* other,
                             igS32 mode);

// 0x8010E1A8: with flag 0x200 set and an object at other's +0x0C, ask its
// virtual slot 0x4C about lbl_80239928; when it answers something else,
// reset the object's box to empty and let fn_800B106C rebuild it from the
// object. The chosen bounds go through fn_8010DE98 and the mode result to
// fn_8010E02C. Otherwise dispatch directly.
extern "C" void fn_8010E1A8(CullObject* self, DispatcherContext* other) {
    if ((self->flags & 0x200) != 0) {
        void* candidate = other->object;
        if (candidate != 0) {
            void* answer =
                ((igObjectVt*)candidate)->v0x04C(&lbl_80239928);
            CullBox* bounds;
            if (answer == lbl_80239928) {
                bounds = (CullBox*)candidate;
            } else {
                CullBox* box = self->box;
                box->lo[0] = __float_max;
                box->lo[1] = __float_max;
                box->lo[2] = __float_max;
                box->hi[0] = -__float_max;
                box->hi[1] = -__float_max;
                box->hi[2] = -__float_max;
                fn_800B106C(box, candidate, &__float_max);
                bounds = box;
            }
            fn_8010E02C(self, other, fn_8010DE98(self, bounds));
            return;
        }
    }
    dispatchCall(self, other);
}

// 0x8010DE98: refresh the cached matrix product when the current entries
// behind the two meta slots changed, transform the bounds box corners by
// it and classify them. Returns the classification.
extern "C" igS32 fn_8010DE98(CullObject* self, CullBox* bounds) {
    EntryTables* tables = self->tables;
    CullEntry* entryA =
        (CullEntry*)tables->mid->entries[tables->indexes[lbl_80239590->slot]];
    void* currentA = pickCurrent(entryA);
    CullEntry* entryB =
        (CullEntry*)tables->mid->entries[tables->indexes[lbl_802395D0->slot]];
    void* currentB = pickCurrent(entryB);

    if (self->cachedA != (char*)currentA + 0xC ||
        self->cachedB != (char*)currentB + 0xC)
        fn_8010D00C(self, (char*)currentA + 0xC, (char*)currentB + 0xC);

    igF32 delta[3];
    delta[0] = bounds->hi[0] - bounds->lo[0];
    delta[1] = bounds->hi[1] - bounds->lo[1];
    delta[2] = bounds->hi[2] - bounds->lo[2];

    igF32 corners[32];
    fn_8010D054(corners, bounds->lo, delta, self->matrix);
    return fn_8010D2B8(corners);
}

// 0x8010E02C: mode 1 and 5 swap the global dispatch object into the holder
// (reference counted both ways), dispatch, then restore the saved holder;
// mode 3 dispatches directly. Returns 2 when the dispatch returned 2.
extern "C" igS32 fn_8010E02C(CullObject* self, DispatcherContext* other,
                             igS32 mode) {
    switch (mode) {
    case 1:
    case 5: {
        DispatchOwner* saved = self->holder;
        DispatchOwner* global = lbl_8023F720;
        if (global != 0)
            global->addRef();
        if (self->holder != 0)
            self->holder->release();
        self->holder = global;

        igS32 result = dispatchCall(self, other);

        if (saved != 0)
            saved->addRef();
        if (self->holder != 0)
            self->holder->release();
        self->holder = saved;
        igS32 out = 0;
        if (result == 2)
            out = 2;
        return out;
    }
    case 3: {
        igS32 result = dispatchCall(self, other);
        igS32 out = 0;
        if (result == 2)
            out = 2;
        return out;
    }
    default:
        return 0;
    }
}

// 0x8010E2A8: dispatch with the first argument passed through untouched
// (r3 is never written before the indirect call); the result is ignored.
extern "C" void fn_8010E2A8(void* self, DispatcherContext* other) {
    dispatchCall(self, other);
}
