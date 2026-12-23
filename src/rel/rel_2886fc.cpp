// Only .text 0x2886FC..0x2887BC; the neighbours live in other units.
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

extern "C" s32 fn_1_2887BC(void* arg0_);

extern "C" s32 fn_1_2887CC(void* arg0_, s32 idx);

extern "C" s32 fn_1_2887FC(void* arg0, void* arg1, s32 arg2,
                           s32 arg3);

extern "C" void fn_1_288848(void* arg0_, void* arg1_, s32 arg2,
                            s32 arg3);

extern "C" void fn_1_28890C(void* arg0_, void* arg1_);
