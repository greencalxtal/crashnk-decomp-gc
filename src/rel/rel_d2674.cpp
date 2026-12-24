// REL unit .text 0xD2674..0xD2914 (weapons/items: item effect spawn from a
// hit event; auto unit tu_0d2674).
//
// fn_1_D2674(self, event) returns while +0x84 is pending or the +0x04
// interface refuses (+0x30 virtual); it resets the interface (+0x34 virtual
// with 0), arms the 0x64 timer, tells the event's +0x04 interface (+0x2C
// virtual with self+0xD8, 2, self+0xD4 byte), builds a 90-degree rotation
// around X (cos scalar + (1,0,0) vector times sin), transforms the
// self+0x60/self+0x70 vector aggregate (fn_1_5AF9C), allocates a 0x38-byte
// effect from lbl_1_bss_730+0x54 (+0x1C virtual), fills it (four successive
// base vtables, position +0x10..+0x18, fn_1_D25C8 output at +0x20, +0x1C
// handle, +0x30 byte), runs fn_1_E0280(effect, event, speed 0x220/0x224 by
// the +0xD4 flag), marks it +0x35 and registers it with lbl_1_bss_48F78.
//
// The rotation's fourth vector lane and the vector aggregate's lanes 1..3 are
// uninitialised in retail; they are written as 0 here (their callees never
// read them). Names are local placeholders: only offsets and call targets
// are verified from retail (build/GCNE7D/main_rel/asm/auto/tu_0d2674.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
typedef double f64;

// The 8-lane aggregate fn_1_5AF9C/fn_1_5B004/fn_1_D25C8 share: lane 0 and
// lanes 4..7 are the live ones.
struct V8 {
    f32 f0;      // 0x00
    f32 pad1[3];
    f32 f4;  // 0x10
    f32 f5;
    f32 f6;
    f32 f7;
};

struct Rot {
    f32 scalar;   // 0x00
    f32 pad4[3];
    f32 vector[4];  // 0x10
};

struct Self {
    u8 pad0[4];
    void* f4;  // 0x04
    u8 pad8[8];
    f32 x10;  // 0x10
    f32 y14;
    f32 z18;
    u8 pad1C[0x44];
    f32 f60;  // 0x60
    u8 pad64[0xC];
    f32 f70;  // 0x70
    f32 f74;
    f32 f78;
    f32 f7C;
    u8 pad80[4];
    s32 f84;  // 0x84
    u8 pad88[0x4C];
    u8 bD4;  // 0xD4
    u8 padD5[3];
    void* fD8;  // 0xD8
    s32 fDC;    // 0xDC
};

struct Engine {
    u8 pad0[0x220];
    f32 f220;  // 0x220
    f32 f224;  // 0x224
};

struct Bss730 {
    u8 pad0[0x54];
    void* f54;  // 0x54
};

struct Eff {
    void* f0;  // 0x00
    void* f4;  // 0x04
    u16 f8;    // 0x08
    u8 padA[2];
    f32 xC;  // 0x0C
    f32 y10;
    f32 z14;
    f32 w18;   // 0x18
    void* f1C;  // 0x1C
    f32 f20;    // 0x20
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 b30;  // 0x30
    u8 pad31[3];
    u8 b34;  // 0x34
    u8 b35;  // 0x35
};

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_48F78;
extern f32 lbl_1_rodata_15640;
extern f32 lbl_1_rodata_15644;
extern f64 lbl_1_rodata_15648;
extern f32 lbl_1_rodata_15650;
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern char lbl_1_data_12588[];
extern char lbl_1_data_11118[];

void fn_1_5AF9C(V8* out, V8* vector, Rot* rotation);
void fn_1_D25C8(f32* out, V8* in);
void* fn_1_136A10(void* mgr, s32 a);
void fn_1_1698D0(void* list, void* object);
void fn_1_E0280(void* eff, void* event, f32 speed);
double cos(double);
double sin(double);
}

extern "C" void fn_1_D2674(Self* self, void* event) {
    if (self->f84 != 0) {
        return;
    }
    // Base interface at +0x04; its methods are called with the full object.
    void** vt = (void**)self->f4;
    if (!((u8(*)(void*))vt[0x30 / 4])(self)) {
        return;
    }
    ((void (*)(void*, s32))vt[0x34 / 4])(self, 0);
    self->fDC = 0x64;
    {
        void** evtVt = *(void***)((u8*)event + 4);
        ((void (*)(void*, void*, s32, u8))evtVt[0x2C / 4])(
            event, self->fD8, 2, self->bD4);
    }

    V8 vec;
    vec.f0 = self->f60;
    vec.f4 = self->f70;
    vec.f5 = self->f74;
    vec.f6 = self->f78;
    vec.f7 = self->f7C;
    vec.pad1[0] = vec.pad1[1] = vec.pad1[2] = 0.0f;  // unread in retail

    Rot rot;
    rot.scalar = (f32)cos(lbl_1_rodata_15648);
    f32 s = (f32)sin(lbl_1_rodata_15648);
    rot.vector[0] = lbl_1_rodata_15640 * s;
    rot.vector[1] = lbl_1_rodata_15644 * s;
    rot.vector[2] = lbl_1_rodata_15644 * s;
    rot.vector[3] = 0.0f;  // retail leaves this lane uninitialised

    u8 flag = self->bD4;
    void* handle = self->fD8;
    V8 transformed;
    fn_1_5AF9C(&transformed, &vec, &rot);

    f32 extra[4];
    fn_1_D25C8(extra, &vec);

    void* mgr = ((Bss730*)lbl_1_bss_730)->f54;
    void* owner = fn_1_136A10(mgr, 1);
    void** ownerVt = *(void***)owner;
    Eff* eff = (Eff*)((void*(*)(void*, s32))ownerVt[0x1C / 4])(owner, 0x38);
    if (eff) {
        eff->f0 = owner;
        eff->f4 = (void*)lbl_1_data_1D70;
        eff->f8 = 8;
        eff->f4 = (void*)lbl_1_data_1E1B0;
        eff->xC = self->x10;
        eff->y10 = self->y14;
        eff->z14 = self->z18;
        eff->w18 = lbl_1_rodata_15650;
        eff->f4 = (void*)lbl_1_data_12588;
        eff->f1C = handle;
        eff->f20 = extra[0];
        eff->f24 = extra[1];
        eff->f28 = extra[2];
        eff->f2C = extra[3];
        eff->b30 = flag;
        eff->f4 = (void*)lbl_1_data_11118;
        eff->b34 = 0;
        eff->b35 = 0;
    }
    Engine* eng = (Engine*)lbl_1_bss_3ECE4;
    f32 speed = self->bD4 ? eng->f224 : eng->f220;
    fn_1_E0280(eff, event, speed);
    eff->b35 = 1;
    fn_1_1698D0(lbl_1_bss_48F78, eff);
}
