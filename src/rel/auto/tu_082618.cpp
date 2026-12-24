// main_rel unit .text 0x82618-0x83138 (game progression and unlocks)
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

extern void* lbl_1_bss_8904;
extern s32 lbl_1_bss_4604;
extern void* lbl_1_bss_1ED2C;
extern u8 lbl_1_data_EA78[];
extern f32 lbl_1_rodata_14A88;

extern "C" {
char* strchr(const char* s, int c);
int strcmp(const char* a, const char* b);
unsigned long strlen(const char* s);
int sprintf(char* dst, const char* fmt, ...);
void fn_1_121C4(s32 obj);
void fn_1_13A3B0(char* dst, const char* src, int max, int n);
void fn_1_27180(void* a, ...);
void fn_1_4B730(void* msg, void* str);
void fn_1_4BE4C(void* a, void* b, s32 c);
void* fn_1_9F9C(void* a, void* b);
s32 fn_1_AE560(void* name);
u8 fn_1_84E98(void* obj, s32 idx, s32 j);
u8 fn_1_84E04(void* obj, s32 idx, s32 j, void* progress);
s32 fn_1_84288(void* obj, s32 a, s32 b);
u8 fn_1_8468C(void* obj, s32 a, s32 kind);
s32 fn_1_846CC(void* obj, s32 kind);
u8 fn_1_85D18(void* a, char* s, s32 b);
s32 fn_1_84B38(void* a, s32 b, void** out1, u32* out2);
s32 fn_1_859E0(void* a, s32 b, void** out1, u32* out2);
s32 fn_1_8605C(void* a, s32 b, void** out1, u32* out2);
s32 fn_1_86840(void* a, s32 b, void** out1, u32* out2);
s32 fn_1_84B84(void* a, s32 b, void** out1, u32* out2);
s32 fn_1_85A40(void* a, s32 b, void** out1, u32* out2);
s32 fn_1_86088(void* a, s32 b, void** out1, u32* out2);
s32 fn_1_8686C(void* a, s32 b, void** out1, u32* out2);
s32 fn_1_82DF4(void* self);
}

