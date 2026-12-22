// REL unit .text 0x11AA4..0x11F00 (auto/tu_011aa4): two functions.
//
// fn_1_11AA4 (0x224 bytes): find the first clear bit of the record's bitmap
// (record = self+0x24: +0x8 limit, +0x10 bits, +0x14 count). The bit index
// selects an entry of the list at self+0x20 (+0x10 pointer array, +0x8
// capacity). A new item is produced for a clear index, or the existing
// entry is reused; the item's vtable slot 0x70 is called, then the bit is
// set when the index is in range. Reference counts live at +4 of every
// object (low 23 bits; the object is freed through fn_800590E4 at zero).
//
// fn_1_11CC8 (0x238 bytes): constructor-like reset of the object: zeroes the
// scalar fields, releases and clears the refcounted pointers, fills the
// 0x10C vector from fn_800A6EFC and resets the remaining float defaults.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

// Float literals of the REL .rodata, each loaded where it is used.
static const f32 kTwo = 2.0f;
static const f32 kMinusOne = -1.0f;
static const f32 kOne = 1.0f;

extern "C" {
void fn_800FA0E8(void* rec, s32 n);
void fn_8005BAB8(void* list, s32 newCount);
void* fn_8005A8B4(void* self);
void fn_800590E4(void* obj);
void* fn_1_17DB04(void* p);
void fn_800A6EFC(void* obj, float* out);
void fn_800A211C(void* a, void* b, float f);
void fn_800A66FC(void* obj);
}

// Refcount at +4 of every object: low 23 bits count live references.
static inline void obj_addref(void* p) {
    if (p != 0) {
        *(s32*)((char*)p + 4) = *(s32*)((char*)p + 4) + 1;
    }
}

