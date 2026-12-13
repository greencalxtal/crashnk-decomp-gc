// REL unit .text 0x213220..0x213A70: emitter-group init
// (fn_1_213220) and teardown (fn_1_213380), flag setters
// (fn_1_213410/fn_1_213450), the refcounted creators
// (fn_1_213578/fn_1_213748/fn_1_213888/fn_1_2139AC), the list
// lookup (fn_1_213A6C) and the global registration
// (fn_1_213ACC). Creator contexts come from
// fn_1_20EDE0/fn_1_210314/fn_1_210C8C/fn_1_20FCB8/fn_1_20F870
// applied to fn_8005A8B4(arg); fn_80057B94 takes the created
// object plus a second pointer. Names are local placeholders:
// only offsets, slots and call targets are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern void* lbl_1_data_30708;
extern void* lbl_1_bss_5D550;
extern float lbl_1_rodata_176F0;

extern "C" {
void fn_800590E4(void* obj);
void* fn_8005A8B4(void* obj);
void fn_80058A38(void* obj);
void fn_80057B94(void* obj, void* arg);
void fn_8005B960(void* obj);
void fn_800288A4(void* list, s32 idx);
void fn_800286D8(void* list, s32 idx, s32 one, void** slot);
s32 fn_800289FC(void* list, void** slot, void* cmp);
s32 fn_80028924(void* list, s32* key, void* cmp);
void* fn_1_20EDE0(void* ctx);
void* fn_1_20F870(void* ctx);
void* fn_1_20FCB8(void* ctx);
void* fn_1_210314(void* ctx);
void* fn_1_210C8C(void* ctx);
u8 fn_1_214034(void* item);
void fn_1_2142D0(void* item);
void fn_1_214858(void);
void fn_1_214888(void);
void fn_1_214A84(void* obj, f32 scale);
void fn_1_214D54(s32 arg, void* obj);
}

struct RefObj {
    void* vt;   // +0x00
    s32 refs;   // +0x04
};

