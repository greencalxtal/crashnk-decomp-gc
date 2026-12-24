// ig unit .text 0x800FC3F8-0x800FC96C
// fn_800FC3F8: per-node handler that passes the node's current slot value to the
// active object (lbl_8023F70C, vtable slot 0x98).
// fn_800FC48C: the two-buffer draw pass of that object. It redirects the handlers
// of every class in the lbl_802408A8 list to fn_800FC3F8, rebuilds the colour
// arrays, pushes the render-state references, traverses, pops them.

#include "ig/ig_object.h"
#include "ig/ig_meta_object.h"

extern "C" {
extern igU8* lbl_80239590;      /* meta: slot index at +8 */
extern igMetaObject* lbl_802408A8;
extern void* lbl_8023F720;      /* dispatch table: handler array at +0x10 */
extern void* lbl_8023F70C[];    /* [0]: object running fn_800FC48C */
extern igU8 lbl_8023F220[];     /* static references, +0x4C8..+0x4E8 */

igS32 fn_80056A68(void* self);
void* fn_800569BC(void* self, igS32 target);
void* fn_801361E0(void* list, void* object, void* handler);
igS32 fn_801362B8(void* host, void* node);
void fn_8005BAB8(void* list, igS32 newCount);
void fn_8012B7F0(void* a, void* b, igS32 c);
void fn_8012B8F8(void* a);
void fn_800FBBBC(void* self, void* arg1);
void* fn_8009ACD8(void* pool);
void fn_800FC96C(void* manager, void* ref);
void fn_800FCA2C(void* manager, void* ref);
}

#define FIELD(p, off) (*(void**)((igU8*)(p) + (off)))

static inline void callSlot(void* obj, igS32 slot, igS32 arg) {
    ((void (*)(void*, igS32))(*(void***)obj)[slot / 4])(obj, arg);
}

static inline void callSlot(void* obj, igS32 slot, void* arg) {
    ((void (*)(void*, void*))(*(void***)obj)[slot / 4])(obj, arg);
}

extern "C" igS32 fn_800FC3F8(void* host, void* node) {
    igU8* mgr = (igU8*)FIELD(host, 0x34);
    igS32 index = (*(igS32**)(mgr + 0x44))[*(igS32*)(lbl_80239590 + 8)];
    igU8* entry = (igU8*)((void**)FIELD(FIELD(mgr, 0x10), 0x10))[index];
    void* value = *(igS32*)(entry + 8) == 0 ? 0 : ((void**)FIELD(entry, 0x10))[*(igS32*)(entry + 8) - 1];
    void* self = lbl_8023F70C[0];
    ((void (*)(void*, void*, void*))(*(void***)self)[0x98 / 4])(self, node, value);
    return 0;
}

