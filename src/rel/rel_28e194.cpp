// REL unit .text 0x28E194..0x28E9B8 region:
// fn_1_28E194(arg0,arg1): two fn_1_2F1DAC points
// (arg1+0xA0 and arg1+0xB0 through arg0+0x190),
// plane distances d1/d2 against arg0+0x1E0..1F0;
// when d1*d2 > lbl_1_rodata_1AF68 (0) return 0,
// else emit through slot 0xC on arg1 a record
// (vt 33E14, t*d1/(d1-d2) scaled by arg1+0xC0,
// plane floats, arg0, mesh+0x1B8 float, -1) and
// return 1.
// fn_1_28E314(arg0,arg1,...): axis-direction box
// build (exact fcmpu against 0/1/-1 rodata), w
// components from float args f4/f5, margin
// lbl_1_rodata_1AF90 (0.05) added to the plane
// constant at lbl_1_rodata_1AF68-absent direction.
// fn_1_28E5A4(arg0,farg0): box at arg0+0x20 from
// +/-lbl_1_bss_66D1C, refined for axis directions
// by the negated plane distance along the
// fn_1_2F1D44 direction plus half of
// farg0*lbl_1_rodata_1AF98; w uninitialized.

typedef signed int s32;
typedef float f32;

extern char lbl_1_data_33E14[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_1AF68;
extern float lbl_1_rodata_1AF88;
extern float lbl_1_rodata_1AF90;
extern float lbl_1_rodata_1AF94;
extern float lbl_1_rodata_1AF98;
extern float lbl_1_bss_66D1C;

typedef void (*SlotCFn)(void* self, void* rec, void* a,
                        void* mesh, f32 x, f32 y, f32 z);

extern "C" {
s32 fn_1_28E194(void* arg0, void* arg1);
void fn_1_28E314(void* arg0, void* arg1, f32 a1, f32 a2, f32 a3,
                 f32 a4, f32 a5);
void fn_1_28E5A4(void* arg0, f32 farg0);
void fn_1_28EE64(void* obj);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_2F1D44(f32* out, void* a, void* b);
}

extern "C" s32 fn_1_28E194(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    f32 local20[3];
    f32 local10[3];
    f32 d1;
    f32 d2;
    f32 t;
    char* mesh;
    struct Rec {
        void* vt;    // 0x00
        void* pad4;  // 0x04
        f32 f8;      // 0x08
        void* padC;  // 0x0C (uninitialized in retail)
        f32 f10;     // 0x10
        f32 f14;     // 0x14
        f32 f18;     // 0x18
        f32 f1C;     // 0x1C
        void* p20;   // 0x20
        f32 f24;     // 0x24
        s32 i28;     // 0x28
    };
    Rec rec;
    fn_1_28EE64(arg0_);
    fn_1_2F1DAC(local20, arg0 + 0x190, arg1 + 0xA0);
    d1 = ((local20[2] * *(f32*)(arg0 + 0x1E8)) +
          ((local20[0] * *(f32*)(arg0 + 0x1E0)) +
           (local20[1] * *(f32*)(arg0 + 0x1E4)))) -
         *(f32*)(arg0 + 0x1F0);
    fn_1_28EE64(arg0_);
    fn_1_2F1DAC(local10, arg0 + 0x190, arg1 + 0xB0);
    d2 = ((local10[2] * *(f32*)(arg0 + 0x1E8)) +
          ((local10[0] * *(f32*)(arg0 + 0x1E0)) +
           (local10[1] * *(f32*)(arg0 + 0x1E4)))) -
         *(f32*)(arg0 + 0x1F0);
    if (d1 * d2 > lbl_1_rodata_1AF68) {
        return 0;
    }
    t = d1 / (d1 - d2);
    mesh = *(char**)(arg0 + 0x18);
    rec.vt = lbl_1_data_3CF0;
    rec.vt = lbl_1_data_33E14;
    rec.f8 = t * *(f32*)(arg1 + 0xC0);
    rec.f10 = *(f32*)(arg0 + 0x1E0);
    rec.f14 = *(f32*)(arg0 + 0x1E4);
    rec.f18 = *(f32*)(arg0 + 0x1E8);
    rec.f1C = *(f32*)(arg0 + 0x1EC);
    rec.p20 = arg0_;
    rec.f24 = *(f32*)(mesh + 0x1B8);
    rec.i28 = -1;
    ((SlotCFn*)(*(char**)arg1_))[3](arg1_, &rec,
                                    lbl_1_data_3CF0, mesh,
                                    rec.f8, t, rec.f24);
    rec.vt = lbl_1_data_3CF0;
    return 1;
}

extern "C" void fn_1_28E5A4(void* arg0_, f32 farg0);

extern "C" void fn_1_28E314(void* arg0_, void* arg1_, f32 a1,
                             f32 a2, f32 a3, f32 a4, f32 a5) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    f32 ext = lbl_1_bss_66D1C;
    f32 neg = -ext;
    f32 margin = lbl_1_rodata_1AF90 + *(f32*)(arg1 + 0x1F0);
    f32 px = *(f32*)(arg1 + 0x1E0);
    f32 py = *(f32*)(arg1 + 0x1E4);
    f32 pz = *(f32*)(arg1 + 0x1E8);
    f32 zero = lbl_1_rodata_1AF68;
    f32 one = lbl_1_rodata_1AF88;
    f32 negOne = lbl_1_rodata_1AF94;
    (void)a1;
    (void)a2;
    (void)a3;
    if (px == one && py == zero && pz == zero) {
        *(f32*)arg0 = neg;
        *(f32*)(arg0 + 4) = neg;
        *(f32*)(arg0 + 8) = neg;
        *(f32*)(arg0 + 0xC) = a4;
        *(f32*)(arg0 + 0x10) = margin;
        *(f32*)(arg0 + 0x14) = ext;
        *(f32*)(arg0 + 0x18) = ext;
        *(f32*)(arg0 + 0x1C) = a4;
        return;
    }
    if (px == zero && py == one && pz == zero) {
        *(f32*)arg0 = neg;
        *(f32*)(arg0 + 4) = neg;
        *(f32*)(arg0 + 8) = neg;
        *(f32*)(arg0 + 0xC) = a5;
        *(f32*)(arg0 + 0x10) = ext;
        *(f32*)(arg0 + 0x14) = margin;
        *(f32*)(arg0 + 0x18) = ext;
        *(f32*)(arg0 + 0x1C) = a5;
        return;
    }
    if (px == zero && py == zero && pz == one) {
        *(f32*)arg0 = neg;
        *(f32*)(arg0 + 4) = neg;
        *(f32*)(arg0 + 8) = neg;
        *(f32*)(arg0 + 0xC) = a5;
        *(f32*)(arg0 + 0x10) = ext;
        *(f32*)(arg0 + 0x14) = ext;
        *(f32*)(arg0 + 0x18) = margin;
        *(f32*)(arg0 + 0x1C) = a5;
        return;
    }
    if (px == negOne && py == zero && pz == zero) {
        *(f32*)arg0 = -margin;
        *(f32*)(arg0 + 4) = neg;
        *(f32*)(arg0 + 8) = neg;
        *(f32*)(arg0 + 0xC) = a5;
        *(f32*)(arg0 + 0x10) = ext;
        *(f32*)(arg0 + 0x14) = ext;
        *(f32*)(arg0 + 0x18) = ext;
        *(f32*)(arg0 + 0x1C) = a5;
        return;
    }
    if (px == zero && py == negOne && pz == zero) {
        *(f32*)arg0 = neg;
        *(f32*)(arg0 + 4) = -margin;
        *(f32*)(arg0 + 8) = neg;
        *(f32*)(arg0 + 0xC) = a5;
        *(f32*)(arg0 + 0x10) = ext;
        *(f32*)(arg0 + 0x14) = ext;
        *(f32*)(arg0 + 0x18) = ext;
        *(f32*)(arg0 + 0x1C) = a5;
        return;
    }
    if (px == zero && py == zero && pz == negOne) {
        *(f32*)arg0 = neg;
        *(f32*)(arg0 + 4) = neg;
        *(f32*)(arg0 + 8) = -margin;
        *(f32*)(arg0 + 0xC) = a5;
        *(f32*)(arg0 + 0x10) = ext;
        *(f32*)(arg0 + 0x14) = ext;
        *(f32*)(arg0 + 0x18) = ext;
        *(f32*)(arg0 + 0x1C) = a5;
        return;
    }
    *(f32*)arg0 = neg;
    *(f32*)(arg0 + 4) = neg;
    *(f32*)(arg0 + 8) = neg;
    *(f32*)(arg0 + 0xC) = a5;
    *(f32*)(arg0 + 0x10) = ext;
    *(f32*)(arg0 + 0x14) = ext;
    *(f32*)(arg0 + 0x18) = ext;
    *(f32*)(arg0 + 0x1C) = a5;
}

