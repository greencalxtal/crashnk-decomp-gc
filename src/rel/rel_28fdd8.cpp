// main_rel unit .text 0x28FDD8-0x28FF3C
// Destructor chain: each level installs its vtable, the array of owned
// pointers is destroyed through each element's virtual slot 2 (delete flag 1),
// the element array and the subobject at +8 are released, and for a positive
// flags value the finaliser runs with 8.

struct Obj28FDD8 {
    void* vt;          // 0x000
    void* f4;          // 0x004
    unsigned char pad08[0x280];   // 0x008: subobject at +8 (passed to fn_1_2321F8)
    int cap288;        // 0x288
    int count28c;      // 0x28C
    void** items290;   // 0x290
};

extern "C" {
extern char lbl_1_data_369A4;
extern char lbl_1_data_36454;
extern char lbl_1_data_33EC4;
extern char lbl_1_data_33E84;
extern char lbl_1_data_3CF0;
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236D24(void* p);
void fn_1_236F64(void* object, void* field, int flags);
}

extern "C" Obj28FDD8* fn_1_28FDD8(Obj28FDD8* self, short flags) {
    if (self == 0) {
        return self;
    }
    self->vt = &lbl_1_data_369A4;
    fn_1_2A6B1C(self, 1);
    for (unsigned i = 0; i < (unsigned)self->count28c; i++) {
        void* p = self->items290[i];
        if (p != 0) {
            ((void (**)(void*, int))(*(void**)p))[2](p, 1);
        }
    }
    if (self->items290 != 0) {
        fn_1_236D24(self->items290);
    }
    self->vt = &lbl_1_data_36454;
    self->vt = &lbl_1_data_33EC4;
    self->vt = &lbl_1_data_33E84;
    fn_1_2A6B1C(self, 1);
    fn_1_2321F8(self->pad08, 0);
    self->vt = &lbl_1_data_3CF0;
    if (flags > 0) {
        fn_1_236F64(self, self->f4, 8);
    }
    return self;
}
