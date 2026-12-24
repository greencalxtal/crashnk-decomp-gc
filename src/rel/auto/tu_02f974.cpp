// REL unit .text 0x2F974..0x2F9B0: passes self+0x1C to the virtual at 0x30 of
// obj (vptr at obj+0x4).

struct Target {
    unsigned int unk0;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30(void* arg);
};

struct Self {
    unsigned char pad0[0x1C];
    void* unk1C;
};

extern "C" int fn_1_2F974(Self* self, Target* obj) {
    obj->v30(self->unk1C);
    return 1;
}
