// Only .text 0x184708..0x1848F4; the neighbours live in other units.
// REL unit .text 0x184068..0x186954: animation/time entry helpers
// over the containers at +0x20/+0x28/+0x30/+0x38/+0x48/+0x4C/+0x50/
// +0x58 (count at +8, capacity at +0xC or words at +0x10) and the
// global time pair at lbl_1_bss_49D50 / vec3 at lbl_1_bss_49DB8.
//   fn_1_184068 grows the +0x58 container to arg2+1 and finds-or-
//     assigns the slot for arg1's name (fn_8003D81C).
//   fn_1_18419C resolves an entry's +0x30 pair through the +0x50
//     holder, then scans +0x48 for the first class-matching entry
//     overwriting the running pair with its slot 0xF8 result.
//   fn_1_184314 advances arg1's time pair toward the slot 0x5C clock
//     (with the +0x50 entry's stored pair as a floor when arg2's
//     +0x160 flag is 1), then blends the +0x48 pair by arg2+0x5C.
//   fn_1_184708 applies matrix slots 0x80/0x78/0x74 with the entry's
//     float block at +0xEC..+0xB0 (or identity/scaled blocks).
//   fn_1_1848F4 recursively searches the +0x1C lists for an object
//     of arg1's class through the E9xxx accessors.
//   fn_1_184BC8 (the large update) maintains the +0x5C cached node,
//     the +0x170/+0x174 pair sums, the +0xB8..+0xC4 interpolation
//     state through fn_1_185C94, the +0x48 list rebuild, and the
//     lbl_1_bss_498B0 gated writes at +0x4AC/+0x4BC../+0x4C8../+0x4D0..
//   fn_1_185C80 decrements the count at (arg0+0xF0)+8.
//   fn_1_185C94 stores farg0 at +0xB0 and calls fn_1_184708.
//   fn_1_185CC0 appends an 8-byte entry (arg2, arg3) to the +0xF0 list.
//   fn_1_185D38 walks the +0x2C entries applying matrix transforms
//     bracketed by fn_800FD42C/fn_800FD4C4 around fn_1_184BC8.
//   fn_1_186050 selects/interpolates a keyframe vector (modes 0..3
//     through the lbl_1_bss_498B0 cached division pairs).
//   fn_1_186920/fn_1_18692C are container getters.
//
// EQUIVALENT: same calls and stores; GC/2.7 scheduling and the
// float-pair conversions (inline magic vs __cvt helpers) differ.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long s32;
typedef unsigned long uptr;
typedef long long s64;
typedef unsigned long long u64;
typedef void (*Slot8CFn)(void* self, void* arg);

extern "C" void fn_800590E4(void* p);
extern "C" void fn_800282F4(void* vec, s32 n, s32 elem);
extern "C" s32 fn_8003D81C(void* name, const char* str);
extern "C" u8 fn_8005A5AC(void* obj, void* klass);
extern "C" void fn_8005B9F8(void* cont, void* item);
extern "C" void fn_800A66FC(void* m);
extern "C" void fn_800A68D8(void* a, void* b);
extern "C" void fn_800A6EFC(void* matrix, float* out);
extern "C" void fn_800A70F4(void* a, void* b, float c, float d);
extern "C" void fn_8012DC70(void* item, void* items);
extern "C" void fn_1_185C94(void* arg0, float farg0);
extern "C" void fn_8012DC94(void* a, void* b);
extern "C" void fn_801173DC(void* obj, const void* a, float b);
extern "C" void* fn_80117ADC();
extern "C" s32 fn_801362B8(void* arg1, void* arg0);
extern "C" s32 fn_80132F74(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32* g, s32 h);
extern "C" s32 fn_801334C8(void* a, void* b, s32 c, s32 d, s32* e, s32 f);
extern "C" u64 __cvt_dbl_usll(double v);
extern "C" float __cvt_sll_flt(u32 hi, u32 lo);
extern "C" void fn_800AD840(void* a, void* b, void* c, float d);
extern "C" void fn_800AD9F4(void* a, void* b, void* c, void* d, void* e, float f);
extern "C" void fn_800F7BCC(void* a, void* b, s32 c, void* d, void* e);
extern "C" void fn_800FD42C(void* a, void* b, ...);
extern "C" void fn_800FD4C4(void* a);
extern "C" void* fn_1_E9180(void** sub);
extern "C" u32 fn_1_E9188(void** sub);
extern "C" s32 fn_1_E9190(void* sub);
extern "C" void* fn_1_E9350(void* sub, u32 index);
extern "C" void** fn_1_E9364();
extern "C" u32 fn_1_E9374(void* list);
extern "C" void* fn_1_E9428(void* sub, u32 index);
extern "C" s64 fn_1_18419C(void* arg0, s32 arg1);
extern "C" void fn_800EF6B8(void* obj, void* a, s32 b, s32 c, s32 d);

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

