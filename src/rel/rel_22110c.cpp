// REL unit .text 0x22110C..0x22111C: store three words at +8/+0xC/+0x10.

typedef float f32;

extern "C" void fn_1_22110C(void* o, int a, int b, f32 v) {
    *(int*)((char*)o + 8) = a;
    *(int*)((char*)o + 0xC) = b;
    *(f32*)((char*)o + 0x10) = v;
}
