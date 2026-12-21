// Layout of the AI driver object used by REL units rel_64170 / rel_64730.
// Only the fields those units touch are named; the rest is padding. Offsets
// are verified from retail (see the unit headers).
#ifndef REL_DRV_64170_H
#define REL_DRV_64170_H

typedef float f32;
typedef unsigned char u8;
typedef unsigned int u32;

// Vector with a member-wise copy constructor: mwcc keeps the by-value copies
// as stack temporaries, as in retail.
struct DrvVec {
    f32 x, y, z;
    DrvVec() {}
    DrvVec(const DrvVec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    DrvVec& operator=(const DrvVec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// Pad input block (+0x5C of the driver): five axes, then eight flag bytes.
struct DrvPad {
    f32 f[5];
    u8 b[8];
    DrvPad() {}
    // Member-wise copy: retail copies with lfs/lbz, not word moves.
    DrvPad(const DrvPad& o) {
        f[0] = o.f[0];
        f[1] = o.f[1];
        f[2] = o.f[2];
        f[3] = o.f[3];
        f[4] = o.f[4];
        b[0] = o.b[0];
        b[1] = o.b[1];
        b[2] = o.b[2];
        b[3] = o.b[3];
        b[4] = o.b[4];
        b[5] = o.b[5];
        b[6] = o.b[6];
        b[7] = o.b[7];
    }
};

// Kart body (the physics object behind the kart's +0x2C holder).
struct DrvBody {
    u8 _00[0x10];
    DrvVec vel;      // 0x10
    u8 _1c[0x4];
    DrvVec up;       // 0x20
    u8 _2c[0x14];
    DrvVec dir;      // 0x40
    u8 _4c[0x14];
    f32 speed;       // 0x60
};

struct DrvHolder {
    DrvBody* body;
};

struct DrvKart {
    u8 _00[0x2C];
    DrvHolder* holder; // 0x2C
    u8 _30[0x108];
    f32 minAngle;      // 0x138
    u8 _13c[0x2A4];
    int state;         // 0x3E0
    u8 _3e4[0xAC];
    f32 bump;          // 0x490
};

struct DrvPath;

struct DrvP80 {
    u8 _00[8];
    int v; // 0x08
};

struct Drv {
    u8 _00[0x10];
    DrvVec pos;        // 0x10
    u8 _1c[0x40];
    DrvPad pad;        // 0x5C
    DrvKart* kart;     // 0x78
    u8 _7c[0x4];
    DrvP80* p80;       // 0x80
    u8 _84[0x4];
    void* p88;         // 0x88
    u8 _8c[0xE4];
    DrvPath* path;     // 0x170
    u8 _174[0x18];
    int node;          // 0x18C
    DrvVec nodePos;    // 0x190
    int node2;         // 0x19C
    DrvVec nextPos;    // 0x1A0
    f32 segLen2;       // 0x1AC
    DrvVec nrm;        // 0x1B0
    u8 plane[0x20];    // 0x1BC
    f32 pathT;         // 0x1DC
    f32 lookLen;       // 0x1E0
    f32 lookRad2;      // 0x1E4
    DrvVec look;       // 0x1E8
    u8 _1f4[0x4];
    f32 f1F8;          // 0x1F8
    f32 angle;         // 0x1FC
    f32 throttle;      // 0x200
    u8 b204;           // 0x204
    u8 b205;           // 0x205
    u8 b206;           // 0x206
    u8 b207;           // 0x207
    u8 b208;           // 0x208
    u8 b209;           // 0x209
    u8 _20a[2];
    int node3;         // 0x20C
    DrvVec dirTo;      // 0x210
    f32 f21C;          // 0x21C
    u8 b220;           // 0x220
    u8 _221[3];
    f32 f224;          // 0x224
    u32 t228;          // 0x228
    int i22C;          // 0x22C
    u8 b230;           // 0x230
    u8 _231[3];
    u32 t234;          // 0x234
};

#endif
