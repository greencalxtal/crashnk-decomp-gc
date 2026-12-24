// REL unit .text 0xA20F8-0xA2378: fn_1_A20F8 (release the entry table),
// fn_1_A2194 (count and index the entries of a source), fn_1_A22D8 (walk the
// rows of a source and hand matching names to fn_1_A3600).

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define FIELD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

typedef void* (*VFnA)(void*, void*);
typedef void (*VFnV)(void*, void*);

extern "C" {
void fn_1_A34C4(void* ent);
void fn_1_179780(void* reader, s32 row, s32 col);
u32 fn_1_1796E8(void* src);
u8 fn_1_179E94(void* src, u32 index, s32 arg);
void fn_1_A3448(void* ent, void* src, u32 index);
u32 fn_1_A35BC(void* ent, void* src, u32 start);
void fn_1_179B38(void* src, s32 line, s32 column, char* out, s32 size);
void* fn_1_A2378(void* manager, const char* name);
u32 fn_1_A3600(void* group, void* src, u32 start);
void fn_80006E00(void* p);
}

extern "C" void* fn_1_A20F8(void* self, s32 flag) {
    if (self != 0) {
        if (FIELD(void*, self, 8) != 0) {
            u32 off = 0;
            for (u32 i = 0; i < FIELD(u32, self, 4); i++, off += 0x58) {
                fn_1_A34C4((u8*)FIELD(void*, self, 8) + off);
            }
            VCALL(VFnV, *(void**)self, 0x2c)(*(void**)self, FIELD(void*, self, 8));
        }
        if ((s16)flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_A2194(void* self, void* src) {
    fn_1_179780(src, 0, 0);
    for (u32 k = 2; k < fn_1_1796E8(src); k++) {
        if (!fn_1_179E94(src, k, 0)) {
            FIELD(u32, self, 4) += 1;
        }
    }
    u32 n = FIELD(u32, self, 4);
    FIELD(void*, self, 8) = VCALL(VFnA, *(void**)self, 0x1c)(*(void**)self, (void*)(n * 0x58));
    u32 r27 = 2;
    u32 off = 0;
    for (u32 i = 0; i < FIELD(u32, self, 4); i++, off += 0x58) {
        while (fn_1_179E94(src, r27, 0)) {
            r27++;
        }
        fn_1_A3448((u8*)FIELD(void*, self, 8) + off, src, r27);
        FIELD(void*, (u8*)FIELD(void*, self, 8) + off, 0) = FIELD(void*, self, 0);
        r27++;
    }
    u32 prev = 2;
    off = 0;
    for (u32 i = 0; i < FIELD(u32, self, 4); i++, off += 0x58) {
        prev = fn_1_A35BC((u8*)FIELD(void*, self, 8) + off, src, prev);
    }
}

extern "C" void fn_1_A22D8(void* self, void* src) {
    char buf8[0x100];
    fn_1_179780(src, 0, 0);
    u32 k = 2;
    while (k < fn_1_1796E8(src)) {
        fn_1_179B38(src, k, 0, buf8, 0x100);
        void* g = fn_1_A2378(self, buf8);
        if (g != 0) {
            k = fn_1_A3600(g, src, k);
        } else {
            k++;
        }
    }
}
