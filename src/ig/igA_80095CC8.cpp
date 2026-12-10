// Engine unit .text 0x80095CC8..0x80095F84: meta-field registration, a
// member getter, a node-state updater and a lazy-holder dispatch (4
// functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igU32 lbl_8023B010;
extern void* lbl_80239628;
extern char lbl_80202A98[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
void* fn_80056674(void*, int);
void fn_80056738(void*, void*, void*, void*, int);
void fn_80045A94(void*, int);
igU32 fn_800575B0(void*);
void* fn_8005A8B4(void* self);
igObject* fn_80095278(void*);
void fn_800B1A98(igS32, igS32, int);
}

// Registered meta field: byte flags at +26..+2C, shared value at +38.
struct MetaField {
    igU8 _00[0x26];
    igU8 f26;  // 0x26
    igU8 f27;  // 0x27
    igU8 f28;  // 0x28
    igU8 _29[0x03];
    igU8 f2C;  // 0x2C
    igU8 _2D[0x0B];
    igU32 f38; // 0x38
};

struct EngineNode {
    void** vtable;      // 0x00
    igU8 _04[0x0C];
    igS32 f10;          // 0x10
    igS32 f14;          // 0x14
    igU8 _18[0x08];
    EngineNode* f20;    // 0x20
    igS32 f24;          // 0x24
    igS32 f28;          // 0x28
    igS32 f2C;          // 0x2C
};

struct EngineOwner {
    igU8 _00[0x0C];
    EngineNode* f0C;    // 0x0C
    igU8 _10[0x50];
    igS32 f60;          // 0x60
};

extern "C" void fn_80095CC8() {
    void* meta = lbl_80239628;
    char* table = lbl_80202A98;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x1C, 2);
    MetaField* field = (MetaField*)fn_80056674(meta, index);
    fn_80045A94(field, -1);
    field->f26 = 0;
    MetaField* field2 = (MetaField*)fn_80056674(meta, index + 1);
    if (lbl_8023B010 == 0)
        lbl_8023B010 = fn_800575B0(lbl_802329D0->_34);
    field2->f38 = lbl_8023B010;
    field2->f26 = 0;
    field2->f28 = 1;
    field2->f27 = 1;
    field2->f2C = 3;
    fn_80056738(meta, table + 0x30, table + 0x38, table + 0x40, index);
}

extern "C" igS32 fn_80095DC4(EngineOwner* self) {
    return self->f60;
}

extern "C" void fn_80095DCC(EngineOwner* self, igS32 arg) {
    EngineNode* node = self->f0C;
    if (node == 0)
        return;
    if (node->f14 < 0) {
        ((void (*)(EngineNode*))(*(void***)node)[0x54 / 4])(node);
        node = self->f0C;
        if (node->f14 < 0)
            return;
    }
    node = self->f0C;
    if (node->f24 == 2) {
        EngineNode* inner = node->f20;
        if (inner == 0)
            return;
        if (inner->f2C != 3) {
            ((void (*)(EngineNode*))(*(void***)inner)[0x64 / 4])(inner);
            self->f0C->f20->f2C = 3;
        }
        EngineNode* owner = self->f0C;
        EngineNode* target = owner->f20;
        igS32 value = target->f24;
        if (value <= -1 && owner->f10 == 0)
            target->f24 = value;
    } else {
        fn_800B1A98(arg, node->f14, 0);
    }
}

extern "C" void fn_80095EB8(EngineOwner* self, igS32 arg) {
    if (self->f0C == 0) {
        void* pool = fn_8005A8B4(self);
        igObject* object = fn_80095278(pool);
        igObject* tmp = object;
        if (object != 0)
            object->addRef();
        if (self->f0C != 0)
            ((igObject*)self->f0C)->release();
        self->f0C = (EngineNode*)object;
        if (tmp != 0)
            tmp->release();
    }
    EngineNode* node = self->f0C;
    ((void (*)(EngineNode*, igS32))(*(void***)node)[0x5C / 4])(node, arg);
}
