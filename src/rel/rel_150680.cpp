// REL unit .text 0x150680..0x151008: five entry-table dispatchers over
// the 0x10-byte table at self->8->8+0x50. Each builds a 0x10-byte node
// through the allocator vtable +0x1C of self->0 (owner, vtable chain,
// self->8 at +8) and installs it at self->8->0x10.
//   fn_1_150680: scans entries counting those with +6 clear; on the
//     first entry with +6 set: when its +8 word is not positive it
//     writes 4 to inner+0x4C and builds lbl_1_data_1D4AC; else it
//     stores the count at inner+0x54, calls the inner vtable +0x80
//     method with the entry's +0 word, zeroes inner+0x68->0x10 and
//     builds lbl_1_data_1D424 / lbl_1_data_1D3FC by the +0xC byte.
//     At the end of the table it writes 0 to inner+0x4C and builds
//     lbl_1_data_1D4AC. Returns 1.
//   fn_1_1508EC: same scan by the +5 byte; an entry with +8 positive
//     or +0xD clear ends the scan with lbl_1_data_1D3C4, otherwise the
//     +0x80 call path builds lbl_1_data_1D584. Returns 1.
//   fn_1_150A6C: by inner+0x34: 0x12 increments the selected entry's
//     +8 word and sets +0xC; 5 accumulates the +0x30 method result
//     into +0x64 (when the selected entry's +4 byte is set); builds
//     lbl_1_data_1D374 for both, lbl_1_data_1D460 otherwise. Returns 1.
//   fn_1_150C68: increments the selected entry's +8 word, builds
//     lbl_1_data_1D374. Returns 1.
//   fn_1_150D24: walks the selected entry's target counters (see the
//     inline notes), rescaning the table from the start when the next
//     entry is empty; builds lbl_1_data_1D4D4 or lbl_1_data_1D3B0 by
//     the +0x60/+0x64 totals against the +0x1C object's +0x8C/+0x88
//     results, or installs the fn_1_151008 chain. Returns 4.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1D424;
extern char lbl_1_data_1D3FC;
extern char lbl_1_data_1D4AC;
extern char lbl_1_data_1D584;
extern char lbl_1_data_1D3C4;
extern char lbl_1_data_1D374;
extern char lbl_1_data_1D460;
extern char lbl_1_data_1D4D4;
extern char lbl_1_data_1D3B0;
void* fn_1_151008(void* allocator, void* arg);
}

struct Rel150680Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

struct Rel150680Target {
    u8 pad0[0xC];
    u32 fC;        // 0x0C
    u32 f10;       // 0x10
};

struct Rel150680Entry {
    void* f0;      // 0x00
    u8 f4;         // 0x04
    u8 f5;         // 0x05
    u8 f6;         // 0x06
    u8 pad7;
    s32 f8;        // 0x08
    u8 fC;         // 0x0C
    u8 fD;         // 0x0D
    u8 padE[2];
};                 // 0x10 bytes

struct Rel150680Slot {
    u8 pad0[0x10];
    u32 f10;       // 0x10
};

struct Rel150680Inner {
    void* f0;                   // 0x00
    void** vptr;                // 0x04
    u8 pad8[0x1C - 8];
    void* f1C;                  // 0x1C
    u8 pad20[0x34 - 0x20];
    u32 f34;                    // 0x34
    u8 pad38[0x4C - 0x38];
    u32 f4C;                    // 0x4C
    Rel150680Entry* entries;    // 0x50
    u32 f54;                    // 0x54
    u32 f58;                    // 0x58
    u32 f5C;                    // 0x5C
    u32 f60;                    // 0x60
    u32 f64;                    // 0x64
    Rel150680Slot* f68;         // 0x68
};

#define REL150680_NODE(dst, self_, vt3, fc)                                          \
    do {                                                                             \
        TwinAllocator* a = *(TwinAllocator**)(self_);                                \
        void* b = *(void**)((char*)(self_) + 8);                                     \
        dst = (Rel150680Node*)a->alloc(0x10);                                        \
        if (dst != 0) {                                                              \
            dst->owner = a;                                                          \
            dst->vt = &lbl_1_data_1C858;                                             \
            dst->vt = &lbl_1_data_1C844;                                             \
            dst->vt = &(vt3);                                                        \
            dst->f8 = b;                                                             \
            dst->fC = (fc);                                                          \
        }                                                                            \
    } while (0)

#define REL150680_INSTALL(self_, node)                                               \
    *(Rel150680Node**)((char*)*(void**)((char*)(self_) + 8) + 0x10) = (Rel150680Node*)(node)

#define REL150680_VCALL30(obj, arg)                                                  \
    ((int (*)(void*, void*))(*(void***)((char*)(obj) + 4))[0xC])(obj, arg)
#define REL150680_VCALL80(obj, arg)                                                  \
    ((void (*)(void*, void*))(*(void***)((char*)(obj) + 4))[0x20])(obj, arg)
#define REL150680_VCALL88(obj)                                                       \
    ((int (*)(void*))(*(void***)((char*)(obj) + 4))[0x22])(obj)
#define REL150680_VCALL8C(obj)                                                       \
    ((int (*)(void*))(*(void***)((char*)(obj) + 4))[0x23])(obj)

