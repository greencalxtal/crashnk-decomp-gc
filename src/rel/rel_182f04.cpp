// Only .text 0x182F04..0x183270; the neighbours live in other units.
// REL unit .text 0x182448..0x18356C: scene-graph builders over the
// containers at +0x20/+0x28/+0x30/+0x4C (count at +8, items at +0x10)
// and bitmask containers (words at +0x10, bit count at +0x14):
//   fn_1_182448 walks the +0x20 containers clearing set bits through
//     slot 0x8C, walks +0x4C calling fn_8012DC70 on grandchildren,
//     stores arg2 at +0x34, and when arg1 is set runs the cleanup
//     walk fn_1_1820CC, replaces the +0x28 handle from
//     fn_1_17C8E8(ctx), and stores the igAttrSet string handle.
//   fn_1_1826C0/fn_1_183270 apply name-class actions ("igSwitch" /
//     "igActor" through fn_8003D81C) over a cast-checked object's lists.
//   fn_1_18296C picks the free slot via fn_1_182F04, creates default
//     objects (identity matrices / scaled) for empty entries, and
//     appends arg1 through fn_8005B9F8.
//   fn_1_182B94/fn_1_182BF0 wire an entry's sub-objects (+0x30/+0x2C
//     counted replaces, +0x20 creation through fn_800F041C with
//     fn_80053480 field registration, +0x34 list filling).
//   fn_1_182F04 allocates the first free bit slot, growing the
//     +0x20/+0x30 containers and initializing new entries.
//   fn_1_183430 casts the pooled instance from fn_80055FB0 to the
//     lbl_80240A60 class and returns it through the out-pointer.
//
// EQUIVALENT: same calls and stores; GC/2.7 scheduling and register
// choices differ in the walks.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" u8 fn_8005A5AC(void* obj, void* klass);
extern "C" void* fn_8005A8B4(void* obj);
extern "C" void fn_8005B9F8(void* cont, void* item);
extern "C" s32 fn_8003D81C(void* name, const char* str);
extern char lbl_1_data_1FF90[];
extern char lbl_1_data_1FF9C[];
extern char lbl_1_data_1FFA8[];
extern "C" void fn_800A66FC(void* m);
extern "C" void fn_8012DC70(void* item);
extern "C" void fn_1_1820CC(void* obj, s8 arg1);
extern "C" void fn_8012DDB4(void* obj, s32 index);
extern "C" void fn_8012DD04(void* obj, void* item);
extern "C" void fn_8011302C(void** out, void* obj, s32 index);
extern "C" void fn_80112E94(void* a, void* b);
extern "C" void* fn_80092D18();
extern "C" void* fn_8008ABC0();
extern "C" u32 fn_80046988(u32 size);
extern "C" u32 fn_8004679C();
extern "C" u32 fn_800468DC(u32 a, const char* name, u32* slot);
extern "C" void* fn_1_17C8E8(void* ctx);
extern "C" void* fn_1_17D50C();
extern "C" void fn_800FA0E8(void* self, s32 n);
extern "C" void fn_8005BAB8(void* cont, s32 n);
extern "C" void* fn_800F041C();
extern "C" void fn_800EE400(void* created, void* f10);
extern "C" void fn_8004B2E0(u32 n);
extern "C" void fn_80053480(void* out, void* field, void* obj, s32 a, void* b);
extern "C" void* fn_800F1C84();
extern "C" void* fn_80134B3C();
extern "C" s32 fn_8001E860(void* ctx, void* name, void** out);
extern "C" void fn_80055FB0(void** out, s32 val, void* ctx);

extern void* lbl_802329D0;
extern u32 lbl_802333A8;
extern void* lbl_802334E4;
extern void* lbl_8023E1C8;
extern void* lbl_8023E1D0;
extern void* lbl_8023E1D4;
extern void* lbl_8023E668;
extern void* lbl_80239380;
extern void* lbl_80239550;
extern void* lbl_802408D8;
extern void* lbl_80240A60;
extern void* lbl_802420A0;
extern float lbl_1_rodata_16FF0;
extern float lbl_1_rodata_16FF4;

struct Rt {
    void** vt;
    u32 rc;
};

static inline void rtAddref(Rt* p) {
    if (p != 0) {
        p->rc = p->rc + 1;
    }
}

