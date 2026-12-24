// main_rel unit .text 0x8A61C-0x8A878 (fn_1_8A61C, fn_1_8A6C8, fn_1_8A810)
// fn_1_8A61C and fn_1_8A6C8 open readers through fn_1_6EE4 and fill the
// object's int tables; fn_1_8A810 stores its list and clears the tables.
typedef unsigned char u8;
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
extern char lbl_1_data_F7E0[];
void* fn_1_8AC04();
void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
void* fn_1_6EE4(void* g, void* name);
s32 fn_1_179780(void* reader, s32 row, s32 col);
void fn_1_179B38(void* reader, s32 row, s32 col, char* out, s32 size);
void fn_1_179630(void* reader, s32 flags);
s32 fn_1_81224(char* s);  // retail reads only r3; r4/r5 are not inputs
}

extern "C" void fn_1_8A61C(void* self, void* name) {
    void* g = lbl_1_bss_E78;
    void* p = fn_1_8AC04();
    fn_1_6DD8(g, p, name, 0, 0, 0, 0, 0, 0);
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_F7E0, name, 0, 0, 0, 0, 0, 0);
    FLD(self, 0x8, u8) = 1;
}

extern "C" void fn_1_8A6C8(void* self) {
    void* p = fn_1_8AC04();
    Reader* r = (Reader*)fn_1_6EE4(lbl_1_bss_E78, p);
    for (s32 i = 0; i < 8; i++) {
        FLD(self, 0x1C + 4 * i, s32) = fn_1_179780(r, i + 10, 0);
    }
    fn_1_179630(r, -1);
    r->handler->v2C(r);

    Reader* r2 = (Reader*)fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_F7E0);
    char buf[0x20];
    for (s32 j = 0; j < 3; j++) {
        for (s32 k = 0; k < 4; k++) {
            fn_1_179B38(r2, j + 10, k, buf, 0x20);
            FLD(self, 0xD0 + 4 * j + 12 * k, s32) = fn_1_81224(buf);
        }
    }
    fn_1_179630(r2, -1);
    r2->handler->v2C(r2);
    FLD(self, 0x9, u8) = 1;
}

// Copies the n-entry list src to +0x10, clears the 26 counters at +0x3C and
// the bookkeeping words at +0xA4, +0xC4, +0xC8, +0xCC.
extern "C" void fn_1_8A810(void* self, s32 arg4, s32 n, s32* src) {
    FLD(self, 0xC, s32) = n - 1;
    FLD(self, 0xCC, s32) = n;
    for (s32 i = 0; i < n; i++) {
        FLD(self, 0x10 + 4 * i, s32) = src[i];
    }
    for (s32 i = 0; i < 26; i++) {
        FLD(self, 0x3C + 4 * i, s32) = 0;
    }
    FLD(self, 0xA4, s32) = 0;
    FLD(self, 0xC4, s32) = -1;
    FLD(self, 0xC8, s32) = arg4;
}