extern "C" int fn_1_150680(void* self) {
    Rel150680Inner* inner = *(Rel150680Inner**)((char*)*(void**)((char*)self + 8) + 8);
    Rel150680Entry* entry = inner->entries;
    u32 count = 0;
    while (entry->f0 != 0) {
        if (entry->f6 == 0) {
            count++;
            entry++;
            continue;
        }
        if (entry->f8 <= 0) {
            inner->f4C = 4;
            Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D4AC, 1);
            REL150680_INSTALL(self, node);
            return 1;
        }
        inner->f54 = count;
        REL150680_VCALL80(inner, entry->f0);
        inner->f68->f10 = 0;
        {
            Rel150680Node* node;
            if (entry->fC != 0) {
                REL150680_NODE(node, self, lbl_1_data_1D424, 1);
            } else {
                REL150680_NODE(node, self, lbl_1_data_1D3FC, 1);
            }
            REL150680_INSTALL(self, node);
        }
        return 1;
    }
    inner->f4C = 0;
    {
        Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D4AC, 1);
        REL150680_INSTALL(self, node);
    }
    return 1;
}

extern "C" int fn_1_1508EC(void* self) {
    Rel150680Inner* inner = *(Rel150680Inner**)((char*)*(void**)((char*)self + 8) + 8);
    Rel150680Entry* entry = inner->entries;
    u32 count = 0;
    while (entry->f0 != 0) {
        if (entry->f5 == 0) {
            count++;
            entry++;
            continue;
        }
        if (entry->f8 > 0 || entry->fD == 0) {
            break;
        }
        inner->f54 = count;
        REL150680_VCALL80(inner, entry->f0);
        inner->f68->f10 = 0;
        {
            Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D584, 1);
            REL150680_INSTALL(self, node);
        }
        return 1;
    }
    {
        Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D3C4, 1);
        REL150680_INSTALL(self, node);
    }
    return 1;
}

extern "C" int fn_1_150A6C(void* self) {
    Rel150680Inner* inner = *(Rel150680Inner**)((char*)*(void**)((char*)self + 8) + 8);
    u32 mode = inner->f34;
    if (mode == 0x12) {
        Rel150680Entry* entry = &inner->entries[inner->f54];
        entry->f8++;
        entry->fC = 1;
        Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D374, 1);
        REL150680_INSTALL(self, node);
        return 1;
    }
    if (mode == 5) {
        Rel150680Entry* entry = &inner->entries[inner->f54];
        if (entry->f4 != 0) {
            u32 old60 = inner->f60;
            inner->f60 = old60 + 1;
            u32 old64 = inner->f64;
            int r = REL150680_VCALL30(inner, (void*)old60);
            inner->f64 = old64 + (u32)r;
        }
        Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D374, 1);
        REL150680_INSTALL(self, node);
        return 1;
    }
    {
        Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D460, 1);
        REL150680_INSTALL(self, node);
    }
    return 1;
}

extern "C" int fn_1_150C68(void* self) {
    void* mid = *(void**)((char*)self + 8);
    Rel150680Inner* inner = *(Rel150680Inner**)((char*)mid + 8);
    Rel150680Entry* entry = &inner->entries[inner->f54];
    entry->f8++;
    Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D374, 1);
    REL150680_INSTALL(self, node);
    return 1;
}

extern "C" int fn_1_150D24(void* self) {
    Rel150680Inner* inner = *(Rel150680Inner**)((char*)*(void**)((char*)self + 8) + 8);
    Rel150680Entry* entries = inner->entries;
    u32 idx = inner->f54;
    Rel150680Entry* entry = &entries[idx];
    Rel150680Target* target = (Rel150680Target*)entry->f0;
    if ((u32)target->f10 < (u32)(target->fC - 1)) {
        target->f10++;
        void* node = fn_1_151008(*(void**)self, *(void**)((char*)self + 8));
        REL150680_INSTALL(self, node);
        return 4;
    }
    int c = REL150680_VCALL8C(inner->f1C);
    if ((u32)c >= 1) {
        int a = REL150680_VCALL30(inner, inner);
        int b = REL150680_VCALL88(inner->f1C);
        if (b >= a) {
            entry->fD = 1;
        }
    }
    idx++;
    inner->f54 = idx;
    Rel150680Entry* next = &entries[idx];
    if (next->f0 != 0) {
        *(u32*)((char*)next->f0 + 0x10) = 0;
        next->f8 = 0;
        next->fC = 0;
        next->fD = 0;
        REL150680_VCALL80(inner, next->f0);
        void* node = fn_1_151008(*(void**)self, *(void**)((char*)self + 8));
        REL150680_INSTALL(self, node);
        return 4;
    }
    u32 flag = 0;
    u32 i = 0;
    while (i < idx) {
        Rel150680Entry* e = &entries[i];
        REL150680_VCALL80(inner, e->f0);
        Rel150680Target* t = (Rel150680Target*)e->f0;
        if (e->f8 != (s32)t->fC) {
            if (e->f4 == 0) {
                u32 old60 = inner->f60;
                inner->f60 = old60 + 1;
                u32 old64 = inner->f64;
                int r = REL150680_VCALL30(inner, (void*)old60);
                inner->f64 = old64 + (u32)r;
            }
            flag = 1;
        }
        i++;
    }
    if ((u8)flag != 0) {
        s32 v60 = (s32)inner->f60;
        int c2 = REL150680_VCALL8C(inner->f1C);
        if (v60 <= c2) {
            s32 v64 = (s32)inner->f64;
            int b2 = REL150680_VCALL88(inner->f1C);
            if (v64 > b2) {
                Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D4D4, 1);
                REL150680_INSTALL(self, node);
                return 4;
            }
        } else {
            Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D4D4, 1);
            REL150680_INSTALL(self, node);
            return 4;
        }
    }
    {
        Rel150680Node* node; REL150680_NODE(node, self, lbl_1_data_1D3B0, 1);
        REL150680_INSTALL(self, node);
    }
    return 4;
}