struct Sub {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 capacity;     // +0x0C
    void** items;     // +0x10
};

struct Pair64 {
    s32 hi;           // +0x00
    s32 lo;           // +0x04
};

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

static inline s64 pairGet(const void* base, s32 off) {
    return (s64)(*(s64*)((const char*)base + off));
}

static inline void pairSet(void* base, s32 off, s64 v) {
    *(s64*)((char*)base + off) = v;
}

extern Pair64 lbl_1_bss_49D50;
extern Vec3 lbl_1_bss_49DB8;
extern u32 lbl_801FC674;
extern void* lbl_802333A8;
struct G39590 { u8 pad00[8]; s32 f08; };
extern G39590* lbl_80239590;
extern void** lbl_8023F728;
extern void** lbl_802408D8;
extern void** lbl_80240950;
extern void** lbl_80242298;
extern float lbl_1_rodata_16FF0;
extern float lbl_1_rodata_17020;
extern float lbl_1_rodata_16FF4;
extern float lbl_1_rodata_17004;

struct Pool498B0 {
    u8 pad000[0x4A0];
    s32 f4A0;         // +0x4A0
    s32 f4A4;         // +0x4A4
    s32 f4A8;         // +0x4A8
    void* f4AC;       // +0x4AC
    s32 f4B0;         // +0x4B0
    s32 f4B4;         // +0x4B4
    u8 f4B8;          // +0x4B8
    u8 pad4B9[0x4BC - 0x4B9];
    float f4BC;       // +0x4BC
    s8 f4C0;          // +0x4C0
    u8 pad4C1[3];
    float f4C4;       // +0x4C4
    s8 f4C8;          // +0x4C8
    u8 pad4C9[3];
    float f4CC;       // +0x4CC
    s8 f4D0;          // +0x4D0
    u8 pad4D1[3];
    s32 f4D4;         // +0x4D4 (unused view)
    s32 f4D8;         // +0x4D8
    s32 f4DC;         // +0x4DC
    s8 f4E0;          // +0x4E0
    u8 pad4E1[3];
    s32 f4E4;         // +0x4E4 (unused view)
    s32 f4E8;         // +0x4E8
    u32 f4EC;         // +0x4EC
    s8 f4F0;          // +0x4F0
    u8 pad4F1[3];
    s32 f4F4;         // +0x4F4
    s32 f4F8;         // +0x4F8
    s32 f4FC;         // +0x4FC
};

extern Pool498B0 lbl_1_bss_498B0;
extern float lbl_1_data_1FFB4;
extern float lbl_1_data_1FFB8;
typedef void (*Slot1CFn)(void* self, void* a);

struct Table34 {
    u8 pad00[0x10];
    Sub* sub;         // +0x10
    u8 pad14[0x30 - 0x14];
    void* f30;        // +0x30
    u8 pad34[0x44 - 0x34];
    u32* indexWords;  // +0x44
};

struct PoolEntry {
    u8 pad00[8];
    s32 f08;          // +0x08
    u16 f0A;          // +0x0A
};

struct CurNode {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
    void* fallback;   // +0x14
    s32 curIndex;     // +0x18
};

