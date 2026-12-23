// REL unit .text 0x27F564..0x27F9A0 region:
// fn_1_27F564(arg0,arg1,arg2): fn_28EE64(arg1),
// fn_1_2F1D44(local60,arg1+0x150,arg1+0x1E0),
// negated first three components through slot 0x38
// on *(arg0+0) into local20 (copied to arg0+0x10),
// transform by fn_1_2F1DAC with arg1+0x190, dot
// against arg1+0x1E0..1E8 minus +0x1F0; below
// lbl_1_rodata_1AB4C (0) returns
// lbl_1_rodata_1AB48 (-1). Otherwise fills arg2
// (direction, midpoint at half*t in +0x10, the
// transformed local70[3] slot from the saved f26
// register, byte +0x40=1, arg0 vec at +0x20,
// far point through fn_1_2F1DAC at +0x30) and
// returns the dot excess.
// fn_1_27F7F4(arg0,arg1,arg2): copies arg1 vec4,
// transforms it in place through fn_1_2F1E2C on
// *(arg0+0)+0x190, then picks the best vertex
// (dot with the 0x10-stride records at
// *(mesh+0x18)) reachable through the +0x1F4
// index groups, updating *(u16*)(arg0+4) until
// stable; falls back to fn_1_280A84 when there is
// no +0x1F4 group.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

extern float lbl_1_rodata_1AB48;
extern float lbl_1_rodata_1AB4C;
extern float lbl_1_rodata_1AB74;

typedef void (*Slot38Fn)(void* out, void* self, void* in,
                         f32 a, f32 b, f32 c);

extern "C" {
f32 fn_1_27F564(void* arg0, void* arg1, void* arg2);
void* fn_1_27F7F4(void* arg0, void* arg1, void* arg2);
void fn_1_28EE64(void* obj);
void fn_1_2F1D44(f32* out, void* a, void* b);
void fn_1_2F1DAC(f32* out, void* transform, f32* point);
void fn_1_2F1E2C(void* transform, f32* point);
void* fn_1_280A84(void** out, void* arg1, void* arg2);
}

extern "C" f32 fn_1_27F564(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    f32 local60[4];
    f32 local50[3];
    f32 local20[4];
    f32 local70[4];
    f32 local10[4];
    f32 local30[3];
    f32 local40[4];
    f32 f25;
    f32 t;
    f32 scaled0;
    f32 scaled1;
    f32 scaled2;
    f32 half;
    void* obj;
    fn_1_28EE64(arg1_);
    fn_1_2F1D44(local60, arg1 + 0x150, arg1 + 0x1E0);
    local50[0] = -local60[0];
    local50[1] = -local60[1];
    local50[2] = -local60[2];
    obj = *(void**)arg0;
    ((Slot38Fn*)(*(char**)obj))[14](local20, obj, local50,
                                    -local60[1], -local60[0],
                                    -local60[2]);
    *(f32*)(arg0 + 0x10) = local20[0];
    *(f32*)(arg0 + 0x14) = local20[1];
    *(f32*)(arg0 + 0x18) = local20[2];
    *(f32*)(arg0 + 0x1C) = local20[3];
    local70[0] = *(f32*)(arg0 + 0x10);
    local70[1] = *(f32*)(arg0 + 0x14);
    local70[2] = *(f32*)(arg0 + 0x18);
    local70[3] = *(f32*)(arg0 + 0x1C);
    fn_1_28EE64(arg1_);
    fn_1_2F1DAC(local10, arg1 + 0x190, local70);
    t = ((local10[2] * *(f32*)(arg1 + 0x1E8)) +
         ((local10[0] * *(f32*)(arg1 + 0x1E0)) +
          (local10[1] * *(f32*)(arg1 + 0x1E4)))) -
        *(f32*)(arg1 + 0x1F0);
    if (t < lbl_1_rodata_1AB4C) {
        return lbl_1_rodata_1AB48;
    }
    *(f32*)(arg2 + 0x44) = t;
    scaled0 = t * local60[0];
    *(f32*)arg2 = local60[0];
    scaled1 = t * local60[1];
    scaled2 = t * local60[2];
    *(f32*)(arg2 + 4) = local60[1];
    half = lbl_1_rodata_1AB74;
    *(f32*)(arg2 + 8) = local60[2];
    *(f32*)(arg2 + 0xC) = local60[3];
    *(f32*)(arg2 + 0x10) = local70[0] - half * scaled0;
    *(f32*)(arg2 + 0x14) = local70[1] - half * scaled1;
    *(f32*)(arg2 + 0x18) = local70[2] - half * scaled2;
    *(f32*)(arg2 + 0x1C) = f25;
    *(u8*)(arg2 + 0x40) = 1;
    *(f32*)(arg2 + 0x20) = *(f32*)(arg0 + 0x10);
    *(f32*)(arg2 + 0x24) = *(f32*)(arg0 + 0x14);
    *(f32*)(arg2 + 0x28) = *(f32*)(arg0 + 0x18);
    *(f32*)(arg2 + 0x2C) = *(f32*)(arg0 + 0x1C);
    local30[0] = local70[0] - scaled0;
    local30[1] = local70[1] - scaled1;
    local30[2] = local70[2] - scaled2;
    fn_1_28EE64(arg1_);
    fn_1_2F1DAC(local40, arg1 + 0x190, local30);
    *(f32*)(arg2 + 0x30) = local40[0];
    *(f32*)(arg2 + 0x34) = local40[1];
    *(f32*)(arg2 + 0x38) = local40[2];
    *(f32*)(arg2 + 0x3C) = local40[3];
    return t;
}

extern "C" void* fn_1_27F7F4(void* arg0_, void* arg1_, void* arg2) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    f32 local20[4];
    void* obj;
    char* mesh;
    char* verts;
    f32 best;
    char* rec;
    local20[0] = *(f32*)arg1;
    local20[1] = *(f32*)(arg1 + 4);
    local20[2] = *(f32*)(arg1 + 8);
    local20[3] = *(f32*)(arg1 + 0xC);
    obj = *(void**)arg0;
    fn_1_28EE64(obj);
    fn_1_2F1E2C((char*)obj + 0x190, local20);
    mesh = *(char**)((char*)obj + 0x1E0);
    if (*(void**)((char*)obj + 0x1F4) == 0) {
        void* local18 = obj;
        return fn_1_280A84(&local18, arg1_, arg2);
    }
    verts = *(char**)(mesh + 0x18);
    rec = verts + *(u16*)(arg0 + 4) * 0x10;
    best = (local20[2] * *(f32*)(rec + 8)) +
           ((local20[0] * *(f32*)rec) +
            (local20[1] * *(f32*)(rec + 4)));
    while (1) {
        u8 changed = 0;
        char* group = *(char**)((char*)obj + 0x1F4) +
                      *(u16*)(arg0 + 4) * 0xC;
        u16* indices = *(u16**)(group + 8);
        u16* indicesEnd = indices + *(s32*)(group + 4);
        while (indices < indicesEnd) {
            u16 idx = *indices;
            char* rec2 = verts + idx * 0x10;
            f32 val = (local20[2] * *(f32*)(rec2 + 8)) +
                      ((local20[0] * *(f32*)rec2) +
                       (local20[1] * *(f32*)(rec2 + 4)));
            if (val > best && val != best) {
                *(u16*)(arg0 + 4) = idx;
                changed = 1;
                best = val;
            }
            indices += 1;
        }
        if (changed == 0) {
            break;
        }
    }
    return verts + *(u16*)(arg0 + 4) * 0x10;
}
