// main_rel unit .text 0x768DC-0x76AE8
// fn_1_768DC: scene node of an object (object->+0x88->+8).
// fn_1_768E8: counts the list entries near `obj` in two distance bands
// (radii at self+0x1640 and self+0x1914). Iterator and list helpers are
// copied from rel_a5260.cpp (same retail code).

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Object {
    u8 pad0[8];
    u8 type;                // 0x08
    u8 pad9[7];
    f32 px;                 // 0x10
    f32 py;                 // 0x14
    f32 pz;                 // 0x18
    u8 pad1C[0x1C];
    u32 flags;              // 0x38
};

struct Node {
    Node* next;             // 0x00
    s32 unk4;
    Object* object;         // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef(Node* n) : node(n) {}
};

extern "C" NodeRef fn_1_2B4A0(List* list);

struct Iterator {
    List* list;
    NodeRef cur;
    u32 mask;               // 0x08
    u8 type;                // 0x0C
};

extern "C" Iterator fn_1_2D79C(void* manager, s32 a, s32 b);
extern "C" s32 fn_1_57474(void* o);
extern "C" void* lbl_1_bss_967C;

// The first argument (r3) is not read: the object is the second one (r4).
extern "C" void* fn_1_768DC(void*, void* obj) {
    return *(void**)((char*)*(void**)((char*)obj + 0x88) + 0x8);
}

static inline s32 Min8(s32 v) { return v < 8 ? v : 8; }

extern "C" void fn_1_768E8(void* self, void* obj, s32* nearCount, s32* farCount) {
    *nearCount = 0;
    *farCount = 0;

    // fn_1_57474 is a count with no side effects: the retail code calls it
    // twice per clamp, one call gives the same value.
    s32 n = fn_1_57474(obj);
    n = n < 8 ? fn_1_57474(obj) : 8;
    s32 band = 1;
    if (n > 1) {
        s32 m = fn_1_57474(obj);
        band = m < 8 ? fn_1_57474(obj) : 8;
    }

    Iterator it = fn_1_2D79C(lbl_1_bss_967C, 4, 0xFF);
    List* list = it.list;
    u32 mask = it.mask;
    u8 type = it.type;
    Node* cur = it.cur.node;

    Object* self_obj = (Object*)obj;
    while (cur != fn_1_2B4A0(list).node) {
        Object* item = cur->object;
        if (item != self_obj) {
            f32 dx = self_obj->px - item->px;
            f32 dy = self_obj->py - item->py;
            f32 dz = self_obj->pz - item->pz;
            f32 dist = dz * dz + (dx * dx + dy * dy);
            if (band > fn_1_57474(item)) {
                if (dist < *(f32*)((char*)self + 0x1640)) {
                    *nearCount += 1;
                }
            } else if (dist < *(f32*)((char*)self + 0x1914)) {
                *farCount += 1;
            }
        }
        cur = cur->next;
        // Skip the entries the filter rejects.
        while (cur != fn_1_2B4A0(list).node) {
            Object* o = cur->object;
            if (mask == 0xFFFFFFFF || (mask & o->flags) || type == o->type) {
                break;
            }
            cur = cur->next;
        }
    }
}