static inline void* resolveCurNode(CurNode* node) {
    if (node->curIndex >= 0) {
        return node->items[node->curIndex];
    }
    if (node->count != 0) {
        return node->items[node->count - 1];
    }
    return node->fallback;
}

struct Obj068 {
    u8 pad00[0x54];
    Sub* cont54;      // +0x54
    Sub* cont58;      // +0x58
};

extern "C" s32 fn_1_184068(Obj068* obj, s32 arg1, s32 arg2);

struct Holder19C {
    u8 pad00[0x1C];
    Sub* list1C;      // +0x1C
};

struct Obj19C {
    u8 pad00[0x48];
    Sub* cont48;      // +0x48
    u8 pad4C[0x50 - 0x4C];
    Holder19C* holder50;  // +0x50
    u8 pad54[0x58 - 0x54];
    Sub* cont58;      // +0x58
};

typedef s32 (*SlotF8Fn)(void* self);

extern "C" s64 fn_1_18419C(void* objv, s32 arg1);

struct SearchEntry {
    u8 pad00[8];
    s32 f08;          // +0x08
    u8 pad0C[0x38 - 0x10];
    float f38;        // +0x38
    s32 f40;          // +0x40
    s32 f44;          // +0x44
};


extern "C" void fn_800EF004(void* obj);
extern void* lbl_8023E668;

struct NodeH {
    void** vt;
    u8 pad04[0x20 - 0x04];
    Sub* sub20;       // +0x20
};

struct Holder50 {
    u8 pad00[0x18];
    NodeH* node18;    // +0x18
    Sub* list1C;      // +0x1C
};

struct Arg314 {
    u8 pad00[0x20];
    s32 f20;          // +0x20
    u8 f24;           // +0x24 (flags byte; pair fields follow via casts)
    u8 pad25[0x28 - 0x25];
    s32 f28;          // +0x28
    u32 f2C;          // +0x2C
    s32 f30;          // +0x30
    u32 f34;          // +0x34
    s32 f38;          // +0x38
    s32 f3C;          // +0x3C
    s32 f40;          // +0x40
    s32 f44;          // +0x44
    s32 f48;          // +0x48
    s32 f4C;          // +0x4C
    s32 f50;          // +0x50
    s32 f54;          // +0x54
    s32 f58;          // +0x58
    float f5C;        // +0x5C
    u8 pad60[0x64 - 0x60];
    float v64[16];    // +0x64..+0xA3 (matrix block)
    u32 padA4;        // +0xA4
    s32 fA8;          // +0xA8
    u32 fAC;          // +0xAC
    float fB0;        // +0xB0
    u8 padB4[0xB8 - 0xB4];
    s32 fB8;          // +0xB8
    u32 fBC;          // +0xBC
    s32 fC0;          // +0xC0
    u32 fC4;          // +0xC4
    s32 fC8;          // +0xC8
    u8 padCC[0xD4 - 0xCC];
    float fD4;        // +0xD4 (read in fn_184BC8 via var_r27)
    float fD8;        // +0xD8
    float fDC;        // +0xDC
    u8 padE0[0xEC - 0xE0];
    float fEC;        // +0xEC
    float fF0;        // +0xF0
    float fF4;        // +0xF4
    u8 fF8;           // +0xF8
    u8 fF9;           // +0xF9
    u8 fFA;           // +0xFA
    u8 padFB[0x108 - 0xFB];
    u8 f108;          // +0x108
    u8 pad109[0x158 - 0x109];
    u8 f158;          // +0x158
    u8 f159;          // +0x159
    u8 pad15A[0x15C - 0x15A];
    s32 f15C;         // +0x15C
    s32 f160;         // +0x160
    u8 pad164[0x168 - 0x164];
    s32 f168;         // +0x168
    s32 f16C;         // +0x16C
    s32 f170;         // +0x170
    s32 f174;         // +0x174
    s32 f178;         // +0x178
};

typedef s64 (*Slot5CFn)(void* self);

struct Obj314 {
    u8 pad00[0x50];
    Holder50* holder50;  // +0x50
    u8 pad54[0x58 - 0x54];
    Sub* cont58;      // +0x58
};