static inline void obj_release(void* p) {
    if (p != 0) {
        *(s32*)((char*)p + 4) = *(s32*)((char*)p + 4) - 1;
        // re-read the stored count (retail reloads it after the store)
        if ((*(volatile s32*)((char*)p + 4) & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

struct ItemRef {
    char* p;
    ItemRef() : p(0) {}
    ~ItemRef() { obj_release(p); }
};

extern "C" void* fn_1_11AA4(void* self) {
    char* s = (char*)self;
    char* rec = *(char**)(s + 0x24);
    s32 i = 0;

    // first index whose bit is clear (bit set = slot in use)
    while (i < *(s32*)(rec + 0x14)) {
        u32* bits = *(u32**)(rec + 0x10);
        if ((bits[i >> 5] & (1u << (i & 31))) == 0) {
            break;
        }
        i++;
    }

    ItemRef ref;
    rec = *(char**)(s + 0x24);
    if (i == *(s32*)(rec + 0x14)) {
        // past the last bit: grow the list, then build a new item
        fn_800FA0E8(rec, i + 1);
        fn_8005BAB8(*(void**)(s + 0x20), i + 1);
        void* made = fn_8005A8B4(self);
        obj_release(ref.p);
        char* item = (char*)fn_1_17DB04(made);
        char* list = *(char**)(s + 0x20);
        ref.p = item;
        obj_addref(item);

        obj_release((*(void***)(list + 0x10))[i]);
        s32 cap = *(s32*)(list + 0x8);
        if (cap != 0 && i >= 0 && i < cap) {
            (*(void***)(list + 0x10))[i] = item;
        }
    } else {
        // in range: reuse the list entry, holding a reference
        char* list = *(char**)(s + 0x20);
        void* entry = ((void**)*(void**)(list + 0x10))[i];
        obj_addref(entry);
        obj_release(ref.p);
        ref.p = (char*)entry;
    }

    // virtual slot 0x70 of the item
    {
        void (*slot)(void*) = *(void (**)(void*))(*(char**)ref.p + 0x70);
        slot(ref.p);
    }

    // mark the bit and keep the index inside the record's limit
    rec = *(char**)(s + 0x24);
    u32* bits = *(u32**)(rec + 0x10);
    s32 limit = *(s32*)(rec + 0x8);
    s32 word = i >> 5;
    if (limit != 0 && word >= 0 && word < limit) {
        bits[word] = bits[word] | (1u << (i & 31));
    }

    return ref.p;
}

extern "C" void fn_1_11CC8(void* self) {
    char* s = (char*)self;

    *(s32*)(s + 0x54) = 0;
    *(u8*)(s + 0x158) = 0;
    *(s32*)(s + 0x104) = 0;
    *(s32*)(s + 0x100) = 0;
    *(u8*)(s + 0xFA) = 1;
    *(u8*)(s + 0xF9) = 0;
    *(s32*)(s + 0x20) = 0;

    obj_release(*(void**)(s + 0x1C));
    *(void**)(s + 0x1C) = 0;

    *(s32*)(s + 0x24) = 0;
    *(s32*)(s + 0x2C) = 0;
    *(s32*)(s + 0x28) = 0;
    *(s32*)(s + 0x34) = 0;
    *(s32*)(s + 0x30) = 0;
    *(s32*)(s + 0x3C) = 0;
    *(s32*)(s + 0x38) = 0;
    *(s32*)(s + 0x44) = 0;
    *(s32*)(s + 0x40) = 0;
    *(s32*)(s + 0x4C) = 0;
    *(s32*)(s + 0x48) = 0;
    *(s32*)(s + 0x58) = 0;
    *(s32*)(s + 0xAC) = 0;
    *(s32*)(s + 0xA8) = 0;
    *(f32*)(s + 0x114) = kTwo;

    float vec[3];
    fn_800A6EFC(s + 0x64, vec);
    float f1 = *(f32*)(s + 0x114);
    char* p = *(char**)(s + 0x10C);
    *(f32*)(p + 0x8) = vec[0];
    *(f32*)(p + 0xC) = vec[1];
    *(f32*)(p + 0x10) = vec[2];
    *(f32*)(p + 0x14) = f1;
    fn_800A211C(*(void**)(s + 0x110), *(void**)(s + 0x10C), f1);

    *(s32*)(s + 0x50) = 100;
    *(f32*)(s + 0x5C) = kMinusOne;
    *(u8*)(s + 0x60) = 1;
    fn_800A66FC(s + 0x64);

    *(s32*)(s + 0xAC) = 0;
    *(s32*)(s + 0xA8) = 0;
    *(s32*)(s + 0x160) = 0;
    *(s32*)(s + 0x16C) = 0;
    *(s32*)(s + 0x168) = 0;
    *(s32*)(s + 0x174) = 0;
    *(s32*)(s + 0x170) = 0;
    *(f32*)(s + 0xB0) = kOne;
    *(s32*)(s + 0xBC) = 0;
    *(s32*)(s + 0xB8) = 0;
    *(s32*)(s + 0xC4) = 0;
    *(s32*)(s + 0xC0) = 0;
    *(s32*)(s + 0xC8) = -1;
    *(u8*)(s + 0xF8) = 0;
    *(f32*)(s + 0xEC) = kOne;
    *(f32*)(s + 0xF0) = kOne;
    *(f32*)(s + 0xF4) = kOne;
    *(s32*)(s + 0xDC) = 0;
    *(s32*)(s + 0xD8) = 0;

    obj_release(*(void**)(s + 0xCC));
    *(void**)(s + 0xCC) = 0;
    obj_release(*(void**)(s + 0xD0));
    *(void**)(s + 0xD0) = 0;

    *(s32*)(s + 0xE4) = 0;
    *(s32*)(s + 0xE0) = 0;
    *(u8*)(s + 0xE8) = 0;
    *(u8*)(s + 0x108) = 0;

    void* q = *(void**)(s + 0x110);
    obj_addref(q);
    obj_release(*(void**)(s + 0xC));
    *(void**)(s + 0xC) = q;
}
