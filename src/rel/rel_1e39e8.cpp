// REL unit .text 0x1E39E8..0x1E4194: channel/slot management for the
// alpha-interpolator family (rel_1e172c/rel_1e1a90): list28/list2C
// membership swaps, the four-slot pair table indexed by the Obj8 flag
// bytes at +0xC/+0xD/+0xF, bounds recomputation over list28, and the
// fn_8014F1B4 notifications. Call arguments were verified against the
// retail disassembly (the m2c draft drops several first arguments and
// the cntlzw/subfic boolean index idioms). Type and member names are
// placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
};

struct Pair {
    u32 w0;           // +0x00
    u32 w1;           // +0x04
};

struct SubC {
    u8 pad00[0x58];
    Pair* arr58;      // +0x58
    Pair pair5C;      // +0x5C
};

struct Obj8 {
    u8 pad00[0xC];
    u8 byteC;         // +0x0C
    u8 byteD;         // +0x0D
    u8 pad0E;
    u8 byteF;         // +0x0F
    f32 f10;          // +0x10
    f32 f14;          // +0x14
    f32 f18;          // +0x18
    f32 f1C;          // +0x1C
    f32 f20;          // +0x20
    f32 f24;          // +0x24
};

struct Item {
    u8 pad00[8];
    Obj8* f8;         // +0x08
    SubC* fC;         // +0x0C
    void* f10;        // +0x10
};

struct Holder28 {
    u8 pad00[0x20];
    void* f20;        // +0x20 (list for fn_8005B9F8/fn_8005BC74)
};

struct Self39 {
    u8 pad00[8];
    Obj8* f8;         // +0x08
    SubC* fC;         // +0x0C
    f32 f10;          // +0x10
    f32 f14;          // +0x14
    f32 f18;          // +0x18
    u8 pad1C[0x28 - 0x1C];
    Holder28* f28;    // +0x28
    Rt* f2C;          // +0x2C
    u8 pad30[0x58 - 0x30];
    Pair* f58;        // +0x58
    Pair pair5C;      // +0x5C
};

struct Glob730 {
    u8 pad00[0x54];
    void* f54;        // +0x54
};

struct Float4 {
    f32 x, y, z, w;
};

struct Vt50 {
    u8 pad00[0x50];
    Float4* (*slot50)(void* self, void* arg); // +0x50
};

struct Vt54 {
    u8 pad00[0x54];
    void (*slot54)(void* self, void* arg);    // +0x54
};

struct Vt136 {
    u8 pad00[0x1C];
    void* (*slot1C)(void* self, s32 n);       // +0x1C
    u8 pad20[0x2C - 0x20];
    void (*slot2C)(void* self, void* arg);    // +0x2C
};

struct IgResult {
    u32 value;
    IgResult() {}
    IgResult(const IgResult& other) : value(other.value) {}
};

struct Event53 {
    s32 a;            // +0x00
    s32 b;            // +0x04
    u32 c;            // +0x08
};

extern "C" {
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
void fn_8005B9F8(void* list, void* item);
IgResult fn_8005BC74(void* list, void* value, s32 start);
void fn_80058A2C();
void fn_80058A30();
void* fn_1_136A10(void* a, s32 b);
void fn_1_1E423C(void* a, void* pair, u32 w0);
void fn_80112E94(void* a, void* b);
void fn_8011302C(Rt** out, void* a, s32 b);
void fn_80144B58(f32* out, void* item);
void fn_80144BA8(void* item, void* out);
void fn_8014F1B4(void* obj, void* ev, s32 a, s32 b, void* data);
extern Glob730* lbl_1_bss_730;
extern void* lbl_1_bss_558F0;
extern void* lbl_80242710;
extern u32 lbl_80242718;
extern u32 lbl_8024271C;
extern u32 lbl_80242724;
extern u32 lbl_80242728;
extern u32 lbl_80242864;
extern float lbl_80239B10[];
extern float lbl_1_rodata_17360;
}

extern "C" void fn_1_1E4080(Self39* arg0);
extern "C" void fn_1_1E412C(Self39* arg0);
extern "C" void fn_1_1E3E94(Self39* arg0);

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline s32 chanIdx(u8 a, u8 b) {
    return (b == 0) + (a == 0) * 2;
}

static inline Pair* chanDest(SubC* sub, u8 byteC, u8 byteD, u8 byteF) {
    if (byteC != 0) {
        return sub->arr58 + chanIdx(byteD, byteF);
    }
    return &sub->pair5C;
}

extern "C" void fn_1_1E39E8(Self39* arg0, Rt* arg1) {
    Holder28* holder = arg0->f28;
    if (holder != 0) {
        if (arg0->f2C != 0)
            fn_8005BC74(holder->f20, arg0->f2C, 0);
        if (arg1 != 0)
            fn_8005B9F8(holder->f20, arg1);
        if (arg1 != 0)
            arg1->rc = arg1->rc + 1;
        releaseRef(arg0->f2C);
        arg0->f2C = arg1;
    }
}

extern "C" void fn_1_1E3A9C(Self39* arg0, u8 arg1, u8 arg2, u8 arg3, Pair* arg4) {
    if (arg3 == 0) {
        Pair* dest = arg0->f58 + chanIdx(arg1, arg2);
        dest->w0 = arg4->w0;
        dest->w1 = arg4->w1;
        return;
    }
    arg0->pair5C.w0 = arg4->w0;
    arg0->pair5C.w1 = arg4->w1;
}