extern "C" void fn_1_184314(void* arg0, void* arg1, Arg314* arg2);

struct Obj708 {
    u8 pad00[0x28];
    NodeH* node28;    // +0x28
    u8 pad2C[0x34 - 0x2C];
    u8 f34;           // +0x34
};

struct Arg708 {
    u8 pad00[0x54];
    s32 f54;          // +0x54
    u8 pad58[0xB0 - 0x58];
    float fB0;        // +0xB0
    u8 padB4[0xEC - 0xB4];
    float fEC;        // +0xEC
    float fF0;        // +0xF0
    float fF4;        // +0xF4
    u8 fF8;           // +0xF8
};

typedef void (*Slot80Fn)(void* self, float* vec, float a, float b);
typedef void (*Slot78Fn)(void* self, float* vec, float a, float b);
typedef void (*Slot74Fn)(void* self, float* vec, float a, float b);

extern "C" void fn_1_184708(Obj708* obj, Arg708* arg1) {
    if (obj->node28 != 0) {
        float scale = arg1->fB0;
        NodeH* node28 = obj->node28;
        void* entryObj = ((void**)node28->sub20->items)[arg1->f54];
        if (arg1->fF8 != 0) {
            if (obj->f34 != 0) {
                void* first = ((void**)node28->sub20->items)[0];
                float vecA[4];
                vecA[0] = arg1->fEC; vecA[1] = arg1->fF0; vecA[2] = arg1->fF4; vecA[3] = scale;
                ((Slot80Fn*)((void**)first)[0])[0x80 / 4](first, vecA, arg1->fF4, arg1->fF0);
                float vecB[4];
                vecB[0] = arg1->fEC; vecB[1] = arg1->fF0; vecB[2] = arg1->fF4; vecB[3] = scale;
                ((Slot78Fn*)((void**)first)[0])[0x78 / 4](first, vecB, arg1->fF4, arg1->fF0);
                return;
            }
            void* first = ((void**)node28->sub20->items)[0];
            float vec[4];
            vec[0] = arg1->fEC; vec[1] = arg1->fF0; vec[2] = arg1->fF4; vec[3] = scale;
            ((Slot74Fn*)((void**)first)[0])[0x74 / 4](first, vec, arg1->fF4, arg1->fF0);
            return;
        }
        if (obj->f34 != 0) {
            void* first = ((void**)node28->sub20->items)[0];
            float vecA[4];
            vecA[0] = lbl_1_rodata_16FF0; vecA[1] = lbl_1_rodata_16FF0; vecA[2] = lbl_1_rodata_16FF0; vecA[3] = scale;
            ((Slot80Fn*)((void**)first)[0])[0x80 / 4](first, vecA, lbl_1_rodata_16FF0, lbl_1_rodata_16FF0);
            float vecB[4];
            vecB[0] = scale; vecB[1] = lbl_1_rodata_16FF0; vecB[2] = lbl_1_rodata_16FF0; vecB[3] = lbl_1_rodata_16FF0;
            ((Slot78Fn*)((void**)first)[0])[0x78 / 4](first, vecB, lbl_1_rodata_16FF0, lbl_1_rodata_16FF0);
            return;
        }
        void* first = ((void**)node28->sub20->items)[0];
        float vec[4];
        vec[0] = lbl_1_rodata_16FF0; vec[1] = lbl_1_rodata_16FF0; vec[2] = lbl_1_rodata_16FF0; vec[3] = scale;
        ((Slot74Fn*)((void**)first)[0])[0x74 / 4](first, vec, lbl_1_rodata_16FF0, lbl_1_rodata_16FF0);
    }
}

struct Obj8F4 {
    u8 pad00[0x1C];
    Sub* cont1C;      // +0x1C
};

extern "C" void* fn_1_1848F4(void* arg0, void* arg1);

extern "C" void* fn_1_1848F4(void* arg0, void* arg1);

