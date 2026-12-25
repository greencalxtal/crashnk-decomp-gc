// main_rel unit .text 0x7EDF0-0x7F298
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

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

struct Pool {
    Alloc* alloc; // 0x00
    void* vtable; // 0x04
    char* buf;    // 0x08
    char* cur;    // 0x0C
    s32 size;     // 0x10
};

struct Obj {
    Alloc* alloc;  // 0x00
    void* m[15];   // 0x04
    s32 order[8];  // 0x40
    s32 unk60;
    u8 pad64[4];
    u8 unk68;
    u8 pad69[0x1F];
    u8 unk88;
    u8 pad89[0xF];
    u8 unk98;
    u8 pad99[0xF];
    s32 unkA8;
    s32 unkAC;
    u8 unkB0, unkB1, unkB2, unkB3, unkB4, unkB5;
    u8 padB6[2];
    u8 unkB8;
    u8 padB9[0x1F];
    u8 unkD8;
    u8 padD9[0xF];
    u8 unkE8;
    u8 padE9[0xF];
    s32 unkF8;
    s32 unkFC;
    u8 unk100, unk101, unk102, unk103, unk104, unk105;
    u8 pad106[2];
    u8 unk108;
    u8 pad109[0x77];
    u8 unk180, unk181, unk182, unk183, unk184;
    u8 pad185[3];
    s32 unk188;
    s32 unk18C;
    s32 unk190;
    u8 unk194, unk195;
    u8 pad196[2];
    s32 unk198;
    s32 unk19C;
    u8 pad1A0[0x14];
    u8 unk1B4;
    u8 pad1B5[0x1F];
    u8 unk1D4;
    u8 pad1D5[0x23];
    u8 unk1F8;
};

extern "C" char lbl_1_data_EF28[];
extern "C" unsigned long strlen(const char*);
extern "C" char* strcpy(char*, const char*);
extern "C" int strcmp(const char*, const char*);
extern "C" s32 fn_8003D81C(const char* a, const char* b);
extern "C" void* fn_1_83814(Alloc* alloc);
extern "C" void* fn_1_84140(void* self, Alloc* alloc);
extern "C" void* fn_1_844D0(void* self, Alloc* alloc);
extern "C" void* fn_1_84C80(void* self, Alloc* alloc);
extern "C" void* fn_1_85150(Alloc* alloc);
extern "C" void* fn_1_85B34(Alloc* alloc);
extern "C" void* fn_1_86138(Alloc* alloc);
extern "C" void* fn_1_86918(Alloc* alloc);
extern "C" void* fn_1_86C20(Alloc* alloc);
extern "C" void* fn_1_893C8(Alloc* alloc);
extern "C" void* fn_1_897E8(Alloc* alloc);
extern "C" void* fn_1_89C84(Alloc* alloc);
extern "C" void* fn_1_89F7C(Alloc* alloc);
extern "C" void* fn_1_8A2EC(Alloc* alloc);
extern "C" void* fn_1_8A568(Alloc* alloc);
extern "C" char* fn_1_7EF44(Pool* pool, char* s);
extern "C" char* fn_1_7EFC4(Pool* pool, char* s, u8 exact);

extern "C" Pool* fn_1_7EDF0(Alloc* alloc, s32 size) {
    Pool* p = (Pool*)alloc->alloc(0x14);
    if (p) {
        p->alloc = alloc;
        p->vtable = lbl_1_data_EF28;
        p->size = size;
        p->buf = (char*)alloc->alloc(size);
        p->cur = p->buf;
    }
    return p;
}

extern "C" void fn_1_7EE80(Pool* p) {
    Alloc* alloc = p->alloc;
    if (p) {
        p->vtable = lbl_1_data_EF28;
        p->alloc->free(p->buf);
    }
    alloc->free(p);
}

extern "C" char* fn_1_7EEF4(Pool* pool, char* s, s32 exact) {
    char* found = fn_1_7EFC4(pool, s, exact);
    return found ? found : fn_1_7EF44(pool, s);
}

extern "C" char* fn_1_7EF44(Pool* pool, char* s) {
    s32 len = strlen(s);
    char* cur = pool->cur;
    if (cur + len >= pool->buf + pool->size) {
        return pool->buf;
    }
    strcpy(cur, s);
    pool->cur += len + 1;
    return cur;
}

extern "C" char* fn_1_7EFC4(Pool* pool, char* s, u8 exact) {
    for (char* p = pool->buf; p != pool->cur;) {
        s32 len = strlen(p);
        if (exact) {
            if (strcmp(s, p) == 0) {
                return p;
            }
        } else if (fn_8003D81C(s, p) == 0) {
            return p;
        }
        p += len + 1;
    }
    return 0;
}

extern "C" Obj* fn_1_7F068(Obj* self, Alloc* alloc) {
    self->alloc = alloc;
    self->unk60 = -1;
    self->unk68 = 0;
    self->unk98 = 0;
    self->unk88 = 0;
    self->unkAC = 0xE;
    self->unkA8 = -1;
    self->unkB0 = 0;
    self->unkB1 = 0;
    self->unkB2 = 0;
    self->unkB3 = 0;
    self->unkB4 = 0;
    self->unkB5 = 0;
    self->unkB8 = 0;
    self->unkE8 = 0;
    self->unkD8 = 0;
    self->unkFC = 0xE;
    self->unkF8 = -1;
    self->unk100 = 0;
    self->unk101 = 0;
    self->unk102 = 0;
    self->unk103 = 0;
    self->unk104 = 0;
    self->unk105 = 0;
    self->unk180 = 0;
    self->unk181 = 0;
    self->unk182 = 0;
    self->unk183 = 0;
    self->unk184 = 0;
    self->unk188 = 0;
    self->unk18C = -1;
    self->unk190 = -1;
    self->unk194 = 0;
    self->unk195 = 0;
    self->unk198 = 0;
    self->unk19C = 0;
    self->unk1D4 = 0;
    self->unk1F8 = 0;
    self->unk1B4 = 0;

    void* p = alloc->alloc(0xC);
    if (p) {
        p = fn_1_84140(p, alloc);
    }
    self->m[0] = p;
    p = alloc->alloc(0x10);
    if (p) {
        p = fn_1_844D0(p, alloc);
    }
    self->m[1] = p;
    p = alloc->alloc(0x10);
    if (p) {
        p = fn_1_84C80(p, alloc);
    }
    self->m[2] = p;
    self->m[3] = fn_1_85150(alloc);
    self->m[5] = fn_1_85B34(alloc);
    self->m[4] = fn_1_86138(alloc);
    self->m[6] = fn_1_893C8(alloc);
    self->m[7] = fn_1_897E8(alloc);
    self->m[8] = fn_1_89C84(alloc);
    self->m[9] = fn_1_89F7C(alloc);
    self->m[10] = fn_1_8A2EC(alloc);
    self->m[12] = fn_1_83814(alloc);
    self->m[11] = fn_1_8A568(alloc);
    self->m[13] = fn_1_86C20(alloc);
    self->m[14] = fn_1_86918(alloc);
    for (s32 i = 0; i < 8; i++) {
        self->order[i] = i + 1;
    }
    self->unk108 = 0;
    return self;
}
