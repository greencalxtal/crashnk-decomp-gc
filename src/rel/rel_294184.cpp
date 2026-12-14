// REL unit .text 0x294184..0x2942C0 (carved from auto/tu_294184):
// fn_1_294184 (gated on the +0x88 float exceeding the rodata
// constant) and fn_1_294234 run fn_1_2574E0 over the two 0x10-stride
// element pairs at +0x94/+0xA0 (second arguments from the +0x4C/
// +0x58 arrays in the first, zero in the second), then copy each
// element's +0xC word to +0x0.  EQUIVALENT, not matching
// (docs/EQUIVALENT.md).

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern float lbl_1_data_369D8;
extern float lbl_1_rodata_1B194;

extern "C" {
void fn_1_294184(void *arg0);
void fn_1_294234(void *arg0);
void fn_1_2889DC(void *arg0);
void fn_1_288A9C(void *arg0);
void fn_1_2574E0(void *elem, u32 value, void *tag);

void fn_1_294184(void *arg0) {
    fn_1_2889DC(arg0);
    if (*(f32 *)((char *)arg0 + 0x88) > lbl_1_rodata_1B194) {
        s32 i = 0;
        s32 off = 0;
        do {
            char *elemA = *(char **)((char *)arg0 + 0x94) + off;
            char *srcA = *(char **)((char *)arg0 + 0x4c) + off;
            fn_1_2574E0(elemA + 4, *(u32 *)(srcA + 8), &lbl_1_data_369D8);
            *(u32 *)(elemA + 0x0) = *(u32 *)(elemA + 0xc);
            char *elemB = *(char **)((char *)arg0 + 0xa0) + off;
            fn_1_2574E0(elemB + 4, *(u32 *)(*(char **)((char *)arg0 + 0x58) + off + 8), &lbl_1_data_369D8);
            *(u32 *)(elemB + 0x0) = *(u32 *)(elemB + 0xc);
            i += 1;
            off += 0x10;
        } while (i < 2);
    }
}

void fn_1_294234(void *arg0) {
    fn_1_288A9C(arg0);
    s32 i = 0;
    s32 off = 0;
    do {
        char *elemA = *(char **)((char *)arg0 + 0x94) + off;
        fn_1_2574E0(elemA + 4, 0, &lbl_1_data_369D8);
        *(u32 *)(elemA + 0x0) = *(u32 *)(elemA + 0xc);
        char *elemB = *(char **)((char *)arg0 + 0xa0) + off;
        fn_1_2574E0(elemB + 4, 0, &lbl_1_data_369D8);
        *(u32 *)(elemB + 0x0) = *(u32 *)(elemB + 0xc);
        i += 1;
        off += 0x10;
    } while (i < 2);
}
}
