// main_rel unit .text 0x20E340-0x20E3B4: refresh the trail's cached handle.
typedef unsigned char u8;

class Trail {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00A();
    virtual void v00B();
    virtual void v00C();
    virtual void v00D();
    virtual void v00E();
    virtual void v00F();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01A();
    virtual void v01B();
    virtual void v01C();
    virtual void v01D();
    virtual void v01E();
    virtual void v01F();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void* mA8(void*); // 0xA8
    u8 pad4[0x58 - 4];
    u8 active;          // 0x58
    u8 pad59[0x7C - 0x59];
    void* f7C;          // 0x7C
    void* f80;          // 0x80
};

extern "C" void fn_1_1F8484(Trail* self, bool flag);

extern "C" void fn_1_20E340(Trail* self, bool flag) {
    self->f7C = 0;
    if (flag && self->active)
        self->f7C = self->mA8(self->f80);
    fn_1_1F8484(self, flag);
}