extern "C" void fn_800FC48C(void* self, void* host) {
    if (FIELD(self, 0x20) == 0 || FIELD(self, 0x24) == 0)
        return;

    callSlot(FIELD(self, 0x20), 0x58, (igS32)0);
    callSlot(FIELD(FIELD(self, 0x20), 0xC), 0x7C, (igS32)0);
    callSlot(FIELD(FIELD(self, 0x20), 0xC), 0x80, (igS32)0);
    callSlot(FIELD(FIELD(self, 0x24), 0xC), 0x7C, (igS32)0);
    callSlot(FIELD(FIELD(self, 0x24), 0xC), 0x80, (igS32)0);
    callSlot(FIELD(FIELD(self, 0x24), 0xC), 0x74, (igS32)0);
    callSlot(FIELD(FIELD(self, 0x20), 0xC), 0x78, (igS32)0);
    callSlot(FIELD(self, 0x94), 0x78, FIELD(self, 0x34));
    callSlot(FIELD(self, 0x98), 0x78, FIELD(self, 0x30));

    void* classes = lbl_802408A8;
    void* mgr = FIELD(host, 0x34);
    igU8* table = (igU8*)lbl_8023F720;
    igS32 count = fn_80056A68(classes);
    void* saved[35];
    for (igS32 i = 0; i < count; i++) {
        igU8* meta = (igU8*)fn_800569BC(classes, i);
        saved[i] = ((void**)FIELD(table, 0x10))[*(igS32*)(meta + 8)];
        fn_801361E0(table, meta, (void*)fn_800FC3F8);
    }

    lbl_8023F70C[0] = self;
    fn_8005BAB8(FIELD(self, 0x28), 0);
    fn_8005BAB8(FIELD(self, 0x2C), 0);
    fn_801362B8(host, self);
    for (igS32 j = 0; j < count; j++)
        fn_801361E0(table, fn_800569BC(classes, j), saved[j]);

    fn_8012B7F0(FIELD(host, 0x44), 0, 0);
    fn_800FBBBC(self, host);

    igU8* s = lbl_8023F220;
    void* device = FIELD(host, 0x20);
    if (((igS32 (*)(void*, igS32))(*(void***)device)[0x50 / 4])(device, 8) >= 2) {
        if (FIELD(s, 0x4E0) == 0) {
            FIELD(s, 0x4E0) = fn_8009ACD8(0);
            callSlot(FIELD(s, 0x4E0), 0x74, (igS32)1);
            callSlot(FIELD(s, 0x4E0), 0x58, (igS32)1);
        }
        callSlot(FIELD(self, 0x20), 0x58, (igS32)1);
        callSlot(FIELD(self, 0x98), 0x58, (igS32)1);

        fn_800FCA2C(mgr, FIELD(s, 0x4E8));
        fn_800FCA2C(mgr, FIELD(s, 0x4E4));
        fn_800FCA2C(mgr, FIELD(s, 0x4CC));
        fn_800FCA2C(mgr, FIELD(self, 0x24));
        fn_800FCA2C(mgr, FIELD(s, 0x4D8));
        fn_800FCA2C(mgr, FIELD(self, 0x94));
        fn_800FCA2C(mgr, FIELD(s, 0x4E0));
        fn_800FCA2C(mgr, FIELD(self, 0x20));
        fn_800FCA2C(mgr, FIELD(s, 0x4DC));
        fn_800FCA2C(mgr, FIELD(self, 0x98));
        fn_801362B8(host, self);
        fn_800FC96C(mgr, FIELD(self, 0x98));
        fn_800FC96C(mgr, FIELD(s, 0x4DC));
        fn_800FC96C(mgr, FIELD(self, 0x20));
        fn_800FC96C(mgr, FIELD(s, 0x4E0));
        fn_800FC96C(mgr, FIELD(self, 0x94));
        fn_800FC96C(mgr, FIELD(s, 0x4D8));
        fn_800FC96C(mgr, FIELD(self, 0x24));
        fn_800FC96C(mgr, FIELD(s, 0x4CC));
        fn_800FC96C(mgr, FIELD(s, 0x4E4));
        fn_800FC96C(mgr, FIELD(s, 0x4E8));
    } else {
        fn_800FCA2C(mgr, FIELD(s, 0x4E8));
        fn_800FCA2C(mgr, FIELD(s, 0x4E4));
        fn_800FCA2C(mgr, FIELD(s, 0x4CC));
        fn_800FCA2C(mgr, FIELD(s, 0x4D8));
        fn_800FCA2C(mgr, FIELD(self, 0x24));
        fn_800FCA2C(mgr, FIELD(self, 0x94));
        fn_801362B8(host, self);
        fn_800FC96C(mgr, FIELD(self, 0x94));
        fn_800FC96C(mgr, FIELD(self, 0x24));
        fn_800FCA2C(mgr, FIELD(self, 0x20));
        fn_800FCA2C(mgr, FIELD(self, 0x98));
        fn_800FCA2C(mgr, FIELD(s, 0x4D4));
        fn_800FCA2C(mgr, FIELD(s, 0x4C8));
        fn_801362B8(host, self);
        fn_800FC96C(mgr, FIELD(s, 0x4C8));
        fn_800FC96C(mgr, FIELD(s, 0x4D4));
        fn_800FC96C(mgr, FIELD(self, 0x98));
        fn_800FC96C(mgr, FIELD(self, 0x20));
        fn_800FC96C(mgr, FIELD(s, 0x4D8));
        fn_800FC96C(mgr, FIELD(s, 0x4CC));
        fn_800FC96C(mgr, FIELD(s, 0x4E4));
        fn_800FC96C(mgr, FIELD(s, 0x4E8));
    }
    fn_8012B8F8(FIELD(host, 0x44));
}
