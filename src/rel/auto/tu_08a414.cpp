// main_rel unit .text 0x8A414-0x8A4E4 (fn_1_8A414 and fn_1_8A4B4)
// fn_1_8A414 opens a reader from the key of fn_1_8A52C, stores its row-1
// value and a flag byte, releases it and calls the handler's teardown (slot
// 0x2C). fn_1_8A4B4 initialises a 0x14-byte object and returns self.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
#define FLD(p, off, T) (*(T*)((u8*)(p) + (off)))

struct Handler {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(void* reader);
};

struct Reader {
    Handler* handler;  // 0x00
};

extern "C" {
extern void* lbl_1_bss_E78;
extern char lbl_1_data_F7D0[];
extern u32 fn_1_8A52C();
void* fn_1_6EE4(void* g, u32 name);
s32 fn_1_179780(void* reader, s32 row, s32 col);
u8 fn_1_179CDC(void* reader, s32 row, s32 col, s32 arg);
void fn_1_179630(void* reader, s32 flags);
}

extern "C" void fn_1_8A414(void* self) {
    Reader* r = (Reader*)fn_1_6EE4(lbl_1_bss_E78, fn_1_8A52C());
    FLD(self, 0xC, s32) = fn_1_179780(r, 1, 0);
    FLD(self, 0x10, u8) = fn_1_179CDC(r, 2, 0, 0);
    fn_1_179630(r, -1);
    r->handler->v2C(r);
    FLD(self, 0x9, u8) = 1;
}

extern "C" void* fn_1_8A4B4(void* obj, void* owner) {
    FLD(obj, 0x0, void*) = owner;
    FLD(obj, 0x4, void*) = lbl_1_data_F7D0;
    FLD(obj, 0x8, u8) = 0;
    FLD(obj, 0x9, u8) = 0;
    FLD(obj, 0xC, s32) = 3;
    FLD(obj, 0x10, u8) = 1;
    return obj;
}
