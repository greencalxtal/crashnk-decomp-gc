// REL unit .text 0x2886FC..0x2889D8 region:
// fn_1_2886FC appends (arg1,arg2) to the list at
// arg0+0x74 via fn_1_2890C4, rebuilds it with
// fn_1_288BF8, and when fn_1_2A6C20(arg1,arg0)==0
// appends a record built from arg0 to arg1+8 via
// fn_1_231E50 (the record word at +4 is the retail
// uninitialized stack word masked with 0x100 and its
// top byte zeroed). fn_1_2887BC returns
// *(arg0+0x24)+*(arg0+0x78); fn_1_2887CC indexes the
// +0x28 array or the +0x7C array of 8-byte records.
// fn_1_2887FC dispatches to fn_1_288524/fn_1_288848
// on (arg2,arg3)==(0,1)/(1,1), returning 0.
// fn_1_288848 unlinks arg1 from arg0's list and
// arg0 from arg1's list. fn_1_28890C notifies each
// list item through slot 0x1C with the fn_1_288638
// context and stores arg1's pair into the item.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef void (*Slot50Fn)(void* self, void* arg);
typedef void (*Slot1CFn)(void* self, void* ctx, void* pair,
                         void* base);

extern "C" {
void fn_1_2886FC(void* arg0, void* arg1, s32 arg2);
s32 fn_1_2887BC(void* arg0);
s32 fn_1_2887CC(void* arg0, s32 idx);
s32 fn_1_2887FC(void* arg0, void* arg1, s32 arg2, s32 arg3);
void fn_1_288848(void* arg0, void* arg1, s32 arg2, s32 arg3);
void fn_1_28890C(void* arg0, void* arg1);

void fn_1_2890C4(void* vec, void* pos, s32 one, void* pair);
void fn_1_288BF8(void* begin, void* end);
s32 fn_1_2A6C20(void* arg1, void* arg0);
void fn_1_231E50(void* vec, void* pos, s32 one, void* rec);
void* fn_1_288638(void* p);
void fn_1_288524(void* arg0, void* arg1, s32 arg2, s32 arg3);
void fn_1_288FB0(void* vec);
void* fn_1_97CE0(void* vec, void* pos);
void* fn_1_2AA8D0();
}

extern "C" void fn_1_2886FC(void* arg0_, void* arg1, s32 arg2) {
    char* arg0 = (char*)arg0_;
    void* pair[2];
    pair[0] = arg1;
    pair[1] = (void*)arg2;
    fn_1_2890C4(arg0 + 0x74,
                *(char**)(arg0 + 0x7C) +
                    *(s32*)(arg0 + 0x78) * 8,
                1, pair);
    fn_1_288BF8(*(void**)(arg0 + 0x7C),
                *(char**)(arg0 + 0x7C) +
                    *(s32*)(arg0 + 0x78) * 8);
    if (fn_1_2A6C20(arg1, arg0_) == 0) {
        struct Rec {
            void* p;
            u32 w;
        };
        Rec rec;
        rec.p = arg0_;
        rec.w = (rec.w & 0xFF000000u) | 0x100;
        ((u8*)&rec.w)[3] = 0;
        fn_1_231E50((char*)arg1 + 8,
                    *(char**)((char*)arg1 + 0x10) +
                        *(s32*)((char*)arg1 + 0xC) * 8,
                    1, &rec);
    }
}

extern "C" s32 fn_1_2887BC(void* arg0_) {
    char* arg0 = (char*)arg0_;
    return *(s32*)(arg0 + 0x24) + *(s32*)(arg0 + 0x78);
}

extern "C" s32 fn_1_2887CC(void* arg0_, s32 idx) {
    char* arg0 = (char*)arg0_;
    s32 base = *(s32*)(arg0 + 0x24);
    if (idx < base) {
        return *(s32*)(*(char**)(arg0 + 0x28) + idx * 4);
    }
    return *(s32*)(*(char**)(arg0 + 0x7C) + (idx - base) * 8);
}

extern "C" s32 fn_1_2887FC(void* arg0, void* arg1, s32 arg2,
                           s32 arg3) {
    if (arg3 == 1) {
        if (arg2 == 1) {
            fn_1_288848(arg0, arg1, arg2, arg3);
        } else if (arg2 == 0) {
            fn_1_288524(arg0, arg1, arg2, arg3);
        }
    }
    return 0;
}

extern "C" void fn_1_288848(void* arg0_, void* arg1_, s32 arg2,
                            s32 arg3) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    void* p;
    void* end;
    (void)arg2;
    (void)arg3;
    p = *(void**)(arg0 + 0x7C);
    end = (char*)p + *(s32*)(arg0 + 0x78) * 8;
    while (p != end) {
        if (*(void**)p == arg1_) {
            fn_1_288FB0(arg0 + 0x74);
            break;
        }
        p = (char*)p + 8;
    }
    fn_1_288BF8(*(void**)(arg0 + 0x7C),
                *(char**)(arg0 + 0x7C) +
                    *(s32*)(arg0 + 0x78) * 8);
    p = *(void**)(arg1 + 0x10);
    while (1) {
        end = *(char**)(arg1 + 0x10) +
              *(s32*)(arg1 + 0xC) * 8;
        if (!((char*)p < end)) {
            break;
        }
        if (*(void**)p == arg0_) {
            p = fn_1_97CE0(arg1 + 8, p);
        } else {
            p = (char*)p + 8;
        }
    }
}

extern "C" void fn_1_28890C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    void* ctx = fn_1_288638(arg0_);
    u32 i;
    if (*(u8*)(arg0 + 0x6C) == 0) {
        ((Slot50Fn*)(*(char**)arg0_))[20](arg0_,
                                          fn_1_2AA8D0());
    }
    for (i = 0; i < (u32)*(s32*)(arg0 + 0x78); i++) {
        char* item = *(char**)(*(char**)(arg0 + 0x7C) + i * 8);
        void* pair[2];
        pair[0] = *(void**)(arg1 + 0);
        pair[1] = *(void**)(arg1 + 4);
        ((Slot1CFn*)(*(char**)item))[7](
            item, ctx, pair, *(void**)(arg0 + 0x7C));
        *(void**)(item + 0x14) = *(void**)(arg1 + 0);
        *(f32*)(item + 0x18) = *(f32*)(arg1 + 4);
    }
}
