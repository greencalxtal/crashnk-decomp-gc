// REL unit .text 0x1E974C..0x1E977C: forwards to virtual 0x60 of the member at +0x30.

struct Member1E974C {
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
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
};

struct Owner1E974C {
    unsigned char pad0[0x30];
    Member1E974C* member;  // +0x30
};

extern "C" void fn_1_1E974C(Owner1E974C* self) {
    Member1E974C* m = self->member;
    m->v60();
}
