// REL unit .text 0x6C33C..0x6C3A8: set the owner's matrix translation from
// the caller's vector (r4 is passed straight through to fn_800A6EE0; every
// caller sets it up, e.g. tu_0dc770), read the translation column back,
// copy it plus the owner's +0x114 word into the object at +0x10C
// (+8/+0xC/+0x10/+0x14), and submit that object with the +0x110 object.

extern "C" {
void fn_800A6EE0(void*, float*);
void fn_800A6EFC(void*, float*);
void fn_800A211C(void*, void*, float);

void fn_1_6C33C(void* self, float* translation) {
    char* owner = *(char**)self;
    fn_800A6EE0(owner + 0x64, translation);
    float q[3];
    fn_800A6EFC(owner + 0x64, q);
    float f1 = *(float*)(owner + 0x114);
    void* dst = *(void**)(owner + 0x10C);
    *(float*)((char*)dst + 8) = q[0];
    *(float*)((char*)dst + 0xC) = q[1];
    *(float*)((char*)dst + 0x10) = q[2];
    *(float*)((char*)dst + 0x14) = f1;
    fn_800A211C(*(void**)(owner + 0x110), *(void**)(owner + 0x10C), f1);
}
}
