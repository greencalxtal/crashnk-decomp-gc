// REL unit .text 0x101DF8..0x1021A4 (HUD): fn_1_101DF8 finds the list
// entry named by the object at lbl_1_bss_12C5C for the id at self+0x1C,
// resolves its dictionary string through the manager at lbl_1_bss_1ED2C
// when the target lies in front of the holder, and submits the HUD text
// at self+0x58 (width fn_80147CD8, draw fn_1_EDD8C, position fn_1_ED0E8).
//
// Offsets, calls and arguments from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_101df8.s):
//  - The first call is the virtual at vtable+0x2C (vptr at self+4) with 1.
//  - fn_1_4EDD8/fn_1_4EDC8 take (*lbl_1_bss_12C5C, *(self+0x1C)); the walk
//    over the fn_1_4E498 range (mask 0x40) looks for the node whose
//    obj->sub(+0x8)->id(+0x20) equals the fn_1_4EDD8 result's +0x3C word,
//    and copies that sub's +0xC/+0x10/+0x14 floats. When the walk ends
//    without a match retail uses those stack slots uninitialised; this
//    source leaves the target vector uninitialised on that path too.
//  - The inner walk advances past entries passing the range filter
//    (mask+0x10000 != 0xFFFF, no mask bit at entry+0x10, id byte differs).
//  - fn_1_59F14(fxEDC8 result) supplies the +0x10..+0x18 direction; the
//    difference to the holder's +0x58..+0x60 position is normalised with
//    the frsqrte/Newton sequence and dotted with that direction. A
//    positive dot resolves "ldict.dct" through fn_1_9F9C with the
//    (+0x3C * 0x2C)-th entry (+4) of (*lbl_1_bss_1ED2C +0x34)+8; otherwise
//    (and on the early-out paths) the empty key at lbl_1_data_1584C is used.
//  - fn_8003D81C(key, self+0x58) gates the draw: fn_1_EDD8C(self, key,
//    lbl_1_rodata_15E30(640.0f), 640.0f - fn_80147CD8(*(self+0x8C), key),
//    640.0f), then fn_1_ED0E8(self, vec) with vec = self+0x30 floats and
//    vec[0] overwritten by 0.5f * (640.0f - width).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3& operator=(const Vec3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    Vec3& operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
};

struct NodeSub {
    u8 pad0[0xC];
    Vec3 pos;       // 0x0C
    u8 pad18[8];
    s32 id20;       // 0x20
};

struct NodeObj {
    u8 pad0[8];
    NodeSub* sub;   // 0x08
    u8 bC;          // 0x0C
    u8 padD[3];
    u32 mask10;     // 0x10
};

struct Node {
    Node* next;     // 0x00
    u8 pad4[4];
    NodeObj* obj;   // 0x08
};

struct Iter {
    void* base;     // 0x00
    Node* cur;      // 0x04
    u32 mask;       // 0x08
    u8 id;          // 0x0C
    u8 padD[3];
};

struct MiscObj {
    u8 pad0[0x38];
    u8 b38;         // 0x38
    u8 pad39[3];
    s32 id3C;       // 0x3C
};

struct Holder {
    u8 pad0[0x58];
    Vec3 pos;       // 0x58
};

struct DirObj {
    u8 pad0[0x10];
    Vec3 dir;       // 0x10
};

struct DictEntries {
    u8 pad0[8];
    void* entries;  // 0x08
};

struct DictEntry {
    u8 pad0[4];
    void* name;     // 0x04
};

struct Manager {
    u8 pad0[0x34];
    DictEntries* dict; // 0x34
};

struct Self {
    u8 pad0[0x1C];
    s32 id1C;       // 0x1C
    u8 pad20[0x10];
    Vec3 vec30;     // 0x30
    u8 pad3C[0x58 - 0x3C];
    u8 key58[0x8C - 0x58]; // 0x58
    s32 width8C;    // 0x8C
};

