// REL unit .text 0x1EEAB4-0x1EEAE4: forwards a value into the list at self+0x224[idx].

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
void fn_8005B9F8(void* list, void* value);
}

extern "C" void fn_1_1EEAB4(void* self, s32 idx, void* val) {
    fn_8005B9F8(((void**)((u8*)self + 0x224))[idx], val);
}
