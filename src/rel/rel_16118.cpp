// REL unit .text 0x16118..0x163A0 (Camera): constructor of the 0x2EC-byte
// "big jump" chase camera (vtable lbl_1_data_248C), built by fn_1_14298.
// The base classes need a constructor and a destructor for retail codegen; the
// vtables stay explicit pointers because their virtuals are not declared yet.
//
// Names are local placeholders: only offsets and call targets are from retail.

typedef float f32;
typedef int s32;
typedef unsigned char u8;

struct Vec3 {
    f32 x, y, z;
    void set(f32 ax, f32 ay, f32 az) { x = ax; y = ay; z = az; }
};

struct Matrix { f32 m[16]; };

struct Pooled {
    void* pool;             // 0x000
    Pooled(void* p) { pool = p; }
    ~Pooled() {}
};

struct CameraBase : Pooled {
    const void* vtable;     // 0x004
    s32 unk8;               // 0x008
    CameraBase(void* p);
};

struct BigJumpCamera : CameraBase {
    void* params;           // 0x00C
    u8 pad10[4];
    u8 unk14;               // 0x014
    Vec3 unk18;             // 0x018
    Vec3 pos;               // 0x024
    Vec3 unk30;             // 0x030
    Vec3 up;                // 0x03C
    Matrix mat;             // 0x048
    u8 unk88;               // 0x088
    Vec3 unk8C;             // 0x08C
    u8 unk98;               // 0x098
    f32 unk9C;              // 0x09C
    f32 unkA0;              // 0x0A0
    u8 unkA4;               // 0x0A4
    Vec3 history[10];       // 0x0A8
    s32 unk120;             // 0x120
    u8 unk124;              // 0x124
    f32 unk128;             // 0x128
    f32 unk12C;             // 0x12C
    f32 unk130;             // 0x130
    u8 unk134;              // 0x134
    u8 unk135;              // 0x135
    u8 unk136;              // 0x136
    f32 unk138;             // 0x138
    f32 unk13C;             // 0x13C
    u8 unk140;              // 0x140
    u8 pad141[7];
    u8 unk148;              // 0x148
    u8 unk149;              // 0x149
    s32 state;              // 0x14C
    f32 stateTime;          // 0x150
    u8 pad154[0xC];
    u8 unk160;              // 0x160
    f32 unk164;             // 0x164
    u8 unk168;              // 0x168
    f32 unk16C;             // 0x16C
    s32 enterCount;         // 0x170
    s32 exitCount;          // 0x174
    s32 splitCount;         // 0x178
    void* enter[40];        // 0x17C
    void* exit[40];         // 0x21C
    f32 unk2BC;             // 0x2BC
    u8 pad2C0[0x24];
    f32 unk2E4;             // 0x2E4
    f32 unk2E8;             // 0x2E8

    BigJumpCamera(void* pool);
};

struct Game { u8 pad[0x4C]; s32 players; };

extern "C" {
extern const void* lbl_1_data_23E8[];
extern const void* lbl_1_data_248C[];
f32 lbl_1_data_2418 = -1.0f;
s32 lbl_1_data_241C = 3;    // live cameras
extern const f32 lbl_1_rodata_13E28;    // 0.0f
extern const f32 lbl_1_rodata_13E2C;    // 1.0f
extern const f32 lbl_1_rodata_13E3C;    // 999.0f
extern const f32 lbl_1_rodata_13E4C;    // 0.2f
extern Matrix lbl_802399F0;
extern Game* lbl_1_bss_28B0;

void fn_800A6E3C(Matrix* dst, const Matrix* src);
void fn_80007024(void* array, void (*ctor)(), void (*dtor)(), s32 size, s32 n);
void fn_1_163A0();
s32 fn_1_17924(BigJumpCamera* self, const char* name, void** out, s32 max);
}

inline CameraBase::CameraBase(void* p) : Pooled(p) {
    vtable = lbl_1_data_23E8;
    unk8 = 0;
}

BigJumpCamera::BigJumpCamera(void* pool) : CameraBase(pool) {
    vtable = lbl_1_data_248C;
    params = 0;
    unk14 = 1;
    unk18.set(lbl_1_rodata_13E28, lbl_1_rodata_13E2C, lbl_1_rodata_13E28);
    pos.set(lbl_1_rodata_13E28, lbl_1_rodata_13E28, lbl_1_rodata_13E28);
    unk30.set(lbl_1_rodata_13E28, lbl_1_rodata_13E28, lbl_1_rodata_13E28);
    up.set(lbl_1_rodata_13E28, lbl_1_rodata_13E28, lbl_1_rodata_13E2C);
    Matrix identity;
    fn_800A6E3C(&identity, &lbl_802399F0);
    fn_800A6E3C(&mat, &identity);
    unk88 = 0;
    unk8C.set(lbl_1_rodata_13E28, lbl_1_rodata_13E28, lbl_1_rodata_13E28);
    unk98 = 0;
    unk9C = lbl_1_rodata_13E28;
    unkA0 = lbl_1_rodata_13E28;
    unkA4 = 0;
    fn_80007024(history, fn_1_163A0, 0, sizeof(Vec3), 10);
    unk120 = 0;
    unk124 = 0;
    unk128 = lbl_1_rodata_13E4C;
    unk12C = lbl_1_rodata_13E28;
    unk130 = lbl_1_rodata_13E28;
    unk134 = 0;
    unk135 = 0;
    unk136 = 0;
    unk138 = lbl_1_rodata_13E28;
    unk13C = lbl_1_rodata_13E28;
    unk140 = 0;
    unk148 = 0;
    unk149 = 0;
    state = 0;
    stateTime = lbl_1_rodata_13E28;
    unk160 = 0;
    unk164 = lbl_1_rodata_13E28;
    unk168 = 0;
    unk16C = lbl_1_rodata_13E3C;
    unk2BC = lbl_1_rodata_13E3C;
    unk2E4 = lbl_1_rodata_13E28;
    unk2E8 = lbl_1_rodata_13E28;
    for (s32 i = 0; i < 40; i++) {
        enter[i] = 0;
        exit[i] = 0;
    }
    enterCount = fn_1_17924(this, "bigjumpcameraenter", enter, 40);
    exitCount = fn_1_17924(this, "bigjumpcameraexit", exit, 40);
    if (lbl_1_bss_28B0->players == 2) {
        splitCount = fn_1_17924(this, "bigjumpcamera2playersplitenter",
                                 &enter[enterCount], 40 - enterCount);
        enterCount += splitCount;
        exitCount += fn_1_17924(this, "bigjumpcamera2playersplitexit",
                                 &exit[exitCount], 40 - exitCount);
    } else {
        splitCount = 0;
    }
    lbl_1_data_241C++;
}