extern "C" {
extern void* lbl_1_bss_12C5C;
extern Manager* lbl_1_bss_1ED2C;
extern char lbl_1_data_15840[];
extern char lbl_1_data_1584C[];
extern f32 lbl_1_rodata_15E10;
extern f64 lbl_1_rodata_15E18;
extern f64 lbl_1_rodata_15E20;
extern f32 lbl_1_rodata_15E28;
extern f32 lbl_1_rodata_15E2C;
extern f32 lbl_1_rodata_15E30[];

void fn_1_1B804(void** out, void* base);
void fn_1_4E498(Iter* it, void* list, s32 mask, u8 id);
void* fn_1_4EDC8(void* list, s32 id);
void* fn_1_4EDD8(void* list, s32 id);
void* fn_1_59F14(void* holder);
void* fn_1_9F9C(char* dict, void* name);
void fn_1_ED0E8(Self* self, Vec3* vec);
void fn_1_EDD8C(Self* self, char* key, f32* size, f32 width, f32 height);
s32 fn_8003D81C(char* key, void* dst);
f32 fn_80147CD8(s32 id, char* key);
}

static inline void* iter_end(void* base) {
    void* end;
    fn_1_1B804(&end, base);
    return end;
}

extern "C" void fn_1_101DF8(Self* self) {
    typedef void (*Slot2CFn)(Self*, s32);
    Slot2CFn slot2C = *(Slot2CFn*)((u8*)*(u8**)((u8*)self + 4) + 0x2C);
    slot2C(self, 1);

    char* key;
    MiscObj* misc = (MiscObj*)fn_1_4EDD8(lbl_1_bss_12C5C, self->id1C);
    Holder* holder = (Holder*)fn_1_4EDC8(lbl_1_bss_12C5C, self->id1C);
    if (holder == 0 || misc->b38 == 0) {
        key = lbl_1_data_1584C;
    } else {
        s32 want = misc->id3C;
        DictEntries* dict = lbl_1_bss_1ED2C->dict;

        Iter range;
        fn_1_4E498(&range, lbl_1_bss_12C5C, 0x40, 0xFF);
        Iter it = range;
        u32 mask = it.mask;
        u8 filterId = it.id;
        Vec3 target;
        while (it.cur != (Node*)iter_end(it.base)) {
            NodeSub* sub = it.cur->obj->sub;
            if (want == sub->id20) {
                target = Vec3(sub->pos.x, sub->pos.y, sub->pos.z);
                break;
            }
            it.cur = it.cur->next;
            while (it.cur != (Node*)iter_end(it.base)) {
                NodeObj* obj = it.cur->obj;
                if ((u32)(mask + 0x10000) != 0xFFFFu && !(mask & obj->mask10) &&
                    (s32)filterId != (s32)obj->bC) {
                    it.cur = it.cur->next;
                    continue;
                }
                break;
            }
        }

        DirObj* dirObj = (DirObj*)fn_1_59F14(holder);
        Vec3 pos = holder->pos;
        Vec3 dir = dirObj->dir;
        target -= pos;
        f32 len2 = (target.z * target.z) + ((target.x * target.x) + (target.y * target.y));
        if (len2 > lbl_1_rodata_15E10) {
            f64 r = __frsqrte(len2);
            r = lbl_1_rodata_15E18 * r * -(((f64)len2 * (r * r)) - lbl_1_rodata_15E20);
            r = lbl_1_rodata_15E18 * r * -(((f64)len2 * (r * r)) - lbl_1_rodata_15E20);
            len2 = (f32)((f64)len2 * (lbl_1_rodata_15E18 * r * -(((f64)len2 * (r * r)) - lbl_1_rodata_15E20)));
        }
        f32 inv = lbl_1_rodata_15E28 / len2;
        target *= inv;
        if ((target.z * dir.z) + ((target.x * dir.x) + (target.y * dir.y)) > lbl_1_rodata_15E10) {
            DictEntry* entry = (DictEntry*)((u8*)dict->entries + want * 0x2C);
            key = (char*)fn_1_9F9C(lbl_1_data_15840, entry->name);
        } else {
            key = lbl_1_data_1584C;
        }
    }

    if (fn_8003D81C(key, self->key58) != 0) {
        f32 width = lbl_1_rodata_15E30[0] - fn_80147CD8(self->width8C, key);
        fn_1_EDD8C(self, key, lbl_1_rodata_15E30, width, lbl_1_rodata_15E30[0]);
        Vec3 vec = self->vec30;
        vec.x = lbl_1_rodata_15E2C * width;
        fn_1_ED0E8(self, &vec);
    }
}
