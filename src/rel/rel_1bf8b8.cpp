// main_rel unit .text 0x1BF8B8-0x1BF900
// Dispatch stub: if msg->+8 equals the global lbl_1_bss_4AB7C, call the object's
// vtable slot 0x6c with (self, msg); otherwise tail-call fn_80142B78(self, msg).
extern "C" {
typedef unsigned char u8;
typedef int s32;
extern void* lbl_1_bss_4AB7C;
void fn_80142B78(void* self, void* msg);

void fn_1_1BF8B8(void* self, void* msg) {
    if (*(void**)((u8*)msg + 8) == lbl_1_bss_4AB7C) {
        void (*vfn)(void*, void*) = *(void (**)(void*, void*))((u8*)*(void**)self + 0x6c);
        vfn(self, msg);
    } else {
        fn_80142B78(self, msg);
    }
}
}
