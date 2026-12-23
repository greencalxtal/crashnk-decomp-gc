// REL unit .text 0x1CD34C..0x1CD3D4 (auto/tu_1cd34c): resets an object. The
// ref-counted object at +0x3C is released (count at +4, low 23 bits; the last
// release frees through fn_800590E4), then the four slots +0x2C..+0x38 get -1.

typedef int s32;

extern "C" {
void fn_1_1CDB88(void* self);
void fn_1_1CE440(void* self);
void fn_800590E4(void* p);
}

#define S32(p, o) (*(s32*)((char*)(p) + (o)))
#define PTR(p, o) (*(void**)((char*)(p) + (o)))

extern "C" void fn_1_1CD34C(void* self) {
    void* obj = PTR(self, 0x3C);
    if (obj) {
        S32(obj, 4) -= 1;
        if (!(S32(obj, 4) & 0x7FFFFF)) fn_800590E4(obj);
    }
    S32(self, 0x3C) = 0;
    fn_1_1CE440(self);
    fn_1_1CDB88(self);
    S32(self, 0x2C) = -1;
    S32(self, 0x30) = -1;
    S32(self, 0x34) = -1;
    S32(self, 0x38) = -1;
    S32(self, 0x24) = 0;
    S32(self, 0x28) = 0;
}
