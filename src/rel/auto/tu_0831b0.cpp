// main_rel unit .text 0x831B0-0x83628 (game progression and unlocks)
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores as retail;
// struct fields go through byte offsets because the struct is not typed yet.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define FIELD(T, p, off) (*(T*)((u8*)(p) + (off)))

struct Object {
    u8 pad00[8];
    u8 type;                // 0x08
    u8 pad09[0x2F];
    u32 flags;              // 0x38
    u8 pad3C[0x3C];
    void* unk78;            // 0x78
};

struct Node {
    Node* next;
    u32 pad04;
    Object* object;         // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);   // end of list

static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* list;
    NodeRef cur;
    ListIt() : list(0), cur(0) {}
};

struct Iterator : ListIt {
    u32 mask;               // 0x08
    u8 type;                // 0x0C

    Iterator() : mask(0xFFFFFFFF), type(0xFF) {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Object* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern void* lbl_1_bss_967C;

extern "C" {
Iterator fn_1_2D79C(void* manager, s32 a, s32 b);
s32 fn_1_81B74(void* self, s32 b, void* pos, void* rot);
void fn_1_8B334(void* a, void* b, void* c);
void fn_1_944E4(void* a, s32 b);
void fn_1_57984(void* obj, s32 a, s32 b);
}

extern u8 lbl_1_data_EA78[];
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_B834;

extern "C" {
char* strncpy(char* dst, const char* src, unsigned long n);
s32 fn_8003D81C(const void* a, const void* b);
void* fn_1_4C084(void* msg);
void* fn_1_2756C(void* obj, s32 idx, s32 k);
void fn_1_2CD50(void* manager, void* object, s32 kind);
void* fn_1_392DC(void* base, u32 index);
void* fn_1_39360(void* a, u32 i);
}

// Copies up to 0x10 bytes of src into self+0x98.
extern "C" void fn_1_831B0(void* self, const char* src) {
    strncpy((char*)self + 0x98, src, 0x10);
}

// Moves every listed (mask 4) object to the place fn_1_81B74 returns.
static inline void PlaceAll(void* self) {
    f32 pos[4];
    f32 rot[8];
    Iterator it;
    u32 mask;
    u8 type;

    fn_1_81B74(self, 0, pos, rot);
    it = fn_1_2D79C(lbl_1_bss_967C, 4, 0xFF);
    type = it.type;
    mask = it.mask;
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        Object* object = it.cur.node->object;
        fn_1_8B334(object->unk78, pos, rot);
        fn_1_944E4(object->unk78, 0);
        fn_1_57984(object, 0, -1);
        it.next(mask, type);
    }
}

static inline u8 IsName(const char* name, s32 off) {
    return fn_8003D81C(name, fn_1_4C084(lbl_1_data_EA78 + off)) == 0;
}

extern "C" void fn_1_831D8(void* self, const char* name, u8 all) {
    s32 kind;

    if (IsName(name, 0x478)) {
        FIELD(u8, self, 0x195) = 0;
        FIELD(u8, self, 0x194) = 0;
        FIELD(s32, self, 0xA8) = FIELD(s32, self, 0x190);
        FIELD(s32, self, 0x18C) = -1;
        if (FIELD(s32, self, 0x60) != -1) {
            FIELD(u8, self, 0x64) = 0;
            return;
        }
        PlaceAll(self);
        return;
    }
    if (IsName(name, 0x480)) {
        kind = 1;
    } else if (IsName(name, 0x488)) {
        kind = 2;
    } else if (IsName(name, 0x490)) {
        kind = 3;
    } else if (IsName(name, 0x498)) {
        kind = 4;
    } else if (IsName(name, 0x4A0)) {
        kind = 5;
    } else if (IsName(name, 0x4A8)) {
        kind = 6;
    } else {
        return;
    }

    FIELD(s32, lbl_1_bss_1ED2C, 0x60) = -1;
    FIELD(u8, lbl_1_bss_1ED2C, 0x64) = 1;
    strncpy((char*)self + 0x88, name, 0x10);
    if (all && FIELD(s32, lbl_1_bss_28B0, 0x60) != 3) {
        Iterator it;
        u32 mask;
        u8 type;

        it = fn_1_2D79C(lbl_1_bss_967C, 4, 0xFF);
        type = it.type;
        mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            fn_1_2CD50(lbl_1_bss_967C, it.cur.node->object, kind);
            it.next(mask, type);
        }
    } else {
        FIELD(u8, self, 0x195) = 1;
        FIELD(u8, self, 0x194) = 0;
    }
    if (FIELD(s32, lbl_1_bss_28B0, 0x60) != 3) {
        void* p;
        if (lbl_1_bss_8904 != 0) {
            FIELD(s32, fn_1_2756C(lbl_1_bss_8904, 0, 0), 0x14) = (u8)kind;
        }
        p = fn_1_392DC(lbl_1_bss_B834, 0);
        if (p != 0) {
            *(s32*)p = (u8)kind;
            *(s32*)fn_1_39360(lbl_1_bss_B834, 0) = (u8)kind;
        }
    }
}
