// main_rel unit .text 0x86344-0x865AC
// Loads the text table: +8 string pool, +0xc records of 0x10 bytes (three
// strings and a flag), +0x10 bit array, +0x14 count.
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

struct Strings {
    char x0[0xbc];
    char file[0x20];
    char begin[0xc];
    char end[4];
};

extern "C" {
extern void* lbl_1_bss_E78;
extern Strings lbl_1_data_F0D0;
s32 fn_8003D81C(const char* a, const char* b);
void* fn_1_6EE4(void* g, char* name);
s32 fn_1_1796E8(void* a);
u32 fn_1_179734(void* a);
u8 fn_1_17A090(void* reader, s32 row, s32 col);
char* fn_1_179A40(void* reader, s32 row, s32 col);
u8 fn_1_179E94(void* reader, s32 row, s32 col);
s32 fn_1_179780(void* reader, s32 row, s32 col);
void fn_1_179630(void* reader, s32 flags);
void* fn_1_7EEF4(void* pool, char* s, s32 flag);
s32 fn_1_83F34(s32 obj, void* alloc, s32 count);
}

extern "C" void fn_1_86344(void* self) {
    Strings* str = &lbl_1_data_F0D0;
    void* csv = fn_1_6EE4(lbl_1_bss_E78, str->file);
    s32 row = 1;
    s32 first = 0;
    s32 last = 0;
    s32 rows = fn_1_1796E8(csv);
    s32 count = 0;
    for (; row < rows; row++) {
        if (fn_1_17A090(csv, row, 0)) {
            char* s = fn_1_179A40(csv, row, 0);
            if (s != 0 && fn_8003D81C(s, str->begin) == 0) {
                first = row + 1;
            } else if (s != 0 && fn_8003D81C(s, str->end) == 0) {
                last = row;
                break;
            } else if (s != 0) {
                count++;
            }
        }
    }
    void* alloc = FIELD(void*, self, 0);
    FIELD(void*, self, 0xc) = ((Allocator*)alloc)->alloc(count << 4);
    alloc = FIELD(void*, self, 0);
    s32 bits = (s32)((Allocator*)alloc)->alloc(0xc);
    if (bits != 0) {
        bits = fn_1_83F34(bits, FIELD(void*, self, 0), count);
    }
    FIELD(s32, self, 0x10) = bits;
    s32 off = 0;
    FIELD(s32, self, 0x14) = count;
    for (s32 r = first; r < last; r++) {
        if (fn_1_17A090(csv, r, 0)) {
            void* s = fn_1_7EEF4(FIELD(void*, self, 8), fn_1_179A40(csv, r, 0), 0);
            FIELD(void*, FIELD(u8*, self, 0xc), off) = s;
            s = fn_1_7EEF4(FIELD(void*, self, 8), fn_1_179A40(csv, r, 1), 0);
            FIELD(void*, FIELD(u8*, self, 0xc), off + 4) = s;
            s = fn_1_7EEF4(FIELD(void*, self, 8), fn_1_179A40(csv, r, 2), 0);
            FIELD(void*, FIELD(u8*, self, 0xc), off + 8) = s;
            if (fn_1_179734(csv) >= 4) {
                u8 flag = 0;
                if (!fn_1_179E94(csv, r, 3) && fn_1_179780(csv, r, 3) != 0) {
                    flag = 1;
                }
                FIELD(u8*, self, 0xc)[off + 0xc] = flag;
            }
            off += 0x10;
        }
    }
    fn_1_179630(csv, -1);
    void* owner = FIELD(void*, csv, 0);
    ((Allocator*)owner)->release(csv);
}
