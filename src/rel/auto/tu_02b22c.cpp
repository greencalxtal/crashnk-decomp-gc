// main_rel unit .text 0x2B22C-0x2B494
// Destructor of the slot manager.

#include "rel/slot_mgr.h"

extern "C" {
extern void* lbl_1_bss_23338;
extern void* lbl_1_bss_2C320[];
void fn_1_A13C0(void* p, int flag);
void fn_1_2AF04(void);
void fn_1_2AF80(void);
void fn_1_2AFFC(void);
void fn_1_2B06C(void);
void fn_1_2B0DC(void);
void fn_1_2B14C(void);
void fn_1_2B1BC(void);
void fn_1_2B63C(Iterator* out, List* holder, int mask, int type);
void fn_1_2B4AC(ListHolder* self, Iterator* it);
void fn_1_AE978(void* list, void* arg);
void fn_80006E00(void* p);
}

struct Pool {
    virtual void v0();
    virtual void release();   // +0x0C
};

struct Released {
    u32 unk0;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void release();   // +0x24
};

extern "C" SlotMgr* fn_1_2B22C(SlotMgr* self, short flag) {
    if (self != 0) {
        if (lbl_1_bss_23338 != 0) {
            Allocator* a = *(Allocator**)lbl_1_bss_23338;
            fn_1_A13C0(lbl_1_bss_23338, -1);
            a->free(lbl_1_bss_23338);
            lbl_1_bss_23338 = 0;
        }
        fn_1_2AF04();
        fn_1_2AF80();
        fn_1_2AFFC();
        ((Pool*)self->pool)->release();
        Iterator it;
        fn_1_2B63C(&it, (List*)self->holder, -1, 0xff);
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            fn_1_AE978(lbl_1_bss_2C320[0], it.cur.node->object);
            ((Released*)it.cur.node->object)->release();
            fn_1_2B4AC(self->holder, &it);
        }
        ListHolder* holder = self->holder;
        if (holder != 0) {
            List* list = holder->list;
            if (list != 0) {
                Node* node = fn_1_2B494(list).node;
                while (node != fn_1_2B4A0(list).node) {
                    node = Erase(list, node);
                }
                list->allocator->free(list->nodes);
                list->allocator->free(list);
            }
            holder->allocator->free(holder);
        }
        fn_1_2B06C();
        fn_1_2B0DC();
        fn_1_2B14C();
        fn_1_2B1BC();
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
