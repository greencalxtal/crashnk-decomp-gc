// REL unit .text 0x9EDE4..0x9EF18: rebinds the +4 refcounted handle of self
// to the object found for the global at lbl_1_bss_2C318 and caches a float
// from its first entry at +0x2C.

extern "C" {
struct Base {
    int pad;
};
struct Obj28 : Base {  // vtable at +4 (the base without virtuals comes first)
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void bind(void*);  // vtable +0x14
};
struct Entry {
    char pad[0x10];
    int count_at_8_dummy;
};
struct Arr {
    char pad[8];
    int count;  // 8
    char pad2[4];
    char* data;  // 0x10
};
struct Mid {
    char pad[0x10];
    Arr* arr;  // 0x10
};
struct Handle {
    char pad[4];
    int ref;  // 4
    Handle* f8;
    char pad2[4];
    Mid** f10;  // 0x10
};
struct Self {
    char pad[4];
    Handle* h;  // 4
    char pad2[0x28 - 8];
    Obj28* o28;  // 0x28
    float f2C;
};
struct G {
    int pad;
    void* f4;
};

Handle* fn_1_196CF0(void* key, int a, int b);
unsigned char fn_8005A5AC(void*, int);
void fn_800590E4(void*);
extern G* lbl_1_bss_2C318;
extern int lbl_1_bss_4A07C;

int fn_1_9EDE4(Self* self) {
    void* key = lbl_1_bss_2C318->f4;
    if (key == 0)
        return 0;
    self->o28->bind(key);
    Handle* h = fn_1_196CF0(key, lbl_1_bss_4A07C, 0);
    if (h == 0)
        goto none;
    if (fn_8005A5AC(h, lbl_1_bss_4A07C) == 0)
        goto none;
    goto found;
none:
    h = 0;
found:
    if (h == 0)
        return 1;
    h = h->f8;
    if (h == 0)
        return 1;
    if (h != 0)
        h->ref = h->ref + 1;
    Handle* old = self->h;
    if (old != 0) {
        old->ref = old->ref - 1;
        if ((old->ref & 0x7FFFFF) == 0)
            fn_800590E4(old);
    }
    self->h = h;
    Arr* a = (*self->h->f10)->arr;
    self->f2C = *(float*)(a->data + (a->count - 1) * 0x30);
    return 1;
}
}
