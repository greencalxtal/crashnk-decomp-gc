// REL unit .text 0x9BCA0..0x9BD1C (Kart physics): constructor of the 0xA0-byte
// kart sub-object (vtable lbl_1_data_FD20). Runs the base constructor
// fn_1_9AA24 (forwarding its three extra arguments), sets the vtable, clears +0x94, copies 0x30 bytes of the shared
// lbl_1_bss_68B90 block into a 16-aligned stack buffer and hands it to
// fn_1_28FF3C together with the field at (*(+0x2C))->+0x94.
// The 0x40 frame is 16-aligned (stwux), kept by the buffer alignment.

typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_FD20;
extern char lbl_1_bss_68B90[];
void fn_1_9AA24(void* self, void* a, void* b, void* c);
void fn_1_2396A0(void* dst, void* src, int n);
void fn_1_28FF3C(void* a, void* b);

void* fn_1_9BCA0(void* self, void* a, void* b, void* c) {
    char buf[0x30] __attribute__((aligned(16)));
    fn_1_9AA24(self, a, b, c);
    *(void**)self = &lbl_1_data_FD20;
    *(u32*)((char*)self + 0x94) = 0;
    fn_1_2396A0(buf, lbl_1_bss_68B90, 0x30);
    fn_1_28FF3C(*(void**)((char*)(**(void***)((char*)self + 0x2C)) + 0x94), buf);
    return self;
}
}