static inline void rtRelease(Rt* p) {
    if (p != 0) {
        p->rc = p->rc - 1;
        if ((p->rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

struct BitCont {
    u8 pad00[8];
    s32 wordCount;    // +0x08
    u8 pad0C[4];
    u32* words;       // +0x10
    s32 bitCount;     // +0x14
};

struct Sub {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
};

struct Node448 {
    void** vt;        // +0x00
    u8 pad04[0x20 - 0x04];
    Sub* sub20;       // +0x20
    u8 pad24[4];      // +0x24
    s32 f28;          // +0x28
    BitCont* bits;    // +0x2C
};

struct Obj448 {
    u8 pad00[0x20];
    Sub* cont20;      // +0x20
    u8 pad24[4];      // +0x24
    Rt* handle28;     // +0x28
    u8 f34pad[0x34 - 0x2C];
    s8 f34;             // +0x34 (byte store in retail)
    u8 pad35[0x4C - 0x35];
    Sub* cont4C;      // +0x4C
    Obj448* child50;  // +0x50
    u8 pad54[0x5C - 0x54];
    s32 f5C;          // +0x5C
    u8 f60;           // +0x60 (byte store in retail)
    u8 pad61[3];
};

typedef void (*Slot8CFn)(void* self, void* arg);

extern "C" void fn_1_182448(Obj448* obj, u8 arg1, s8 arg2);

struct Obj6C0 {
    u8 pad00[0x1C];
    Sub* cont1C;      // +0x1C
    u8 pad20[0x24 - 0x20];
    void* name24;     // +0x24
};

extern "C" void fn_800EF004(void* obj);

extern "C" void fn_1_1826C0(Obj6C0* obj, Rt* arg1);

struct Out96C {
    u8 pad00[0x20];
    s32 f20;          // +0x20
    u8 pad24[0x54 - 0x24];
    s32 f54;          // +0x54
};

extern "C" s32 fn_1_182F04(void* obj);
extern "C" s32 fn_1_182B94(void* obj);
extern "C" void fn_1_184708(void* a, void* b);

typedef void (*Slot80Fn)(void* self, void* a, void* b);
typedef void (*Slot78Fn)(void* self, void* a, void* b);
typedef void (*Slot74Fn)(void* self, void* a, void* b, float c);

extern "C" s32 fn_1_18296C(Obj6C0* obj, Out96C* arg1);

struct ObjBF0 {
    u8 pad00[0x8];
    Rt* f08;          // +0x08
    Rt* f0C;          // +0x0C
    void* f10;        // +0x10
    Sub* cont14;      // +0x14
};

struct EntryBF0 {
    u8 pad00[8];
    s32 f08;          // +0x08
    Rt* f0C;          // +0x0C
    s32 f10;          // +0x10
};

typedef s32 (*Slot54Fn)(void* self);
typedef s32 (*Slot58Fn)(void* self, void* a);

extern "C" void fn_1_182BF0(ObjBF0* obj, EntryBF0* arg1);
extern "C" s32 fn_1_182B94(void* objv);

extern "C" void fn_1_182BF0(ObjBF0* obj, EntryBF0* arg1);

struct ObjF04 {
    void* vt;         // +0x00
    u8 pad04[0x20 - 0x04];
    Sub* cont20;      // +0x20
    u8 pad24[4];      // +0x24
    s32 f28;          // +0x28
    BitCont* bits;    // +0x2C
    Sub* cont30;      // +0x30
};

typedef void (*Slot90Fn)(void* self, void* item);

extern "C" void fn_1_183430(void** out, ObjF04* obj);

extern "C" s32 fn_1_182F04(void* objv) {
    ObjF04* obj = (ObjF04*)objv;
    BitCont* bits = obj->bits;
    s32 idx = 0;
    while (idx < bits->bitCount) {
        u32 word = *(u32*)((char*)bits->words + (((u32)idx >> 3) & 0x1FFFFFFC));
        if (((1 << (idx & 0x1F)) & word) == 0) {
            break;
        }
        idx++;
    }
    if (idx == bits->bitCount) {
        fn_800FA0E8(bits, idx + 1);
        fn_8005BAB8(obj->cont20, idx + 1);
        fn_8005BAB8(obj->cont30, idx + 1);
        Rt* sp14;
        fn_1_183430((void**)&sp14, obj);
        rtAddref(sp14);
        rtRelease(sp14);
        Sub* cont20 = obj->cont20;
        rtAddref(sp14);
        Rt* old20 = (Rt*)cont20->items[idx];
        rtRelease(old20);
        if (cont20->count != 0 && idx >= 0 && idx < cont20->count) {
            cont20->items[idx] = sp14;
        }
        fn_8005A8B4(obj);
        Rt* sp10 = (Rt*)fn_1_17D50C();
        fn_800A66FC((char*)sp10 + 8);
        Sub* cont30 = obj->cont30;
        rtAddref(sp10);
        Rt* old30 = (Rt*)cont30->items[idx];
        rtRelease(old30);
        if (cont30->count != 0 && idx >= 0 && idx < cont30->count) {
            cont30->items[idx] = sp10;
        }
        rtRelease(sp10);
        rtRelease(sp14);
    } else if (obj->cont30->count <= idx) {
        fn_8005BAB8(obj->cont30, idx + 1);
        fn_8005A8B4(obj);
        Rt* spC = (Rt*)fn_1_17D50C();
        fn_800A66FC((char*)spC + 8);
        Sub* cont30 = obj->cont30;
        rtAddref(spC);
        Rt* old30 = (Rt*)cont30->items[idx];
        rtRelease(old30);
        if (cont30->count != 0 && idx >= 0 && idx < cont30->count) {
            cont30->items[idx] = spC;
        }
        rtRelease(spC);
    }
    obj->f28 = idx;
    ((Slot90Fn*)obj->vt)[0x90 / 4](obj, obj->cont20->items[idx]);
    BitCont* b2 = obj->bits;
    u32 byteOff = ((u32)idx >> 3) & 0x1FFFFFFC;
    s32 wordIdx = (u32)idx >> 5;
    if (b2->wordCount != 0 && wordIdx >= 0 && wordIdx < b2->wordCount) {
        *(u32*)((char*)b2->words + byteOff) |= (1 << (idx & 0x1F));
    }
    return idx;
}

extern "C" void fn_1_183270(Obj6C0* obj, Rt* arg1);

typedef void (*Slot88Fn)(void* self, Rt* arg);

extern "C" void fn_1_183430(void** out, ObjF04* obj);