struct ObjBC8 {
    u8 pad00[0x1C];
    Sub* cont1C;      // +0x1C
    Sub* cont20;      // +0x20
    s32 f24;          // +0x24
    u8 pad28[0x38 - 0x28];
    void* f38;        // +0x38
    u8 f3C;           // +0x3C
    u8 pad3D[0x40 - 0x3D];
    Rt* f40;          // +0x40
    u8 pad44[0x48 - 0x44];
    Sub* cont48;      // +0x48
    Sub* cont4C;      // +0x4C
    Holder50* holder50;  // +0x50
    u8 pad54[4];      // +0x54
    Sub* cont58;      // +0x58
    Rt* f5C;          // +0x5C
};

struct NodeBC8 {
    u8 pad00[0x20];
    Sub* sub20;       // +0x20
    Rt* f20r;         // alias view via cast
};

extern "C" s32 fn_801362B8(void* arg1, void* arg0);
extern "C" void fn_8005B9F8(void* cont, void* item);

typedef void (*Slot74BC8Fn)(void* self, s64 lo, s64 hi);
typedef s64 (*Slot5CBC8Fn)(void* self);

extern "C" s32 fn_1_184BC8(ObjBC8* obj, void* arg1, Arg314* arg2);

struct ObjC80 {
    u8 pad00[0xF0];
    Sub* contF0;      // +0xF0
};

extern "C" void fn_1_185C80(ObjC80* arg0);

extern "C" void fn_1_185C94(void* arg0v, float farg0);

struct EntryCC0 {
    s32 f0;           // +0x00
    s32 f4;           // +0x04
};

extern "C" void fn_1_185CC0(ObjC80* arg0, s32 arg2, s32 arg3);

struct ObjD38 {
    u8 pad00[0x28];
    Rt* f28;          // +0x28 (unused view)
    u8 pad2C[0x3C - 0x2C];
    u8 f3C;           // +0x3C
    u8 pad3D[0x60 - 0x3D];
    u8 f60;           // +0x60
};

struct EntryD38 {
    u8 pad00[0x60];
    u8 f60;           // +0x60
    u8 pad61[0x64 - 0x61];
    float v64[16];    // +0x64
    u8 padA4[0xCC - 0xA4];
    void* fCC;        // +0xCC
    u8 padD0[0xE0 - 0xD0];
    s32 fE0;          // +0xE0
    s32 fE4;          // +0xE4
    u8 padE8[0x118 - 0xE8];
    float v118[16];   // +0x118
    u8 f158;          // +0x158
};

extern "C" s32 fn_1_184BC8(ObjBC8* obj, void* arg1, Arg314* arg2);
extern "C" void fn_800FD42C(void* a, void* b, ...);
extern "C" void fn_800FD4C4(void* a);
extern "C" void fn_800A6EFC(void* matrix, float* out);

struct ObjD38Full {
    u8 pad00[0x2C];
    Sub* cont2C;      // +0x2C
    u8 pad30[0x38 - 0x30];
    Sub* cont38;      // +0x38
    u8 f3C;           // +0x3C
    u8 pad3D[0x60 - 0x3D];
    u8 f60;           // +0x60
};

extern "C" s32 fn_1_185D38(ObjD38Full* arg0, void** arg1);

typedef void (*Slot9CFn)(void* self, s32 a);
typedef s32 (*SlotE4Fn)(void* self, void* a);
typedef s64 (*SlotF0Fn)(void* self);
typedef s64 (*SlotF8Fn3)(void* self, s32 a, void* b);
typedef void* (*Slot9C2Fn)(void* self, s32 a, void* b);

typedef s32 (*Slot90Fn)(void* self);

extern "C" s32 fn_1_186050(void* arg0, void* arg1, Vec3* arg2, s32 arg3, s32 arg4, s32 arg5, s32* arg6, s32 arg7);

struct Obj57BC {
    u8 pad00[8];
    Sub* cont8;       // +0x08
    u8 pad0C[0x38 - 0x0C];
    Sub* cont38;      // +0x38
    u8 pad3C[0x48 - 0x3C];
    u8 flags48;       // +0x48
};

extern "C" s32 fn_1_186920(Obj57BC* obj);

extern "C" void* fn_1_18692C(Obj57BC* obj, s32 arg1);
