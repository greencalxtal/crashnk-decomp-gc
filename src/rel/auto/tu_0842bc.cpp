// main_rel unit .text 0x842BC-0x844A0 (game progression and unlocks)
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

extern void* lbl_1_bss_E78;
extern u8 lbl_1_data_EFA8[];

extern "C" {
void* fn_1_6EE4(void* g, void* name);
s32 fn_1_1796E8(void* reader);
void fn_1_179B38(void* reader, s32 row, s32 col, char* out, s32 size);
void fn_1_179630(void* reader, s32 flags);
s32 fn_8003D81C(const void* a, const void* b);
s32 fn_1_81224(char* s);
s32 fn_1_812AC(char* s);
s32 fn_1_8144C(char* s);
}

static inline void Release(void* reader) {
    fn_1_179630(reader, -1);
    FIELD(Alloc*, reader, 0x0)->slot2C(reader);
}

extern "C" void fn_1_842BC(void* self) {
    char buf[0x20];
    u8* names = lbl_1_data_EFA8;
    void* reader = fn_1_6EE4(lbl_1_bss_E78, names);
    s32 rows;
    s32 i;

    FIELD(u8, self, 0x5) = 1;
    rows = fn_1_1796E8(reader);
    for (i = 0; i < rows; i++) {
        fn_1_179B38(reader, i, 0, buf, 0x20);
        if (fn_8003D81C(buf, names + 0x2C) == 0) {
            break;
        }
    }
    if (i == rows) {
        Release(reader);
        return;
    }
    for (i++; i < rows; i++) {
        s32 group;
        s32 sub;
        s32 value;

        fn_1_179B38(reader, i, 0, buf, 0x20);
        if (fn_8003D81C(buf, names + 0x3C) == 0) {
            break;
        }
        group = fn_1_81224(buf);
        if (group == -1) {
            continue;
        }
        fn_1_179B38(reader, i, 1, buf, 0x20);
        sub = fn_1_812AC(buf);
        if (group == -1) {
            continue;
        }
        fn_1_179B38(reader, i, 2, buf, 0x20);
        value = fn_1_8144C(buf);
        if (value != 0) {
            FIELD(u8*, self, 0x8)[sub + (group - 2) * 7 - 1] = value;
        }
    }
    if (i == rows) {
        Release(reader);
    } else {
        Release(reader);
    }
}
