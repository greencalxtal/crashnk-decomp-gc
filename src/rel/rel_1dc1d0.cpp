// REL unit .text 0x1DC1D0..0x1DC6FC (VV rendering: car smoke effect).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
//
// Four functions, traced call by call in the retail disassembly:
//
// fn_1_1DC1D0 (0x1DC1D0, 356 B): draw callback registered with fn_801361BC.
//   arg1 is the owner (vtable slot 0x88, Vec3* at +0x7C, enable byte at
//   +0x120); arg0 is the emitter (manager at +0x34, node at +0x44, local
//   matrix at +0xA4). The owner's position is transformed in place by
//   (manager entry proto + 0xC) * local, the node's bit 2 is set around the
//   slot-0x88 call, and the original position is written back afterwards.
//
// fn_1_1DC334 (0x1DC334, 104 B): takes a reference from fn_80100948,
//   registers fn_1_1DC1D0 with fn_801361BC (object, lbl_1_bss_54288, callback),
//   then releases the reference.
//
// fn_1_1DC39C (0x1DC39C, 732 B): for "gfx/sfx/carsmoke.png" and
//   "gfx/sfx/carsmokeb.png", if the resource's slot 0x78 reports true, creates
//   a smoke object through fn_80097A64, stores it in its global, configures it
//   through its vtable (slots 0x74/0x78/0x7C/0x80 and the words at +0x2C and
//   +0x3C) and hands it and the resource to fn_80097578. Both references are
//   released at the end.
//
// fn_1_1DC678 (0x1DC678, 132 B): releases the two smoke globals and clears
//   them. Retail dereferences both without a NULL check; so does this C.
//
// Relocations: the two strings are ordinary .rodata here, not the retail
// .data labels, so the object differs from retail in section layout only.
// Every call's argument registers were traced in the asm; the 3rd and 4th
// arguments that the retail call sites leave in r5/r6 (fn_80097578, the
// slot-0x74 calls) are not passed, because the callees ignore them.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct M44 {
    f32 m[16];
};

struct Array {
    u8 pad00[0x10];
    void** items;  // 0x10
};

struct Manager {
    u8 pad00[0x10];
    Array* entries;  // 0x10
    u8 pad14[0x44 - 0x14];
    s32* index;  // 0x44, indexed by the meta object's id
};

struct Entry {
    u8 pad00[0x08];
    s32 count;        // 0x08
    u8 pad0C[4];
    void** values;    // 0x10
    void* fallback;   // 0x14
    s32 valueIndex;   // 0x18, negative means "use the last value"
};

struct Node {
    u8 pad00[0x0C];
    u32 flags;  // 0x0C, bit 2 is set around the owner's draw call
};

struct Emitter {
    u8 pad00[0x34];
    Manager* mgr;  // 0x34
    u8 pad38[0x44 - 0x38];
    Node* node;    // 0x44
    u8 pad48[0xA4 - 0x48];
    M44 local;     // 0xA4
};

struct OwnerVt {
    u8 pad00[0x88];
    s32 (*slot88)(void* self, void* emitter, void* node);  // 0x88
};

struct Owner {
    OwnerVt* vtable;  // 0x00
    u8 pad04[0x7C - 0x04];
    Vec3* pos;        // 0x7C
    u8 pad80[0x120 - 0x80];
    u8 enabled;       // 0x120
};

// Reference-counted object: the count is the word at +4, its low 23 bits.
struct RefObj {
    void* vtable;  // 0x00
    u32 refs;      // 0x04
};

struct ResVt {
    u8 pad00[0x78];
    u8 (*findOrLoad)(void* self, const char* name);  // 0x78
};

struct SmokeVt {
    u8 pad00[0x74];
    void (*slot74)(void* self, s32 v);  // 0x74
    void (*slot78)(void* self, s32 v);  // 0x78
    void (*slot7C)(void* self, s32 v);  // 0x7C
    void (*slot80)(void* self, s32 v);  // 0x80
};

struct Smoke {
    SmokeVt* vtable;  // 0x00
    u32 refs;         // 0x04
    u8 pad08[0x2C - 0x08];
    s32 unk2C;        // 0x2C
    u8 pad30[0x3C - 0x30];
    s32 unk3C;        // 0x3C
};

struct SfxSystem {
    u8 pad00[0x64];
    s32 handle64;  // 0x64
};

