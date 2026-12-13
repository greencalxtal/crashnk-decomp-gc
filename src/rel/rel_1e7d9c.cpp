// REL unit .text 0x1E7D9C..0x1E8588: the lbl_1_data_2A3B0/L56BA0
// gated forwards, the slot-BC/D8/2B0 mode setter, the tick and
// transfer entries, and the big fn_1_1E8188 initialization
// sequence. Verified against the retail disassembly. Type and
// member names are placeholders.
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
typedef signed short s16;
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

struct MidObj {
    u8 pad000[8];
    s16 f8;           // +0x08
    s16 fA;           // +0x0A
};

struct ListHolder {
    u8 pad000[0x10];
    List* f10;        // +0x10
    u8 pad14[0x1C - 0x14];
    void* (*cb1C)(void* a); // +0x1C (function pointer field)
    u8 pad20[0x30 - 0x20];
    void* f30;        // +0x30
    u8 pad34[0x3C - 0x34];
    s32 f3C;          // +0x3C (unused)
};

struct ItemsHolder {
    u8 pad000[0x10];
    void** items;     // +0x10
};

struct Holder34 {
    u8 pad000[0x10];
    ItemsHolder* f10; // +0x10
    u8 pad14[0x30 - 0x14];
    void* f30;        // +0x30
    u8 pad34[0x44 - 0x34];
    s32* f44;         // +0x44
};

struct SubObj {
    u8 pad000[0x1C];
    u8 byte1C;        // +0x1C
};

struct Self7D {
    u8 pad000[8];
    u8 byte8;         // +0x08
    u8 byte9;         // +0x09
    u8 byteA;         // +0x0A
    u8 pad0B[0x60 - 0x0B];
    s32 f60;          // +0x60
    s32 f64;          // +0x64
    u8 byte68;        // +0x68
    u8 pad69[3];
    SubObj* f6C;      // +0x6C
    SubObj* f70;      // +0x70
    void* f74;        // +0x74
    void* f78;        // +0x78
    void* f7C;        // +0x7C
    void* f80;        // +0x80
    void* f84;        // +0x84
    void* f88;        // +0x88
    void* f8C;        // +0x8C
    void* f90;        // +0x90
    void* f94;        // +0x94
    void* f98;        // +0x98
    void* f9C;        // +0x9C
    void* fA0;        // +0xA0
    void* slotsA4[4]; // +0xA4
};

struct Arg7FA8 {
    u8 pad000[0x34];
    Holder34* f34;    // +0x34
    u8 pad38[0x44 - 0x38];
    void* f44;        // +0x44
};

struct Vt54 {
    u8 pad000[0x54];
    void (*slot54)(void* self, void* a, s32 b); // +0x54
};

struct Vt58 {
    u8 pad000[0x54];
    void (*slot54)(void* self, void* a);      // +0x54

    void (*slot58)(void* self, s32 a);        // +0x58
    u8 pad5C[0x64 - 0x5C];
    void (*slot64)(void* self, s32 a);        // +0x64
    void (*slot68)(void* self, s32 a);        // +0x68
    void* (*slot6C)(void* self);              // +0x6C
    void (*slot70)(void* self);               // +0x70
    void (*slot74)(void* self, s32 a);        // +0x74
    void (*slot78)(void* self, s32 a);        // +0x78
    void (*slot7C)(void* self, s32 a);        // +0x7C
    void (*slot80)(void* self, s32 a);        // +0x80
};

struct Vt78A {
    u8 pad000[0x78];
    void (*slot78)(void* self, void* a, s32 b, s32 c); // +0x78
};

struct Vt74B {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a, s32 b, s32 c, s32 d); // +0x74
};

struct VtBC {
    u8 pad000[0xBC];
    s32 (*slotBC)(void* self);                // +0xBC
    u8 padC0[0xD8 - 0xC0];
    s32 (*slotD8)(void* self, s32 a);         // +0xD8
    u8 padDC[0x2B0 - 0xDC];
    void (*slot2B0)(void* self, s32 a);       // +0x2B0
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* item);
void fn_800282F4(void* self, s32 n, s32 sz);
void fn_800F7BCC(void* holder, void* list, s32 idx, void* items, void* item);
s32 fn_1_1E7A18();
void fn_1_1E732C(void* a);
void fn_1_1E77C4(void* a, void* b);
void fn_1_1E9438();
Rt* fn_800CC6E4(void* a);
Rt* fn_80097A64(void* a);
void fn_80097578(Rt* a, Rt* b, s32 c);
void fn_800A66FC(void* a);
void fn_8012B7F0(void* a, s32 b, s32 c);
void fn_8012B8F8(void* a);
void fn_800286D8(void* a, s32 b, s32 c, void* d);
void fn_1_1E8954(void* a, s32 b);
void* fn_1_1E79E8(void* a, s32 b);
extern s32 lbl_1_bss_56BA0;
extern s32 lbl_1_data_2A3B0[];
extern float lbl_1_rodata_17398;
extern float lbl_1_rodata_1739C;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

