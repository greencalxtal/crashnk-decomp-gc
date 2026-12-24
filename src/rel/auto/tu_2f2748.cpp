// main_rel unit .text 0x2F2748-0x2F285C: destructor of the RK4 integrator
// (object layout in tu_2f2864.cpp).

typedef float f32;
typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_369F8[];
extern char lbl_1_data_392A4[];
extern char lbl_1_data_3CF0[];
void fn_1_236D24(void* p);
void fn_1_236F64(void* p, u32 size, int n);
}

struct VecBase {
    u32 cap;
    u32 count;
    void* data;
    inline ~VecBase() {
        if (data != 0) {
            fn_1_236D24(data);
        }
    }
};
struct VecMid : VecBase {
    inline ~VecMid() {}
};
struct Vec : VecMid {
    inline ~Vec() {}
};
struct Buffer {
    f32* data;
    Vec vec;
    inline ~Buffer() {}
};
struct Rk4 {
    void* vtable;
    u32 size;
    Buffer k[3];
};

extern "C" Rk4* fn_1_2F2748(Rk4* self, short flag) {
    if (self != 0) {
        self->vtable = lbl_1_data_392A4;
        (&self->k[2])->~Buffer();
        (&self->k[1])->~Buffer();
        (&self->k[0])->~Buffer();
        if (self != 0) {
            self->vtable = lbl_1_data_369F8;
            if (self != 0) {
                self->vtable = lbl_1_data_3CF0;
            }
        }
        if (flag > 0) {
            fn_1_236F64(self, self->size, 0xF);
        }
    }
    return self;
}
