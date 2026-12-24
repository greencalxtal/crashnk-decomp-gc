// main_rel unit .text 0x85D04-0x86038
// Named entries loaded from a CSV: +8 count, +0xc records of 0x2c bytes
// (name, then words at +0x20 flags, +0x24, +0x28), +0x10 bit array.
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

#define FIELD(T, p, off) (*(T*)((u8*)(p) + (off)))

// allocator: virtual +0x1c allocates, +0x2c frees
struct Allocator {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size);
    virtual void* allocAligned(s32 size, s32 align);
    virtual void v24();
    virtual void v28();
    virtual void release(void* p);
};

struct Entry {
    char name[0x20];
    u32 flags;
    s32 x24;
    s32 value;
};

extern "C" {
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_46584;
extern char lbl_1_data_F088[];
s32 fn_8003D81C(const char* a, const char* b);
void* fn_1_6EE4(void* g, char* name);
s32 fn_1_1796E8(void* a);
u8 fn_1_179E94(void* reader, s32 row, s32 col);
void fn_1_179B38(void* reader, s32 row, s32 col, char* out, s32 size);
s32 fn_1_179780(void* reader, s32 row, s32 col);
void fn_1_179630(void* reader, s32 flags);
s32 fn_1_83F34(s32 obj, void* alloc, s32 count);
u8 fn_1_84000(void* obj, s32 index);
s32 fn_1_84040(void* self, s32 bit);
void fn_1_86038(void* self);
void fn_1_110AC8(void* g, s32 value, bool flag);
s32 fn_1_85DD0(void* self, const char* name);
}

extern "C" s32 fn_1_85D04(void* self, s32 index) {
    return FIELD(Entry*, self, 0xc)[index].value;
}

extern "C" s32 fn_1_85D18(void* self, const char* name) {
    s32 index = fn_1_85DD0(self, name);
    if (index == -1) {
        return 0;
    }
    Entry* e = &FIELD(Entry*, self, 0xc)[index];
    if ((e->flags & 1) || fn_1_84000(FIELD(void*, self, 0x10), index)) {
        e = &FIELD(Entry*, self, 0xc)[index];
        fn_1_110AC8(lbl_1_bss_46584, e->value, !(e->flags & 2));
        fn_1_84040(FIELD(void*, self, 0x10), index);
        return 1;
    }
    return 0;
}

extern "C" s32 fn_1_85DD0(void* self, const char* name) {
    for (s32 i = 0; i < FIELD(s32, self, 8); i++) {
        if (fn_8003D81C(FIELD(char*, self, 0xc) + i * 0x2c, name) == 0) {
            return i;
        }
    }
    return -1;
}

extern "C" void fn_1_85E48(void* self) {
    char buf[0x40];
    void* csv = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_F088);
    s32 rows = fn_1_1796E8(csv);
    s32 first = -1;
    s32 last = -1;
    for (s32 row = 1; row < rows; row++) {
        if (!fn_1_179E94(csv, row, 0)) {
            fn_1_179B38(csv, row, 0, buf, 0x40);
            if (fn_8003D81C(buf, lbl_1_data_F088 + 0x20) == 0) {
                first = row + 1;
            } else if (fn_8003D81C(buf, lbl_1_data_F088 + 0x2c) == 0) {
                last = row;
                break;
            }
        }
    }
    FIELD(s32, self, 8) = last - first;
    void* alloc = FIELD(void*, self, 0);
    FIELD(void*, self, 0xc) =
        ((Allocator*)alloc)->alloc(FIELD(s32, self, 8) * 0x2c);
    alloc = FIELD(void*, self, 0);
    s32 bits = (s32)((Allocator*)alloc)->alloc(0xc);
    if (bits != 0) {
        bits = fn_1_83F34(bits, FIELD(void*, self, 0), FIELD(s32, self, 8));
    }
    FIELD(s32, self, 0x10) = bits;
    for (s32 r = first; r < last; r++) {
        s32 off = (r - first) * 0x2c;
        fn_1_179B38(csv, r, 0, FIELD(char*, self, 0xc) + off, 0x20);
        s32 v = fn_1_179780(csv, r, 1);
        FIELD(s32, FIELD(u8*, self, 0xc), off + 0x28) = v;
        v = fn_1_179780(csv, r, 2);
        FIELD(s32, FIELD(u8*, self, 0xc), off + 0x20) = v;
        v = fn_1_179780(csv, r, 3);
        FIELD(s32, FIELD(u8*, self, 0xc), off + 0x24) = v;
    }
    fn_1_179630(csv, -1);
    void* owner = FIELD(void*, csv, 0);
    ((Allocator*)owner)->release(csv);
    fn_1_86038(self);
}
