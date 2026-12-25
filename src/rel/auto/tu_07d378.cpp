// main_rel unit .text 0x7D378-0x7D448
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Reader;

struct Alloc {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size);
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free(void* p);
};

struct Reader {
    Alloc* alloc; // 0x00
};

struct Progress {
    u8 pad0[9];
    u8 loaded; // 0x09
    u8 padA[0x2A];
    s32 current; // 0x34
    s32 total;   // 0x38
    u8 pad3C[4];
    s32 counts[11]; // 0x40, entries 1..10
    s32 start;      // 0x6C
};

extern "C" void* lbl_1_bss_E78;
extern "C" u32 fn_1_7DC78();
extern "C" Reader* fn_1_6EE4(void* g, u32 name);
extern "C" s32 fn_1_179780(Reader* reader, s32 row, s32 col);
extern "C" void fn_1_179630(Reader* reader, s32 flags);

extern "C" void fn_1_7D378(Progress* self) {
    Reader* reader = fn_1_6EE4(lbl_1_bss_E78, fn_1_7DC78());
    self->total = fn_1_179780(reader, 1, 0);
    self->start = fn_1_179780(reader, 2, 0);
    self->current = self->start;
    for (s32 i = 10; i > 0; i--) {
        self->counts[i] = fn_1_179780(reader, i + 10, 0);
    }
    fn_1_179630(reader, -1);
    reader->alloc->free(reader);
    self->loaded = 1;
}
