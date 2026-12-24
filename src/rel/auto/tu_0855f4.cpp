// main_rel unit .text 0x855F4-0x85B04
// Methods of the award table loaded by fn_1_8526C (auto/tu_085204).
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

extern "C" {
extern void* lbl_1_bss_1ED2C;
extern char lbl_1_data_F074[];
void fn_80006E00(void* p);
u8 fn_1_8020C(void* mgr, s32 a, s32 b);
s32 fn_1_57474(void* o);
void fn_1_83F9C(void* obj, s32 n);
u8 fn_1_84000(void* obj, s32 index);
s32 fn_1_84040(void* self, s32 bit);
s32 fn_1_8407C(void* self, void** words, s32* size);
s32 fn_1_840B8(void* self, void** words, s32* size);
s32 fn_1_840F4(void* self);
void fn_1_8410C(void* obj);
}

// +0x14: 0x10-byte records; +0x18: 8 floats per record; +0x1c: running total,
// clamped to [floats0C[i], floats10[i]]; +0x24: bit array of records taken.
static inline void award(void* self, s32 index, void* racer) {
    if (index != -1 && fn_1_84000(FIELD(void*, self, 0x24), index)) {
        s32 place = fn_1_57474(racer) - 1;
        if (place == 0) {
            fn_1_84040(FIELD(void*, self, 0x24), index);
        }
        FIELD(f32, self, 0x1c) += FIELD(f32*, self, 0x18)[index * 8 + place];
        if (FIELD(f32, self, 0x1c) < FIELD(f32*, self, 0xc)[index]) {
            FIELD(f32, self, 0x1c) = FIELD(f32*, self, 0xc)[index];
        }
        if (FIELD(f32, self, 0x1c) > FIELD(f32*, self, 0x10)[index]) {
            FIELD(f32, self, 0x1c) = FIELD(f32*, self, 0x10)[index];
        }
    }
}

static inline s32 findByMode(void* self, s32 mode) {
    for (s32 i = 0; i < FIELD(s32, self, 0x20); i++) {
        u8* rec = FIELD(u8*, self, 0x14) + i * 0x10;
        if (rec[8] != 0 && FIELD(s32, rec, 0xc) == mode) {
            return i;
        }
    }
    return -1;
}

static inline s32 findByPair(void* self, s32 a, s32 b) {
    for (s32 i = 0; i < FIELD(s32, self, 0x20); i++) {
        u8* rec = FIELD(u8*, self, 0x14) + i * 0x10;
        if (a == FIELD(s32, rec, 0) && b == FIELD(s32, rec, 4)) {
            return i;
        }
    }
    return -1;
}

// r4 is not read
extern "C" void fn_1_855F4(void* self, s32 unused, void* racer) {
    s32 n = fn_1_8020C(lbl_1_bss_1ED2C, 2, 3) != 0;
    n += fn_1_8020C(lbl_1_bss_1ED2C, 3, 3) != 0;
    n += fn_1_8020C(lbl_1_bss_1ED2C, 4, 3) != 0;
    n += fn_1_8020C(lbl_1_bss_1ED2C, 5, 3) != 0;
    award(self, findByMode(self, n), racer);
}

extern "C" void fn_1_85798(void* self, s32 a, s32 b, void* racer) {
    award(self, findByPair(self, a, b), racer);
}

extern "C" void* fn_1_858A4(void* self, void* alloc) {
    FIELD(void*, self, 0) = alloc;
    FIELD(char*, self, 4) = lbl_1_data_F074;
    FIELD(u8, self, 8) = 0;
    FIELD(u8, self, 9) = 0;
    FIELD(s32, self, 0xc) = 0;
    FIELD(s32, self, 0x10) = 0;
    FIELD(s32, self, 0x14) = 0;
    FIELD(s32, self, 0x18) = 0;
    FIELD(s32, self, 0x20) = 0;
    FIELD(s32, self, 0x24) = 0;
    return self;
}

static inline void release(void* self, s32 off) {
    if (FIELD(void*, self, off) != 0) {
        void* alloc = FIELD(void*, self, 0);
        ((Allocator*)alloc)->release(FIELD(void*, self, off));
    }
}

extern "C" void* fn_1_858DC(void* self, s16 flags) {
    if (self != 0) {
        FIELD(char*, self, 4) = lbl_1_data_F074;
        release(self, 0x18);
        release(self, 0x14);
        release(self, 0x10);
        release(self, 0xc);
        if (FIELD(void*, self, 0x24) != 0) {
            fn_1_83F9C(FIELD(void*, self, 0x24), -1);
            void* alloc = FIELD(void*, self, 0);
            ((Allocator*)alloc)->release(FIELD(void*, self, 0x24));
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

// save-data block accessor: block 0 is the float total, block 1 the bit array
extern "C" s32 fn_1_859E0(void* self, s32 block, void** data, s32* size) {
    switch (block) {
    case 0:
        *data = (u8*)self + 0x1c;
        *size = 4;
        break;
    case 1:
        return fn_1_8407C(FIELD(void*, self, 0x24), data, size);
    }
    return 1;
}

extern "C" s32 fn_1_85A40(void* self, s32 block, void** data, s32* size) {
    switch (block) {
    case 0:
        *data = (u8*)self + 0x1c;
        *size = 4;
        break;
    case 1:
        return fn_1_840B8(FIELD(void*, self, 0x24), data, size);
    }
    return 1;
}

extern "C" s32 fn_1_85AA0(void* self) {
    return fn_1_840F4(FIELD(void*, self, 0x24)) + 4;
}

extern "C" void fn_1_85AC8(void* self) {
    fn_1_8410C(FIELD(void*, self, 0x24));
    FIELD(f32, self, 0x1c) = FIELD(f32*, self, 0x10)[0];
}
