// main_rel unit .text 0xF1A7C-0xF25EC (HUD): kart name/score/status elements.
#include "rel/hud_f1a7c.h"

struct Node;
struct Item {
    u8 pad0[8];
    char* obj;     // 0x08
    u8 type;       // 0x0C
    u8 padD[3];
    u32 flags;     // 0x10
};

struct Node {
    Node* next;    // 0x00
    u8 pad4[4];
    Item* obj;     // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_1B804(List* list);   // end of list

static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() : list(0), cur(0) {}
};

struct Iterator : ListIt {
    u32 mask;      // 0x08
    u8 type;       // 0x0C

    Iterator() : mask(0xFFFFFFFF), type(0xFF) {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_1B804(list))) {
            Item* object = cur.node->obj;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" Iterator fn_1_4E498(void* pool, s32 mask, s32 type);
extern "C" s32 fn_1_E894C(void* mgr, s32 id);
extern "C" s32 fn_1_E89E4(void* mgr, s32 id);
extern "C" s32 fn_1_E8C34(void* mgr, void* kart);

extern "C" char lbl_1_data_13D58[];
extern "C" char lbl_1_data_13F44[];
extern "C" char lbl_1_data_13F50[];
extern "C" char lbl_1_data_13F6C[];
extern "C" char lbl_1_data_13F70[];
extern "C" u8 lbl_1_bss_3ECE4[];
extern "C" const f32 lbl_1_rodata_15A8C;
extern "C" const f32 lbl_1_rodata_15AA0;
extern "C" const f32 lbl_1_rodata_15AA4;
extern "C" const f32 lbl_1_rodata_15AA8;

extern "C" void fn_1_F1A7C(char* self) {
    char buf[0x10];
    char* kart = (char*)fn_1_4EDD8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    (*(Elem**)(self + 0xA8))->v20();
    Vec2 size;
    size.x = lbl_1_rodata_15AA0;
    size.y = lbl_1_rodata_15AA0;
    fn_1_ED1D4(*(void**)(self + 0xA8), &size);
    Vec3 pos = *(Vec3*)(self + 0x30);
    pos.x -= lbl_1_rodata_15AA4;
    pos.y += lbl_1_rodata_15AA4;
    fn_1_ED0E8(*(void**)(self + 0xA8), &pos);
    s32 name = S32AT(kart, 0x1C);
    s32 num;
    if (S32AT(lbl_1_bss_28B0, 0x180) == 3 && S32AT(lbl_1_bss_28B0, 0x184) == 0xB) {
        num = S32AT(lbl_1_bss_28B0, 0x198);
    } else {
        num = S32AT(kart, 0x24);
    }
    ((Elem*)self)->v2C(1);
    sprintf(buf, lbl_1_data_13F44, name, num);
    fn_1_EDD8C(self, buf);
}

extern "C" void fn_1_F1BA4(char* self) {
    char buf[0x40];
    Item* kart = (Item*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart != 0) {
        s32 sum = fn_1_E894C(lbl_1_bss_3AEC0, U16AT(kart->obj, 8));
        if (U32AT(lbl_1_bss_28B0, 0x18C) != 0 && S32AT(lbl_1_bss_28B0, 0x180) == 4 &&
            S32AT(lbl_1_bss_28B0, 0x184) == 0xF) {
            Iterator it;
            it = fn_1_4E498(lbl_1_bss_12C5C, 4, 0xFF);
            u8 type = it.type;
            u32 mask = it.mask;
            while (!Test(it.cur == fn_1_1B804(it.list))) {
                Item* item = it.cur.node->obj;
                if (item != kart) {
                    char* obj = item->obj;
                    if (S32AT(obj, 0x24) == S32AT(kart->obj, 0x24)) {
                        sum += fn_1_E894C(lbl_1_bss_3AEC0, U16AT(obj, 8));
                    }
                }
                it.next(mask, type);
            }
        }
        sprintf(buf, lbl_1_data_13F50, sum);
        s32 len = strlen(buf);
        if (S32AT(self, 0xA8) != len) {
            Vec3 pos = *(Vec3*)(self + 0x30);
            pos.x -= lbl_1_rodata_15AA8 * (f32)(len - S32AT(self, 0xA8));
            fn_1_ED0E8(self, &pos);
            S32AT(self, 0xA8) = len;
        }
        fn_1_EDD8C(self, buf);
        ((Elem*)self)->v2C(1);
    } else {
        ((Elem*)self)->v2C(0);
    }
}

extern "C" void fn_1_F1E34(char* self) {
    char buf[0x10];
    Item* kart = (Item*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart != 0) {
        sprintf(buf, lbl_1_data_13F50, fn_1_E89E4(lbl_1_bss_3AEC0, U16AT(kart->obj, 8)));
        fn_1_EDD8C(self, buf);
        ((Elem*)self)->v2C(1);
    } else {
        ((Elem*)self)->v2C(0);
    }
}

extern "C" void fn_1_F1EE8(char* self) {
    char buf[0x20];
    char* data = lbl_1_data_13D58;
    char* kart = (char*)fn_1_4EDD8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    ((Elem*)self)->v2C(1);
    sprintf(buf, data + 0x208, U8AT(kart, 0x28) != 0 ? data + 0x200 : data + 0x1FC,
            U8AT(kart, 0x29) != 0 ? data + 0x204 : data + 0x1FC,
            U8AT(kart, 0x2A) != 0 ? data + 0x210 : data + 0x1FC);
    fn_1_EDD8C(self, buf);
}

// 0: finished, 1: eliminated-style text, 2: other.
extern "C" s32 fn_1_F1FB0(void* who) {
    Iterator it;
    it = fn_1_4E498(lbl_1_bss_12C5C, 0x20, 0xFF);
    u8 type = it.type;
    u32 mask = it.mask;
    while (!Test(it.cur == fn_1_1B804(it.list))) {
        Item* item = it.cur.node->obj;
        if (item->type == 0x2F) {
            if (U8AT(lbl_1_bss_28B0, 0x1B0) != 0 || who == PAT(item->obj, 0x40)) {
                if (U8AT(item->obj, 0x44) != 0) {
                    return 0;
                }
                break;
            }
        }
        it.next(mask, type);
    }
    if (it.cur == fn_1_1B804(it.list)) {
        return 2;
    }
    return fn_1_E8C34(lbl_1_bss_3AEC0, who) & 0xFF ? 1 : 2;
}

#pragma dont_inline on
extern "C" void fn_1_F2160(char* self) {
    Item* kart = (Item*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart != 0) {
        switch (fn_1_F1FB0(PAT(kart->obj, 0x24))) {
        case 1:
            fn_1_EDD8C(self, lbl_1_data_13F6C);
            ((Elem*)self)->v2C(1);
            break;
        case 0:
            ((Elem*)self)->v2C(0);
            break;
        case 2:
            fn_1_EDD8C(self, lbl_1_data_13F70);
            ((Elem*)self)->v2C(1);
            break;
        }
    }
}

#pragma dont_inline reset

extern "C" void fn_1_F2244(char* self) {
    char* data = lbl_1_data_13D58;
    ((Elem*)self)->v0C(data + 0x21C, data + 0x224);
    void* str = fn_1_9F9C(data + 0x230, data + 0x23C);
    fn_1_EDD8C(self, str);
    f32 w = fn_80147CD8(fn_1_F765C(data + 0x224), str);
    switch (S32AT(lbl_1_bss_28B0, 0x4C)) {
    case 1:
    case 2: {
        Vec3 pos = *(Vec3*)(self + 0x30);
        pos.x = lbl_1_rodata_15A8C * ((f32)S32AT(lbl_1_bss_4604, 0x34) - w);
        fn_1_ED0E8(self, &pos);
        break;
    }
    case 3:
    case 4: {
        Vec3 pos = *(Vec3*)(self + 0x30);
        s32 width = S32AT(lbl_1_bss_4604, 0x34);
        pos.x = lbl_1_rodata_15A8C * ((f32)width - w);
        if (S32AT(self, 0x1C) > 2) {
            pos.x = lbl_1_rodata_15A8C * (f32)width + pos.x;
        }
        fn_1_ED0E8(self, &pos);
        break;
    }
    }
    ((Elem*)self)->v2C(0);
    S32AT(self, 0xA8) = 0;
    S32AT(self, 0xAC) = 0xC8;
    S32AT(self, 0xB0) = 0x32;
    S32AT(self, 0xB4) = S32AT(*(char**)lbl_1_bss_3ECE4, 0x124);
    U8AT(self, 0xB8) = 0;
}

// Blinks the element while the kart has one of the flags 0x40/0x1000/0x2000/0x4000.
extern "C" void fn_1_F243C(char* self) {
    Item* kart = (Item*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart != 0) {
        u32 flags = U32AT(PAT(kart->obj, 0x88), 4);
        if (flags & (0x40 | 0x1000 | 0x2000 | 0x4000)) {
            s32 ms = S32AT(PAT(lbl_1_bss_84C0, 4), 8);
            S32AT(self, 0xA8) += ms;
            S32AT(self, 0xBC) -= ms;
            if (S32AT(self, 0xA8) > 1000) {
                if (U32AT(PAT(kart->obj, 0x88), 4) & 0x40) {
                    f32 t = (f32)S32AT(self, 0xA8) / (f32)S32AT(self, 0xB4);
                    s32 period = (s32)(t * (f32)(S32AT(self, 0xB0) - S32AT(self, 0xAC)) +
                                       (f32)S32AT(self, 0xAC));
                    if (S32AT(self, 0xBC) <= 0) {
                        U8AT(self, 0xB8) = !U8AT(self, 0xB8);
                        S32AT(self, 0xBC) = period;
                    }
                } else if (S32AT(self, 0xBC) <= 0) {
                    U8AT(self, 0xB8) = !U8AT(self, 0xB8);
                    S32AT(self, 0xBC) = S32AT(self, 0xAC);
                }
            }
        } else {
            S32AT(self, 0xA8) = 0;
            U8AT(self, 0xB8) = 0;
            S32AT(self, 0xBC) = 0;
        }
    }
    ((Elem*)self)->v2C(U8AT(self, 0xB8));
}
