// REL unit .text 0x2A163C..0x2A1664 (carved from auto/tu_2a163c):
// fn_1_2A163C frees the object via fn_1_236F64(arg0, 0x1C, 0xD).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern "C" {
void fn_1_2A163C(void *arg0);
void fn_1_236F64(void *self, unsigned index, int flags);

void fn_1_2A163C(void *arg0) {
    fn_1_236F64(arg0, 0x1C, 0xD);
}

}