static inline void refInc(RefObj* p) {
    if (p != 0) {
        p->refs++;
    }
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void refAssign(RefObj** slot, RefObj* val) {
    refInc(val);
    refRelease(*slot);
    *slot = val;
}

extern "C" s32 fn_1_213220(void* arg0_) {
    char* arg0 = (char*)arg0_;
    void* ctx = fn_8005A8B4(arg0_);
    refRelease(*(RefObj**)(arg0 + 0x14));
    *(void**)(arg0 + 0x14) = fn_1_20EDE0(ctx);
    fn_80057B94(*(void**)(arg0 + 0x14), lbl_1_data_30708);
    char* list = *(char**)(arg0 + 0x1C);
    s32 count = *(s32*)(list + 8);
    for (s32 i = 0; i < count; i++) {
        RefObj* created = (RefObj*)fn_1_210314(fn_8005A8B4(arg0_));
        *(s32*)((char*)created + 0x0C) = i;
        RefObj* temp = created;
        refInc(temp);
        char* lst = *(char**)(arg0 + 0x1C);
        RefObj* old = *(RefObj**)(*(char**)(lst + 0x10) + i * 4);
        refRelease(old);
        if (*(s32*)(lst + 8) != 0 && i >= 0 && i < *(s32*)(lst + 8)) {
            *(void**)(*(char**)(lst + 0x10) + i * 4) = created;
        }
        refRelease(temp);
    }
    *(s32*)(arg0 + 8) = (*(s32*)(arg0 + 8) & (s32)~1) | 1;
    return 1;
}

extern "C" void fn_1_213380(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(s32*)(arg0 + 8) &= (s32)~1;
    fn_8005B960(*(void**)(arg0 + 0x1C));
    void* obj = *(void**)(arg0 + 0x14);
    if (obj != 0) {
        ((void (**)(void*))*(void**)obj)[0x40 / 4](obj);
    }
    refRelease(*(RefObj**)(arg0 + 0x14));
    *(void**)(arg0 + 0x14) = 0;
    fn_8005B960(*(void**)(arg0 + 0x18));
}

extern "C" void fn_1_213410(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(s32*)(arg0 + 8) = (*(s32*)(arg0 + 8) & (s32)~2) | 2;
    void* obj = *(void**)(arg0 + 0x10);
    ((void (**)(void*))*(void**)obj)[0x50 / 4](obj);
}

extern "C" void fn_1_213450(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_214A84(*(void**)(arg0 + 0x14), lbl_1_rodata_176F0);
    char* list = *(char**)(arg0 + 0x24);
    s32 count = *(s32*)(list + 8);
    for (s32 i = 0; i < count; i++) {
        if (fn_1_214034(*(void**)(*(char**)(list + 0x10) + i * 4)) == 0) {
            char* lst = *(char**)(arg0 + 0x24);
            refRelease(*(RefObj**)(*(char**)(lst + 0x10) + i * 4));
            fn_800288A4(lst, i);
            i--;
            *(void**)(*(char**)(lst + 0x10) + *(s32*)(lst + 8) * 4) = 0;
            count = *(s32*)((char*)*(char**)(arg0 + 0x24) + 8);
        }
    }
    char* list1C = *(char**)(arg0 + 0x1C);
    s32 count1C = *(s32*)(list1C + 8);
    for (s32 i = 0; i < count1C; i++) {
        fn_1_2142D0(*(void**)(*(char**)(list1C + 0x10) + i * 4));
    }
    void* obj = *(void**)(arg0 + 0x10);
    ((void (**)(void*))*(void**)obj)[0x54 / 4](obj);
    *(s32*)(arg0 + 8) &= (s32)~2;
}

extern "C" void fn_1_213578(void** out, void* arg1, s32 arg2, u8 arg3, s32 arg4, s32 arg5, void* arg6_, void* arg7_) {
    RefObj* created = (RefObj*)fn_1_210C8C(fn_8005A8B4(arg1));
    char* obj = (char*)created;
    *(s32*)(obj + 0x18) = (*(s32*)(obj + 0x18) & (s32)~1) | arg3;
    *(s32*)(obj + 0x18) = (*(s32*)(obj + 0x18) & (s32)~2) | ((arg4 * 2) & 0x1FE);
    *(s32*)(obj + 0x18) = (*(s32*)(obj + 0x18) & (s32)~4) | ((arg5 * 4) & 0x3FC);
    refAssign((RefObj**)(obj + 8), (RefObj*)arg6_);
    refAssign((RefObj**)(obj + 0x48), (RefObj*)arg7_);
    u8 ok = ((u8 (**)(void*, s32))*(void**)created)[0x54 / 4](created, arg2);
    if (ok == 0) {
        *out = 0;
    } else {
        *out = created;
    }
    refInc(*(RefObj**)out);
    refRelease(created);
}

extern "C" void fn_1_213748(void** out, void* arg1, s32 arg2, void* arg3_) {
    RefObj* created = (RefObj*)fn_1_20FCB8(fn_8005A8B4(arg1));
    refAssign((RefObj**)((char*)created + 8), (RefObj*)arg3_);
    u8 ok = ((u8 (**)(void*, s32))*(void**)created)[0x50 / 4](created, arg2);
    if (ok == 0) {
        *out = 0;
    } else {
        *out = created;
    }
    refInc(*(RefObj**)out);
    refRelease(created);
}

extern "C" void* fn_1_213888(void* arg0_, void* arg1, s32 arg2) {
    char* arg0 = (char*)arg0_;
    RefObj* created = (RefObj*)fn_1_20EDE0(fn_8005A8B4(arg0_));
    fn_80057B94(created, arg1);
    if (arg2 == 0) {
        void* old14 = *(void**)(arg0 + 0x14);
        if (old14 != 0) {
            ((void (**)(void*))*(void**)old14)[0x40 / 4](old14);
        }
        RefObj* temp = created;
        refInc(temp);
        refRelease(*(RefObj**)(arg0 + 0x14));
        *(void**)(arg0 + 0x14) = created;
        refRelease(temp);
        return created;
    }
    fn_1_214D54(arg2, created);
    refRelease(created);
    return created;
}

extern "C" void* fn_1_2139AC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    RefObj* created = (RefObj*)fn_1_20F870(fn_8005A8B4(arg0_));
    fn_80057B94(created, arg1);
    char* list = *(char**)(arg0 + 0x18);
    void* slot = created;
    refInc((RefObj*)slot);
    s32 idx = fn_800289FC(list, &slot, (void*)&fn_1_214858);
    fn_800286D8(list, idx, 1, &slot);
    refRelease(created);
    return created;
}

extern "C" void* fn_1_213A6C(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    s32 key = arg1;
    s32 idx = fn_80028924(*(void**)(arg0 + 0x18), &key, (void*)&fn_1_214888);
    if (idx != -1) {
        return *(void**)(*(char**)(*(char**)(arg0 + 0x18) + 0x10) + idx * 4);
    }
    return 0;
}

extern "C" void fn_1_213ACC(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_80058A38(arg0_);
    lbl_1_bss_5D550 = arg0_;
    RefObj* val = (RefObj*)fn_8005A8B4(arg0_);
    refAssign((RefObj**)(arg0 + 0x20), val);
}
