// REL unit .text 0x29408C..0x29417C (carved from auto/tu_29408c):
// fn_1_29408C stores the flag at +0xA4, then sets +0xA5 from
// (+0x80 object present && slot 4 (obj, flag) == 0 && +0xA4 byte);
// fn_1_2940FC adds arg1's vec3 scaled by each +0x34-array item's
// +0x1B0 float into the item's +0x80 vec3 when the item's +0x18
// flag bits are set.  EQUIVALENT, not matching (docs/EQUIVALENT.md).

#define NULL 0
typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

typedef s32 (*Slot4Fn)(void *self, s32 flag);

extern "C" {
void fn_1_29408C(void *arg0, u8 arg1);
void fn_1_2940FC(void *arg0, void *arg1);

void fn_1_29408C(void *arg0, u8 arg1) {
    *(u8 *)((char *)arg0 + 0xa4) = arg1;
    void *obj = *(void **)((char *)arg0 + 0x80);
    s32 result = 0;
    if (obj != NULL && ((Slot4Fn *)(*(void **)obj))[4](obj, arg1) == 0 &&
        *(u8 *)((char *)arg0 + 0xa4) != 0) {
        result = 1;
    }
    *(u8 *)((char *)arg0 + 0xa5) = (u8)result;
}

void fn_1_2940FC(void *arg0, void *arg1) {
    char *p = *(char **)((char *)arg0 + 0x34);
    char *end = p + *(unsigned *)((char *)arg0 + 0x30) * 4;
    f32 v0 = *(f32 *)((char *)arg1 + 0x0);
    f32 v1 = *(f32 *)((char *)arg1 + 0x4);
    f32 v2 = *(f32 *)((char *)arg1 + 0x8);
    for (; p != end; p += 4) {
        void *item = *(void **)p;
        if ((s8)((s32)((*(u8 *)((char *)item + 0x18) << 0x19) & 0xC0000000) >> 0x1F) != 0) {
            f32 scale = *(f32 *)((char *)item + 0x1b0);
            *(f32 *)((char *)item + 0x80) += scale * v0;
            *(f32 *)((char *)item + 0x84) += scale * v1;
            *(f32 *)((char *)item + 0x88) += scale * v2;
        }
    }
}
}
