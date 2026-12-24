// main_rel unit .text 0x795FC-0x7975C
// Constructor, destructor and a this-adjusting thunk of the difficulty class.
#include "dolphin/types.h"

extern "C" {
extern char lbl_1_data_E8A4[];
extern char lbl_1_data_AAC0[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_C10[];

void fn_1_795C0(void* self);
void fn_1_AE7C0(void* p);
void fn_1_AE80C(void* p, int flag);
void fn_80006E00(void* p);
}

struct Factory {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // 0x1C
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* p);  // 0x2C
};

struct Difficulty {
    Factory* factory;  // 0x00
    void* vtable2;     // 0x04
    u8 pad8[4];
    void* vtable;      // 0x0C
    u8 loaded;         // 0x10
    u8 pad11[0xF];
    void* random;      // 0x20
    void* first;       // 0x24
    void* second;      // 0x28
};

// Virtual slot 0x08 of the 12-byte object, whose vtable pointer is its first word.
struct RandomObj {
    virtual void destroy(s32 flag);
};

extern "C" void fn_1_795FC(char* self) {
    fn_1_795C0(self - 4);
}

extern "C" Difficulty* fn_1_79604(Difficulty* self, Factory* factory) {
    self->factory = factory;
    fn_1_AE7C0(&self->vtable2);
    self->vtable = lbl_1_data_E8A4;
    self->vtable2 = lbl_1_data_E8A4 + 8;
    self->loaded = 0;
    self->first = 0;
    self->second = 0;
    char* obj = (char*)factory->alloc(0xC);
    if (obj != 0) {
        *(void**)obj = lbl_1_data_C10;
        *(void**)obj = lbl_1_data_BE0;
        *(void**)obj = lbl_1_data_AAC0;
        *(s32*)(obj + 4) = 0x11;
        *(s32*)(obj + 8) = 0x11;
    }
    self->random = obj;
    return self;
}

extern "C" Difficulty* fn_1_796C0(Difficulty* self, s16 flags) {
    if (self != 0) {
        self->vtable = lbl_1_data_E8A4;
        self->vtable2 = lbl_1_data_E8A4 + 8;
        ((RandomObj*)self->random)->destroy(-1);
        self->factory->release(self->random);
        fn_1_AE80C(&self->vtable2, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