extern "C" void fn_1_1E7D9C(Self7D* arg0, void* arg1) {
    s32 idx = fn_1_1E7A18();
    f32 v;
    if (arg0->byte68 != 0)
        v = *(f32*)((char*)arg0 + idx * 4 + 0xC);
    else
        v = lbl_1_rodata_17398;
    if (v < lbl_1_rodata_1739C) {
        lbl_1_bss_56BA0 = 1;
        lbl_1_data_2A3B0[0] = 1;
        lbl_1_data_2A3B0[1] = 1;
        lbl_1_data_2A3B0[2] = 3;
        void* obj = arg0->f6C;
        ((Vt54*)*(void***)obj)->slot54(obj, arg1, 1);
    }
    arg0->f64 = arg0->f64 + 1;
}

extern "C" void fn_1_1E7E50(Self7D* arg0, void* arg1) {
    s32 v = 2;
    if (((VtBC*)*(void***)arg1)->slotD8(arg1, ((VtBC*)*(void***)arg1)->slotBC(arg1)) > 0)
        v = 2 | 4;
    ((VtBC*)*(void***)arg1)->slot2B0(arg1, v);
    arg0->byteA = 0;
    arg0->f60 = arg0->f60 + 1;
}

extern "C" void fn_1_1E7EEC(Self7D* arg0, void* arg1) {
    if (arg0->byte8 != 0) {
        s32 idx = fn_1_1E7A18();
        f32 v;
        if (arg0->byte68 != 0)
            v = *(f32*)((char*)arg0 + idx * 4 + 0xC);
        else
            v = lbl_1_rodata_17398;
        if (v < lbl_1_rodata_1739C) {
            lbl_1_data_2A3B0[0] = 1;
            lbl_1_bss_56BA0 = 0;
            lbl_1_data_2A3B0[1] = 2;
            lbl_1_data_2A3B0[2] = 3;
            void* obj = arg0->f6C;
            ((Vt54*)*(void***)obj)->slot54(obj, arg1, 1);
        }
    }
}

extern "C" void fn_1_1E7FA8(Self7D* arg0, Arg7FA8* arg1) {
    if (arg0->byte8 == 0)
        return;
    s32 idx = fn_1_1E7A18();
    void* saved3C = *(void**)((char*)arg1 + 0x3C);
    ((Vt58*)*(void***)arg1)->slot70(arg1);
    fn_8012B7F0(arg1->f44, 0, 0);
    Holder34* holder = arg1->f34;
    Rt* node = (Rt*)0;
    void* midObj = fn_1_1E79E8(arg0, idx);
    if (midObj != 0) {
        MidObj* mid = (MidObj*)midObj;
        s32 listIdx = mid->fA + holder->f44[mid->f8];
        List* list = (List*)holder->f10->items[listIdx];
        Rt* item = (Rt*)midObj;
        s32 cnt = list->count;
        if (cnt < list->cap) {
            list->count = cnt + 1;
        } else {
            fn_800282F4(list, cnt + 1, 4);
        }
        list->items[cnt] = item;
        fn_800F7BCC(holder, list, listIdx, list->items, item);
        node = item;
    }
    fn_1_1E77C4(arg0, arg1);
    if (midObj != 0) {
        MidObj* mid = (MidObj*)midObj;
        s32 listIdx = mid->fA + holder->f44[mid->f8];
        ListHolder* list2 = (ListHolder*)holder->f10->items[listIdx];
        void* (*cb)(void*) = list2->cb1C;
        if (cb != 0 && ((List*)list2)->items[((List*)list2)->count - 1] == node)
            cb(holder->f30);
        ((List*)list2)->count = ((List*)list2)->count - 1;
        fn_800F7BCC(holder, list2, listIdx, ((List*)list2)->items, node);
    }
    fn_8012B8F8(arg1->f44);
    void* obj = ((Vt58*)*(void***)arg1)->slot6C(arg1);
    void* spCval = arg0->fA0;
    fn_800286D8(*(void**)((char*)obj + 0xC), 0, 1, &spCval);
    ((Vt58*)*(void***)obj)->slot54(obj, saved3C);
    fn_1_1E9438();
}

