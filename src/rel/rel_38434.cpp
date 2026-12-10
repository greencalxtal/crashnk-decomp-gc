// REL unit .text 0x38434..0x386B8 (auto/tu_038434).
//
// fn_1_38434 is the boot-manager constructor: it clears the manager fields,
// asks the allocator for four small objects and wires them together, then
// lazily builds two global singletons (0x16CB0, 0x28B0) through fn_1_680CC and
// fn_1_A114. Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_038434.s); every call's arguments were
// traced in the asm. Equivalent C: the object layout is modelled by offset
// and the shapes do not reproduce retail byte for byte.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern void* lbl_1_data_3F30[];
extern void* lbl_1_data_3FB4[];
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_28B0;
extern u8 lbl_1_bss_B838;
extern void* fn_1_680CC(void* object, void* allocator);
extern void* fn_1_A114(void* object, void* allocator);

// The allocator interface: vtable slot 0x1C is allocate(size).
struct AllocatorVt {
    u8 pad[0x1C];
    void* (*alloc)(void* self, s32 size);
};

struct Allocator {
    AllocatorVt* vt;
};

// The 0x1C-byte object allocated below: a free-list owner.
struct Node {
    Node* next;  // 0x0
    Node* prev;  // 0x4
    u32 unk8;    // 0x8
};

struct NodeList {
    void* owner;  // 0x00
    Node* nodes;  // 0x04
    Node* head;   // 0x08
    Node* unkC;   // 0x0C
    Node* first;  // 0x10
    u32 unk14;    // 0x14
    u32 count;    // 0x18
};

struct BootMgr {
    void* owner;      // 0x000
    void* unk4;       // 0x004
    u32 unk8;         // 0x008
    s32 unkC;         // 0x00C
    u32 unk10;        // 0x010
    u32 unk14;        // 0x014
    u32 unk18;        // 0x018
    void* unk1C;      // 0x01C
    u8 unk20;         // 0x020
    u8 pad21[0xCF];   // 0x021..0x0EF
    u32 unkF0;        // 0x0F0
    u8 padF4[0x60];   // 0x0F4..0x153
    u32 unk154;       // 0x154
    u8 unk158;        // 0x158
    u8 pad159[3];     // 0x159..0x15B
    u32 unk15C;       // 0x15C
    u8 unk160;        // 0x160
    u8 pad161[3];     // 0x161..0x163
    void* unk164;     // 0x164
    s32 unk168;       // 0x168
};

BootMgr* fn_1_38434(BootMgr* mgr, Allocator* alloc) {
    NodeList* list;
    Node* nodes;
    void* object;
    void* singleton;
    u32 i;

    mgr->owner = alloc;
    mgr->unk8 = 0;
    mgr->unkC = -1;
    mgr->unk14 = 0;
    mgr->unk18 = 0;
    mgr->unkF0 = 0;
    mgr->unk154 = 0;
    mgr->unk158 = 0;
    mgr->unk15C = 0;
    mgr->unk160 = 0;
    mgr->unk168 = -1;

    object = alloc->vt->alloc(alloc, 4);
    if (object != 0) {
        *(void**)object = lbl_1_data_3FB4;
        *(void**)object = lbl_1_data_3F30;
    }
    mgr->unk4 = object;

    object = alloc->vt->alloc(alloc, 8);
    if (object != 0) {
        ((void**)object)[0] = alloc;
        list = (NodeList*)alloc->vt->alloc(alloc, 0x1C);
        if (list != 0) {
            list->owner = alloc;
            list->count = 0x40;
            list->unk14 = 0;
            list->nodes = (Node*)alloc->vt->alloc(alloc, (list->count + 2) * 0xC);
            list->first = list->nodes;
            nodes = list->nodes;
            nodes[0].next = &nodes[0];
            nodes[0].prev = &nodes[0];
            list->head = list->nodes;
            for (i = 1; i <= list->count + 1; i++) {
                nodes[i].prev = &nodes[i - 1];
                if (i < list->count + 1) {
                    nodes[i].next = &nodes[i + 1];
                }
            }
            nodes[list->count + 1].next = &nodes[1];
            nodes[1].prev = &nodes[list->count + 1];
            list->unkC = &nodes[1];
        }
        ((void**)object)[1] = list;
    }
    mgr->unk164 = object;

    if (lbl_1_bss_16CB0 == 0) {
        singleton = alloc->vt->alloc(alloc, 0x6790);
        if (singleton != 0) {
            singleton = fn_1_680CC(singleton, alloc);
        }
        lbl_1_bss_16CB0 = singleton;
    }
    mgr->unk1C = lbl_1_bss_16CB0;

    if (lbl_1_bss_28B0 == 0) {
        singleton = alloc->vt->alloc(alloc, 0x26C);
        if (singleton != 0) {
            singleton = fn_1_A114(singleton, alloc);
        }
        lbl_1_bss_28B0 = singleton;
    }
    mgr->unk20 = 0;
    mgr->unk10 = 0;
    lbl_1_bss_B838 = 0;
    return mgr;
}
} // extern "C"
