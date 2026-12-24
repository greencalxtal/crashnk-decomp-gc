// main_rel unit .text 0x839A0-0x83F04 (game progression and unlocks)
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores as retail;
// struct fields go through byte offsets because the struct is not typed yet.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define FIELD(T, p, off) (*(T*)((u8*)(p) + (off)))

// allocator: vtable at +0; slot 0x1C/0x20 allocate, 0x2C frees
struct Alloc {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* slot1C(s32 size);
    virtual void* slot20(s32 size, s32 align);
    virtual void v24();
    virtual void v28();
    virtual void slot2C(void* p);
};

extern u8 lbl_1_data_EF38[];
extern void* lbl_1_bss_E78;

extern "C" {
void* fn_1_6EE4(void* g, void* name);
s32 fn_1_179780(void* reader, s32 row, s32 col);
s32 fn_1_1796E8(void* reader);
u8 fn_1_17A090(void* reader, s32 row, s32 col);
void fn_1_179B38(void* reader, s32 row, s32 col, char* out, s32 size);
u8 fn_1_179CDC(void* reader, s32 row, s32 col, s32 arg);
void fn_1_179630(void* reader, s32 flags);
s32 fn_8003D81C(const void* a, const void* b);
void* fn_1_7EEF4(void* pool, char* s, s32 flag);
}

static inline void* ReadString(void* self, void* reader, s32 row, s32 col, char* buf) {
    fn_1_179B38(reader, row, col, buf, 0x40);
    return fn_1_7EEF4(FIELD(void*, self, 0x18), buf, 0);
}

extern "C" void fn_1_839A0(void* self) {
    char buf[0x40];
    u8* names = lbl_1_data_EF38;
    void* reader = fn_1_6EE4(lbl_1_bss_E78, names);
    s32 cols = fn_1_179780(reader, 0, 0);
    s32 first = -1;
    s32 second = -1;
    s32 rows;
    s32 i;

    FIELD(s32, self, 0xC) = 0;
    FIELD(s32, self, 0x14) = 0;
    rows = fn_1_1796E8(reader);
    for (i = 0; i < rows; i++) {
        if (!fn_1_17A090(reader, i, 0)) {
            continue;
        }
        fn_1_179B38(reader, i, 0, buf, 0x20);
        if (fn_8003D81C(buf, names + 0x20) == 0) {
            for (first = i + 1; i < rows; i++) {
                if (fn_1_17A090(reader, i, 0)) {
                    fn_1_179B38(reader, i, 0, buf, 0x20);
                    if (fn_8003D81C(buf, names + 0x30) == 0) {
                        FIELD(s32, self, 0xC) = i - first;
                        break;
                    }
                }
            }
        } else if (fn_8003D81C(buf, names + 0x3C) == 0) {
            for (second = i + 1; i < rows; i++) {
                if (fn_1_17A090(reader, i, 0)) {
                    fn_1_179B38(reader, i, 0, buf, 0x20);
                    if (fn_8003D81C(buf, names + 0x50) == 0) {
                        FIELD(s32, self, 0x14) = i - second;
                        break;
                    }
                }
            }
        }
    }

    if (FIELD(s32, self, 0xC) != 0) {
        FIELD(void*, self, 0x8) = FIELD(Alloc*, self, 0x0)->slot1C(FIELD(s32, self, 0xC) * 0x2C);
    } else {
        FIELD(void*, self, 0x8) = 0;
    }
    if (FIELD(s32, self, 0x14) != 0) {
        FIELD(void*, self, 0x10) = FIELD(Alloc*, self, 0x0)->slot1C(FIELD(s32, self, 0x14) * 8);
    } else {
        FIELD(void*, self, 0x10) = 0;
    }

#define ENTRY(off) FIELD(void*, FIELD(u8*, self, 0x8), i * 0x2C + (off))
    for (i = 0; i < FIELD(s32, self, 0xC); i++) {
        s32 row = first + i;
        s32 col;

        ENTRY(0x0) = ReadString(self, reader, row, 0, buf);
        ENTRY(0x4) = ReadString(self, reader, row, 1, buf);
        ENTRY(0x8) = ReadString(self, reader, row, 2, buf);
        FIELD(u8, FIELD(u8*, self, 0x8), i * 0x2C + 0xC) = fn_1_179CDC(reader, row, 3, 0);
        ENTRY(0x10) = ReadString(self, reader, row, 4, buf);
        ENTRY(0x14) = ReadString(self, reader, row, 5, buf);
        ENTRY(0x18) = ReadString(self, reader, row, 6, buf);
        col = 7;
        if (cols > 4) {
            ENTRY(0x1C) = ReadString(self, reader, row, col++, buf);
        } else {
            ENTRY(0x1C) = names + 0x60;
        }
        ENTRY(0x20) = ReadString(self, reader, row, col++, buf);
        if (cols > 5) {
            ENTRY(0x24) = ReadString(self, reader, row, col++, buf);
            ENTRY(0x28) = ReadString(self, reader, row, col, buf);
        } else {
            ENTRY(0x24) = names + 0x60;
            ENTRY(0x28) = names + 0x60;
        }
    }
#undef ENTRY
    for (i = 0; i < FIELD(s32, self, 0x14); i++) {
        s32 row = second + i;

        FIELD(void*, FIELD(u8*, self, 0x10), i * 8) = ReadString(self, reader, row, 0, buf);
        FIELD(void*, FIELD(u8*, self, 0x10), i * 8 + 4) = ReadString(self, reader, row, 1, buf);
    }
    fn_1_179630(reader, -1);
    FIELD(Alloc*, reader, 0x0)->slot2C(reader);
}