// Moves every listed (mask 4) object to the place fn_1_81B74 returns.
static inline void PlaceAll(void* self) {
    f32 pos[4];
    f32 rot[8];
    Iterator it;
    u32 mask;
    u8 type;

    fn_1_81B74(self, 0, pos, rot);
    FIELD(s32, self, 0x18C) = -1;
    FIELD(s32, self, 0x190) = -1;
    FIELD(s32, self, 0x60) = -1;
    FIELD(u8, self, 0x64) = 1;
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

extern "C" void fn_1_82618(void* self, s32 idx) {
    u8* entry;
    s32 id;
    s32 j;

    FIELD(u8, self, 0x182) = 0;
    FIELD(u8, self, 0x183) = 0;
    entry = FIELD(u8*, FIELD(void*, self, 0x34), 0x8) + idx * 0x2C;
    if (FIELD(u8, entry, 0xC) != 0) {
        // record passed to fn_1_27180: word i is sp+8+4*i, the byte store is at sp+0x38
        s32 rec[17];
        u8* bytes = (u8*)rec;
        s32 i;

        FIELD(u8, self, 0x181) = 0;
        for (i = 0; i < 17; i++) {
            rec[i] = 0;
        }
        rec[1] = FIELD(s32, self, 0xAC);
        rec[6] = 0xA;
        rec[7] = 0xA;
        rec[8] = 0xA;
        bytes[0x30] = 1;
        rec[13] = -1;
        fn_1_27180(lbl_1_bss_8904, FIELD(s32, self, 0xAC), rec, 1, 0xA, 0);
        fn_1_121C4(lbl_1_bss_4604);
        return;
    }
    id = fn_1_AE560(FIELD(void*, entry, 0x8));
    for (j = 0; j <= 6; j++) {
        if (!fn_1_84E98(FIELD(void*, self, 0xC), idx, j)) {
            continue;
        }
        if (j == 1) {
            s32 t = fn_1_84288(FIELD(void*, self, 0x4), id, j);
            u8 done = 0;
            if (t != 0) {
                done = fn_1_8468C(FIELD(void*, self, 0x8), id, t);
            }
            if (done) {
                continue;
            }
        }
        if (j == 1 || (u32)(j - 3) <= 2 || id == 0x14) {
            FIELD(s32, self, 0x18C) = j;
            FIELD(s32, self, 0x190) = idx;
            FIELD(u8, self, 0x195) = 0;
            return;
        }
        FIELD(s32, self, 0x60) = idx;
        FIELD(u8, self, 0x64) = 0;
        return;
    }
}

// Walks a ';'-separated name list until the terminator name or an empty one.
static inline void ScanList(void* self, const char* list) {
    char buf[0x40];
    const char* p = list;

    while (p != 0) {
        char* semi = strchr(p, ';');
        if (semi != 0) {
            s32 n = semi - p;
            fn_1_13A3B0(buf, p, 0x40, n);
            if (n < 0x40) {
                buf[n] = 0;
            }
            p = semi + 1;
        } else {
            fn_1_13A3B0(buf, p, 0x40, strlen(p));
            p = 0;
        }
        if (strcmp(buf, (const char*)(lbl_1_data_EA78 + 0xE4)) == 0) {
            break;
        }
        if (buf[0] == 0) {
            break;
        }
        fn_1_85D18(FIELD(void*, self, 0x18), buf, 0);
    }
}

extern "C" void fn_1_827A8(void* self, s32 sel) {
    s32 count;
    s32 k;

    FIELD(s32, self, 0x18C) = sel;
    FIELD(s32, self, 0x190) = FIELD(s32, self, 0x60);
    FIELD(u8, self, 0x195) = 0;

    if (sel == -1) {
        FIELD(u8, self, 0x195) = 0;
        FIELD(u8, self, 0x194) = 0;
        FIELD(s32, self, 0xA8) = FIELD(s32, self, 0x190);
        PlaceAll(self);
        return;
    }

    count = 0;
    for (k = 0; k <= 6; k++) {
        if (!fn_1_84E98(FIELD(void*, self, 0xC), FIELD(s32, self, 0x190), k)) {
            continue;
        }
        if (k == 1) {
            continue;
        }
        if (count++ != FIELD(s32, self, 0x18C)) {
            continue;
        }
        FIELD(s32, self, 0x18C) = k;
        if (k == 5) {
            continue;
        }
        if (k == 6) {
            ScanList(self, (const char*)(lbl_1_data_EA78 + 0x388));
        } else if (k == 2) {
            ScanList(self, (const char*)(lbl_1_data_EA78 + 0x398));
        } else {
            return;
        }
    }
}

extern "C" s32 fn_1_82B54(void) {
    u8* base = lbl_1_data_EA78;
    void* self = lbl_1_bss_1ED2C;
    u8* arr[8];
    char buf[0x20];
    s32 count;
    s32 k;
    s32 i;

    if (FIELD(s32, self, 0x60) == -1 || FIELD(u8, self, 0x64) != 0) {
        return 0;
    }
    count = 0;
    for (k = 0; k <= 6; k++) {
        if (!fn_1_84E98(FIELD(void*, self, 0xC), FIELD(s32, self, 0x60), k)) {
            continue;
        }
        if (!fn_1_84E04(FIELD(void*, self, 0xC), FIELD(s32, self, 0x60), k, FIELD(void*, self, 0x8))) {
            break;
        }
        switch (k) {
        case 2:
            arr[count++] = base + 0x3A8;
            break;
        case 3:
            arr[count++] = base + 0x3B8;
            break;
        case 4:
            arr[count++] = base + 0x3C8;
            break;
        case 5:
            arr[count++] = base + 0x3D8;
            break;
        case 6:
            arr[count++] = base + 0x3EC;
            break;
        }
    }
    FIELD(u8, self, 0x64) = 1;
    fn_1_4BE4C(base + 0x3FC, base + 0x40C, count);
    for (i = 0; i < count; i++) {
        sprintf(buf, (const char*)(base + 0x420), i + 1);
        fn_1_4B730(buf, fn_1_9F9C(base + 0x42C, arr[i]));
    }
    return 1;
}

// sel 0 is the self+0x68 block, 1..6 forward the out-pointers to the components
extern "C" s32 fn_1_82D04(void* self, u32 sel, void** out1, u32* out2) {
    switch (sel) {
    case 0:
        FIELD(u8, self, 0xB3) = fn_1_82DF4(self);
        *out1 = (u8*)self + 0x68;
        *out2 = 0x50;
        return 1;
    case 1:
        return fn_1_84B38(FIELD(void*, self, 0x8), 0, out1, out2);
    case 2:
        return fn_1_84B38(FIELD(void*, self, 0x8), 1, out1, out2);
    case 3:
        return fn_1_859E0(FIELD(void*, self, 0x10), 0, out1, out2);
    case 4:
        return fn_1_859E0(FIELD(void*, self, 0x10), 1, out1, out2);
    case 5:
        return fn_1_8605C(FIELD(void*, self, 0x18), 1, out1, out2);
    case 6:
        return fn_1_86840(FIELD(void*, self, 0x14), 1, out1, out2);
    case 7:
        *out2 = 0;
        *out1 = 0;
        return 0;
    default:
        return 0;
    }
}

// Weighted sum of the fn_1_846CC counters (each term rounded), plus a bonus.
extern "C" s32 fn_1_82DF4(void* self) {
    s32 n1 = fn_1_846CC(FIELD(void*, self, 0x8), 1);
    s32 n2 = fn_1_846CC(FIELD(void*, self, 0x8), 2);
    s32 a = fn_1_846CC(FIELD(void*, self, 0x8), 8);
    s32 b = fn_1_846CC(FIELD(void*, self, 0x8), 6);
    s32 c = fn_1_846CC(FIELD(void*, self, 0x8), 7);
    s32 d = fn_1_846CC(FIELD(void*, self, 0x8), 9);
    s32 g1 = b + (a + c + d);
    s32 g2;
    s32 g3;
    s32 full;
    s32 bonus;

    a = fn_1_846CC(FIELD(void*, self, 0x8), 0xD);
    b = fn_1_846CC(FIELD(void*, self, 0x8), 0xB);
    c = fn_1_846CC(FIELD(void*, self, 0x8), 0xC);
    d = fn_1_846CC(FIELD(void*, self, 0x8), 0xE);
    g2 = b + (a + c + d);
    b = fn_1_846CC(FIELD(void*, self, 0x8), 4);
    c = fn_1_846CC(FIELD(void*, self, 0x8), 3);
    d = fn_1_846CC(FIELD(void*, self, 0x8), 5);
    g3 = c + (b + d);
    c = fn_1_846CC(FIELD(void*, self, 0x8), 5);
    d = fn_1_846CC(FIELD(void*, self, 0x8), 4);
    full = (d + c) == 13;
    bonus = FIELD(u8, self, 0xB5) ? FIELD(s32, self, 0x1F4) : 0;

    return (s32)(FIELD(f32, self, 0x1DC) * (f32)n1 + lbl_1_rodata_14A88) +
           (s32)(FIELD(f32, self, 0x1E0) * (f32)n2 + lbl_1_rodata_14A88) +
           (s32)(FIELD(f32, self, 0x1E4) * (f32)g1 + lbl_1_rodata_14A88) +
           (s32)(FIELD(f32, self, 0x1E8) * (f32)g3 + lbl_1_rodata_14A88) +
           (s32)(FIELD(f32, self, 0x1EC) * (f32)full + lbl_1_rodata_14A88) +
           (s32)(FIELD(f32, self, 0x1F0) * (f32)g2 + lbl_1_rodata_14A88) + bonus;
}

extern "C" s32 fn_1_8306C(void* self, u32 sel, void** out1, u32* out2) {
    switch (sel) {
    case 0:
        *out1 = (u8*)self + 0xB8;
        *out2 = 0x50;
        return 1;
    case 1:
        return fn_1_84B84(FIELD(void*, self, 0x8), 0, out1, out2);
    case 2:
        return fn_1_84B84(FIELD(void*, self, 0x8), 1, out1, out2);
    case 3:
        return fn_1_85A40(FIELD(void*, self, 0x10), 0, out1, out2);
    case 4:
        return fn_1_85A40(FIELD(void*, self, 0x10), 1, out1, out2);
    case 5:
        return fn_1_86088(FIELD(void*, self, 0x18), 1, out1, out2);
    case 6:
        return fn_1_8686C(FIELD(void*, self, 0x14), 1, out1, out2);
    case 7:
        *out2 = 0;
        *out1 = 0;
        return 0;
    default:
        return 0;
    }
}