extern "C" {
extern void* lbl_1_bss_54288;      // singleton handle, passed by value
extern Smoke* lbl_1_bss_54620;     // "carsmoke.png" smoke object
extern Smoke* lbl_1_bss_54624;     // "carsmokeb.png" smoke object
extern SfxSystem* lbl_1_bss_730;   // system object, handle64 at +0x64
extern void* lbl_80239590;         // meta object, its id at +8

void* fn_8004E1C0();
void* fn_80100948(void*);
void fn_801361BC(void* self, void* arg, void* callback);
void fn_800590E4(void* obj);
void* fn_800CC6E4(s32 handle);
void* fn_80097A64(s32 handle);
void fn_80097578(void* self, void* value, s32 index);
void fn_800A66FC(M44* m);
void fn_800A67F4(M44* out, M44* a, M44* b);
void fn_800AD8E4(void* out, void* in, M44* m);
}

// Drops one reference: the count goes down, and at zero (low 23 bits) the
// object is destroyed. A NULL pointer is ignored.
static void refRelease(void* p) {
    RefObj* r = (RefObj*)p;
    if (r != 0) {
        r->refs = r->refs - 1;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(r);
        }
    }
}

extern "C" s32 fn_1_1DC1D0(void* arg0, void* arg1) {
    Emitter* emitter = (Emitter*)arg0;
    Owner* owner = (Owner*)arg1;
    M44 sp8;

    if (owner->enabled == 0) {
        return 0;
    }

    fn_800A66FC(&sp8);
    s32 metaIndex = *(s32*)((char*)lbl_80239590 + 8);
    Manager* mgr = emitter->mgr;
    Entry* entry = (Entry*)mgr->entries->items[mgr->index[metaIndex]];
    void* proto;
    if (entry->valueIndex >= 0) {
        proto = entry->values[entry->valueIndex];
    } else if (entry->count != 0) {
        s32 last = entry->count - 1;
        proto = entry->values[last];
    } else {
        proto = entry->fallback;
    }
    fn_800A67F4(&sp8, (M44*)((char*)proto + 0xC), &emitter->local);

    // The position is restored after the call, so it is read first.
    Vec3* pos = owner->pos;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    fn_800AD8E4(pos, pos, &sp8);

    Node* node = emitter->node;
    node->flags = node->flags | 4;
    s32 result = owner->vtable->slot88(owner, emitter, node);
    emitter->node->flags = emitter->node->flags & 0xFFFFFFFB;

    pos = owner->pos;
    pos->x = x;
    pos->y = y;
    pos->z = z;
    return result;
}

extern "C" void fn_1_1DC334(void) {
    RefObj* volatile h = (RefObj*)fn_80100948(fn_8004E1C0());
    fn_801361BC(h, lbl_1_bss_54288, (void*)fn_1_1DC1D0);
    refRelease(h);
}

extern "C" void fn_1_1DC39C(void) {
    RefObj* spC = (RefObj*)fn_800CC6E4(lbl_1_bss_730->handle64);
    if (((ResVt*)spC->vtable)->findOrLoad(spC, "gfx/sfx/carsmoke.png")) {
        Smoke* smoke = (Smoke*)fn_80097A64(lbl_1_bss_730->handle64);
        lbl_1_bss_54620 = smoke;
        smoke->vtable->slot74(smoke, 0);
        smoke->vtable->slot78(smoke, 2);
        smoke->vtable->slot7C(smoke, 0);
        smoke->vtable->slot80(smoke, 0);
        smoke->unk2C = 0;
        smoke->vtable->slot74(smoke, 1);
        smoke->vtable->slot78(smoke, 1);
        smoke->unk3C = 1;
        fn_80097578(smoke, spC, 0);
    }

    RefObj* sp8 = (RefObj*)fn_800CC6E4(lbl_1_bss_730->handle64);
    if (((ResVt*)sp8->vtable)->findOrLoad(sp8, "gfx/sfx/carsmokeb.png")) {
        Smoke* smoke = (Smoke*)fn_80097A64(lbl_1_bss_730->handle64);
        lbl_1_bss_54624 = smoke;
        smoke->vtable->slot74(smoke, 0);
        smoke->vtable->slot78(smoke, 2);
        smoke->vtable->slot7C(smoke, 0);
        smoke->vtable->slot80(smoke, 0);
        smoke->unk2C = 0;
        smoke->vtable->slot74(smoke, 1);
        smoke->vtable->slot78(smoke, 1);
        smoke->unk3C = 1;
        fn_80097578(smoke, sp8, 0);
    }

    refRelease(sp8);
    refRelease(spC);
}

extern "C" void fn_1_1DC678(void) {
    RefObj* a = (RefObj*)lbl_1_bss_54620;
    a->refs = a->refs - 1;
    if ((a->refs & 0x7FFFFF) == 0) {
        fn_800590E4(a);
    }
    lbl_1_bss_54620 = 0;

    RefObj* b = (RefObj*)lbl_1_bss_54624;
    b->refs = b->refs - 1;
    if ((b->refs & 0x7FFFFF) == 0) {
        fn_800590E4(b);
    }
    lbl_1_bss_54624 = 0;
}