extern "C" void fn_1_1E8188(Self7D* arg0) {
    fn_1_1E732C(arg0);
    Rt* spC = fn_800CC6E4(fn_8005A8B4(arg0));
    ((Vt58*)*(void***)spC)->slot64(spC, 0x140);
    ((Vt58*)*(void***)spC)->slot68(spC, 0xF0);
    Rt* sp8 = fn_80097A64(fn_8005A8B4(arg0));
    *(s32*)((char*)sp8 + 0x2C) = 3;
    ((Vt58*)*(void***)sp8)->slot78(sp8, 1);
    ((Vt58*)*(void***)sp8)->slot74(sp8, 1);
    ((Vt58*)*(void***)sp8)->slot7C(sp8, 0);
    ((Vt58*)*(void***)sp8)->slot80(sp8, 0);
    fn_80097578(sp8, spC, 0);
    void* a0obj = arg0->fA0;
    *(s32*)((char*)a0obj + 0x1C) = 0;
    *(s32*)((char*)a0obj + 0x20) = 0;
    *(s32*)((char*)a0obj + 0x24) = 0;
    *(s32*)((char*)a0obj + 0x28) = 0;
    keepRef(sp8);
    releaseRef(*(Rt**)((char*)a0obj + 0x18));
    *(Rt**)((char*)a0obj + 0x18) = sp8;
    *(s32*)((char*)a0obj + 0xC) = 1;
    *(s32*)((char*)a0obj + 0x2C) = 0x280;
    *(s32*)((char*)a0obj + 0x30) = 0x1E0;
    ((Vt78A*)*(void***)arg0->f7C)->slot78(arg0->f7C, sp8, 0x280, 1);
    ((Vt58*)*(void***)arg0->f7C)->slot58(arg0->f7C, 0);
    fn_800A66FC((char*)arg0->f74 + 0xC);
    fn_800A66FC((char*)arg0->f78 + 0xC);
    ((Vt58*)*(void***)arg0->f84)->slot74(arg0->f84, 0);
    ((Vt58*)*(void***)arg0->f80)->slot74(arg0->f80, 1);
    ((Vt58*)*(void***)arg0->f80)->slot58(arg0->f80, 0);
    ((Vt58*)*(void***)arg0->f90)->slot74(arg0->f90, 1);
    ((Vt58*)*(void***)arg0->f90)->slot78(arg0->f90, 0);
    ((Vt58*)*(void***)arg0->f8C)->slot74(arg0->f8C, 1);
    ((Vt58*)*(void***)arg0->f94)->slot78(arg0->f94, 0);
    ((Vt58*)*(void***)arg0->f88)->slot74(arg0->f88, 0);
    f32 floats[4];
    floats[0] = 1.0f;
    floats[1] = 1.0f;
    floats[2] = 1.0f;
    floats[3] = 1.0f;
    ((Vt58*)*(void***)arg0->f98)->slot74(arg0->f98, (s32)floats);
    ((Vt74B*)*(void***)arg0->f9C)->slot74(arg0->f9C, 1, 1, 1, 1);
    for (int i = 0; i < 4; i++) {
        void* slotObj = arg0->slotsA4[i];
        fn_1_1E8954(slotObj, 0);
        void* o = arg0->slotsA4[i];
        *(f32*)((char*)o + 0x4C) = 0.1f;
        *(f32*)((char*)o + 0x50) = 1.0f;
        *(f32*)((char*)o + 0x3C) = -1.0f;
        *(f32*)((char*)o + 0x40) = 1.0f;
        *(f32*)((char*)o + 0x44) = 1.0f;
        *(f32*)((char*)o + 0x48) = -1.0f;
    }
    lbl_1_data_2A3B0[0] = 1;
    lbl_1_bss_56BA0 = 0;
    lbl_1_data_2A3B0[1] = 2;
    lbl_1_data_2A3B0[2] = 3;
    arg0->f6C->byte1C = 0;
    arg0->f70->byte1C = 1;
    releaseRef(sp8);
    releaseRef(spC);
}