extern "C" void fn_1_1E3B00(Self39* arg0) {
    fn_80058A2C();
    void* obj = fn_1_136A10(lbl_1_bss_730->f54, 1);
    arg0->f58 = (Pair*)((Vt136*)*(void***)obj)->slot1C(obj, 0x20);
}

extern "C" void fn_1_1E3B5C(Self39* arg0) {
    fn_80058A30();
    void* obj = fn_1_136A10(lbl_1_bss_730->f54, 1);
    ((Vt136*)*(void***)obj)->slot2C(obj, arg0->f58);
    arg0->f58 = 0;
}

extern "C" void fn_1_1E3BBC(Self39* arg0, Obj8* arg1) {
    SubC* sub = arg0->fC;
    Pair* dest;
    if (arg1->byteC != 0) {
        dest = sub->arr58 + chanIdx(arg1->byteD, arg1->byteF);
    } else {
        dest = &sub->pair5C;
    }
    Pair pair = *dest;
    fn_1_1E423C(arg0->f8, &pair, pair.w0);
}

extern "C" void fn_1_1E3C4C(Self39* arg0, Obj8* arg1) {
    u32 id = *(u32*)((char*)arg1 + 8);
    if (id == lbl_8024271C || id == lbl_80242724 || id == lbl_80242864 || id == lbl_80242718) {
        fn_1_1E4080(arg0);
    } else if (id == lbl_80242728) {
        fn_1_1E412C(arg0);
    }
    List* list2C = (List*)arg0->f2C;
    for (int i = 0; i < list2C->count; i++) {
        Obj8* node = 0;
        if (arg0->f8 && fn_8005A5AC(arg0->f8, lbl_80242710) != 0)
            node = arg0->f8;
        Item* item = (Item*)list2C->items[i];
        SubC* sub = item->fC;
        Pair* dest = chanDest(sub, node->byteC, node->byteD, node->byteF);
        Pair pair = *dest;
        fn_1_1E423C(item->f8, &pair, pair.w0);
    }
}

extern "C" void fn_1_1E3DB0(Self39* arg0, void* arg1) {
    if (fn_8005A5AC(arg1, lbl_1_bss_558F0) != 0) {
        fn_8005B9F8(arg0->f2C, arg1);
        return;
    }
    fn_8005B9F8(arg0->f28, arg1);
}

extern "C" void fn_1_1E3E1C(Self39* arg0) {
    List* list = (List*)arg0->f28;
    s32 n = list->count;
    for (int i = 0; i < n; i++) {
        Item* item = (Item*)list->items[i];
        fn_80112E94(arg0->fC, item->f10);
    }
    fn_1_1E4080(arg0);
    fn_1_1E3E94(arg0);
}

extern "C" void fn_1_1E3E94(Self39* arg0) {
    f32 m0 = lbl_1_rodata_17360;
    f32 m1 = m0;
    f32 m2 = m0;
    List* list = (List*)arg0->f28;
    s32 n = list->count;
    for (int i = 0; i < n; i++) {
        f32 buf[3];
        fn_80144B58(buf, list->items[i]);
        if (m0 < buf[0])
            m0 = buf[0];
        if (m1 < buf[1])
            m1 = buf[1];
        if (m2 < buf[2])
            m2 = buf[2];
    }
    arg0->f10 = m0;
    arg0->f14 = m1;
    arg0->f18 = m2;
    Obj8* obj8 = arg0->f8;
    obj8->f10 = m0;
    obj8->f14 = m1;
    obj8->f18 = m2;
    Event53 ev;
    ev.a = 2;
    ev.b = 0;
    ev.c = lbl_80242728;
    fn_8014F1B4(obj8, &ev, 0, 2, obj8);
}

extern "C" void fn_1_1E3FAC(Self39* arg0) {
    List* list = (List*)arg0->f28;
    for (int i = list->count - 1; i >= 0; i--) {
        Rt* out = 0;
        fn_8011302C(&out, arg0->fC, i);
        releaseRef(out);
    }
    Obj8* obj8 = arg0->f8;
    obj8->f10 = lbl_80239B10[0];
    obj8->f14 = lbl_80239B10[1];
    obj8->f18 = lbl_80239B10[2];
    Event53 ev;
    ev.a = 2;
    ev.b = 0;
    ev.c = lbl_80242728;
    fn_8014F1B4(obj8, &ev, 0, 2, lbl_80239B10);
}

extern "C" void fn_1_1E4080(Self39* arg0) {
    List* list = (List*)arg0->f28;
    s32 n = list->count;
    for (int i = 0; i < n; i++) {
        Item* item = (Item*)list->items[i];
        SubC* sub = item->fC;
        Float4* res = ((Vt50*)*(void***)sub)->slot50(sub, arg0->f8);
        Obj8* obj8 = item->f8;
        obj8->f18 = res->x;
        obj8->f1C = res->y;
        obj8->f20 = res->z;
        obj8->f24 = res->w;
        ((Vt54*)*(void***)obj8)->slot54(obj8, obj8);
    }
}

extern "C" void fn_1_1E412C(Self39* arg0) {
    List* list = (List*)arg0->f28;
    s32 n = list->count;
    for (int i = 0; i < n; i++) {
        fn_80144BA8(list->items[i], &arg0->f8->f10);
    }
}
