// ig unit (fn_80130330..fn_80130434): field setup of the playback clock class and two of
// its virtual-call helpers.
#include "global.h"

extern "C" {
extern void* lbl_80242130;
extern char lbl_8021D130[];
extern const f64 lbl_801E7E98;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 index);
void fn_8002C934(void* field, f64 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void fn_8013006C();
void fn_8011CE18(void* self, u8 flag);
}

struct Node {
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
    virtual s32 count();                  // +0x50
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void set(s32 what, s32 on);   // +0x64
    virtual s32 ready();                  // +0x68

    u8 _04[0x64];
    Node* child;                          // +0x68
};

extern "C" {
void fn_80130330() {
    void* meta = lbl_80242130;
    char* const base = lbl_8021D130;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x10, 2);
    fn_8002C934(fn_80056674(meta, n), lbl_801E7E98);
    fn_80056738(meta, base + 0x28, base + 0x30, base + 0x38, n);
    *(void (**)())((char*)lbl_80242130 + 0x3C) = fn_8013006C;
}

void fn_801303D8(Node* self, u8 flag) {
    fn_8011CE18(self, flag);
    if (!flag)
        self->set(2, 1);
}

s32 fn_80130434(Node* self) {
    if (self->count() > 1)
        return 0;
    if (self->child == 0)
        return 1;
    return self->child->ready();
}
}
