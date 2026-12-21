// REL unit .text 0x9C6C8..0x9C734 (Kart physics): constructor with vtable
// lbl_1_data_FD70. Runs fn_1_9AA24, then stores the vector (0, 1, 0) at
// +0x70..+0x78 (lbl_1_rodata_14C18 = 0.0f, lbl_1_rodata_14C1C = 1.0f) and a
// fourth component at +0x7C. Retail stores f31 there, which this function never
// sets (a caller-saved leftover, uninitialised read); 0.0f is used here.

extern "C" {
extern char lbl_1_data_FD70;
void fn_1_9AA24(void* self, void* a, void* b, void* c);

void* fn_1_9C6C8(void* self, void* a, void* b, void* c) {
    float* v;
    fn_1_9AA24(self, a, b, c);
    *(void**)self = &lbl_1_data_FD70;
    v = (float*)((char*)self + 0x70);
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    return self;
}
}