extern "C" void fn_1_28E5A4(void* arg0_, f32 farg0) {
    char* arg0 = (char*)arg0_;
    f32 ext = lbl_1_bss_66D1C;
    f32 minX = -ext;
    f32 minY = -ext;
    f32 minZ = -ext;
    f32 maxX = ext;
    f32 maxY = ext;
    f32 maxZ = ext;
    f32 w0;
    f32 w1;
    f32 dir[3];
    f32 zero3[3];
    f32 local10[3];
    f32 half = farg0 * lbl_1_rodata_1AF98;
    f32 zero = lbl_1_rodata_1AF68;
    f32 one = lbl_1_rodata_1AF88;
    f32 negOne = lbl_1_rodata_1AF94;
    f32 negd;
    f32 t0, t1, t2;
    fn_1_28EE64(arg0_);
    fn_1_2F1D44(dir, arg0 + 0x150, arg0 + 0x1E0);
    zero3[0] = zero;
    zero3[1] = zero;
    zero3[2] = zero;
    fn_1_28EE64(arg0_);
    fn_1_2F1DAC(local10, arg0 + 0x190, zero3);
    negd = -(((local10[2] * *(f32*)(arg0 + 0x1E8)) +
              ((local10[0] * *(f32*)(arg0 + 0x1E0)) +
               (local10[1] * *(f32*)(arg0 + 0x1E4)))) -
             *(f32*)(arg0 + 0x1F0));
    t0 = negd * dir[0];
    t1 = negd * dir[1];
    t2 = negd * dir[2];
    if (dir[0] == zero && dir[1] == zero && dir[2] == one) {
        maxZ = t2 + half;
    } else if (dir[0] == zero && dir[1] == one && dir[2] == zero) {
        maxY = t1 + half;
    } else if (dir[0] == one && dir[1] == zero && dir[2] == zero) {
        maxX = t0 + half;
    }
    if (dir[0] == zero && dir[1] == zero && dir[2] == negOne) {
        minZ = t2 - half;
    } else if (dir[0] == zero && dir[1] == negOne &&
               dir[2] == zero) {
        minY = t1 - half;
    } else if (dir[0] == negOne && dir[1] == zero &&
               dir[2] == zero) {
        minX = t0 - half;
    }
    *(f32*)(arg0 + 0x20) = minX;
    *(f32*)(arg0 + 0x24) = minY;
    *(f32*)(arg0 + 0x28) = minZ;
    *(f32*)(arg0 + 0x2C) = w0;
    *(f32*)(arg0 + 0x30) = maxX;
    *(f32*)(arg0 + 0x34) = maxY;
    *(f32*)(arg0 + 0x38) = maxZ;
    *(f32*)(arg0 + 0x3C) = w1;
}
