// REL unit .text 0x235898..0x235E14: fn_1_235898 tears down the
// list at +0x28 through fn_1_235AC0 then the fn_1_234A24 chain;
// fn_1_235974 forwards to fn_1_235D3C when the registry lookup
// succeeds; fn_1_2359C8 collects the first fn_1_235D3C result
// over matching registry items; fn_1_235AC0 removes an entry
// and re-registers its items on the global list;
// fn_1_235C98/fn_1_235CC4 index/search the list; fn_1_235D04
// forwards through slot 0x24; fn_1_235D3C unregisters an entry
// and appends a fresh list entry for it.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;

extern void* lbl_1_bss_60E68;
extern char lbl_1_data_33F40[];

struct Vec8 {
    u32 cap;
    u32 size;
    u32* begin;
};

extern "C" {
void* fn_1_235898(void* arg0, s16 arg1);
s32 fn_1_235974(void* arg0, void* arg1, void* name);
s32 fn_1_2359C8(void* arg0, s32 arg1, void* arg2, u8 arg3);
void fn_1_235AC0(void* arg0, s32 arg1);
s32 fn_1_235C98(void* arg0, s32 arg1);
void* fn_1_235CC4(void* arg0, u32 arg1);
void fn_1_235D04(s32 arg0, void* arg1, void* obj);
s32 fn_1_235D3C(void* arg0, void* arg1);
void* fn_1_234A24(void* arg0, s16 flag);
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_236A84(void* listObj, s32 n, int elem);
void* fn_1_236D64(int size, int align);
void* fn_1_2351FC(void* arg0, void* arg1);
s32 fn_1_231290(void* self, u32 key);
char* fn_1_23147C(void* self, u32 key, s32 index);
char* fn_1_231510(void* self, void* item);
char* fn_1_2312F0(void* self, u32 key, void* name, u8 flag);
s32 fn_8003D900(const char* a, const char* b, int n);
int strncmp(const char* a, const char* b, u32 n);
u32 strlen(const char* s);
void fn_1_2921A8(void* obj, int zero);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(Vec8* v, u32* pos, u32 n, u32* value);
void* fn_1_97CE0(void* p, void* q);
}

static inline s32 findInWordList(char* list, void* key) {
    s32 count = *(s32*)(list + 0x20);
    s32 i = 0;
    s32 off = 0;
    while (count > 0) {
        if (*(void**)(*(char**)(list + 0x1C) + off) == key) {
            return i;
        }
        i++;
        off += 4;
        count--;
    }
    return -1;
}

extern "C" void* fn_1_235898(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_33F40;
        while (*(s32*)(arg0 + 0x2C) != 0) {
            fn_1_235AC0(arg0_, 0);
        }
        u32 cap = *(u32*)(arg0 + 0x30);
        if ((cap & 0x80000000) == 0) {
            fn_1_236F64(*(void**)(arg0 + 0x28), cap * 4, 4);
        }
        *(void**)(arg0 + 0x28) = 0;
        *(s32*)(arg0 + 0x2C) = 0;
        *(u32*)(arg0 + 0x30) = 0x80000000;
        if (arg0 + 0x28 != 0) {
            u32 cap2 = *(u32*)(arg0 + 0x30);
            if ((cap2 & 0x80000000) == 0) {
                fn_1_236F64(*(void**)(arg0 + 0x28), cap2 * 4, 4);
            }
        }
        fn_1_234A24(arg0_, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0x11);
        }
    }
    return arg0_;
}

extern "C" s32 fn_1_235974(void* arg0, void* arg1, void* name) {
    char* item = fn_1_2312F0(lbl_1_bss_60E68, (u32)arg1, name, 1);
    if (item != 0) {
        return fn_1_235D3C(arg0, item);
    }
    return -1;
}

extern "C" s32 fn_1_2359C8(void* arg0, s32 arg1, void* arg2, u8 arg3) {
    void* global = lbl_1_bss_60E68;
    s32 result = -1;
    s32 i = 0;
    while (i < fn_1_231290(global, (u32)arg1)) {
        char* item = fn_1_23147C(global, (u32)arg1, i);
        char* name = fn_1_231510(global, item);
        int match;
        if (arg3 != 0) {
            match = fn_8003D900(name, (const char*)arg2, (int)strlen((const char*)arg2)) == 0;
        } else {
            match = strncmp(name, (const char*)arg2, strlen((const char*)arg2)) == 0;
        }
        if (match) {
            s32 r = fn_1_235D3C(arg0, item);
            if (result == -1) {
                result = r;
            }
        }
        i++;
    }
    return result;
}

extern "C" void fn_1_235AC0(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    s32 off = arg1 * 4;
    char* entry = *(char**)(*(char**)(arg0 + 0x28) + off);
    char* entry94 = *(char**)(entry + 0x94);
    if (entry != 0) {
        ((void (**)(void*, int))*(void**)entry)[8 / 4](entry, 1);
    }
    s32 newCount = *(s32*)(arg0 + 0x2C) - 1;
    *(s32*)(arg0 + 0x2C) = newCount;
    *(void**)(*(char**)(arg0 + 0x28) + off) =
        *(void**)(*(char**)(arg0 + 0x28) + newCount * 4);
    *(s32*)(entry94 + 0x28) = 0;
    if ((*(u8*)(entry94 + 0x18) & 0x80) == 0) {
        ((void (**)(void*, int))*(void**)entry94)[0x24 / 4](entry94, 0);
    }
    fn_1_2921A8(entry94, 0);
    char* list = *(char**)((char*)lbl_1_bss_60E68 + 0x74);
    s32 i = 0;
    s32 ioff = 0;
    while (i < *(s32*)(entry94 + 0x28C)) {
        char* item = *(char**)(*(char**)(entry94 + 0x290) + ioff);
        if (findInWordList(list, item) == -1) {
            char* key = list != 0 ? list + 8 : (char*)0;
            if (fn_1_2A6C20(item, key) == 0) {
                u32 local[2];
                local[0] = (u32)key;
                local[1] = 0;
                fn_1_231E50((Vec8*)(item + 8),
                            (u32*)(*(char**)(item + 0x10) + *(s32*)(item + 0xC) * 8), 1,
                            local);
            }
            s32 count = *(s32*)(list + 0x20);
            if (count == (s32)(*(u32*)(list + 0x24) & 0x7FFFFFFF)) {
                s32 grow = count != 0 ? count * 2 : 1;
                fn_1_236A84(list + 0x1C, grow, 4);
            }
            s32 oldCount = *(s32*)(list + 0x20);
            *(s32*)(list + 0x20) = oldCount + 1;
            *(void**)(*(char**)(list + 0x1C) + oldCount * 4) = item;
        }
        i++;
        ioff += 4;
    }
}

extern "C" s32 fn_1_235C98(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg1 < 0 || arg1 >= *(s32*)(arg0 + 0x2C)) {
        return 0;
    }
    return *(s32*)(*(char**)(arg0 + 0x28) + arg1 * 4);
}

extern "C" void* fn_1_235CC4(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    s32 count = *(s32*)(arg0 + 0x2C);
    s32 off = 0;
    while (count > 0) {
        char* entry = *(char**)(*(char**)(arg0 + 0x28) + off);
        if (*(u32*)(entry + 0x94) == arg1) {
            return entry;
        }
        off += 4;
        count--;
    }
    return 0;
}

extern "C" void fn_1_235D04(s32 arg0, void* arg1, void* obj) {
    ((void (**)(void*, void*, s32))*(void**)obj)[0x24 / 4](obj, arg1, arg0);
}

extern "C" s32 fn_1_235D3C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    *(void**)(arg1 + 0x28) = arg0_;
    ((void (**)(void*, int, int))*(void**)arg1)[0x1C / 4](arg1_, 0, 1);
    ((void (**)(void*, int))*(void**)arg1)[0x24 / 4](arg1_, 1);
    fn_1_2921A8(arg1_, 1);
    char* list = *(char**)((char*)lbl_1_bss_60E68 + 0x74);
    s32 i = 0;
    s32 ioff = 0;
    while (i < *(s32*)(arg1 + 0x28C)) {
        char* item = *(char**)(*(char**)(arg1 + 0x290) + ioff);
        s32 idx = findInWordList(list, item);
        s32 count = *(s32*)(list + 0x20);
        if (idx >= 0 && idx < count) {
            char* key = list != 0 ? list + 8 : (char*)0;
            char* p = *(char**)(item + 0x10);
            while (p < *(char**)(item + 0x10) + *(s32*)(item + 0xC) * 8) {
                if (*(void**)p == key) {
                    p = (char*)fn_1_97CE0(item + 8, p);
                } else {
                    p += 8;
                }
            }
            s32 newCount = *(s32*)(list + 0x20) - 1;
            *(s32*)(list + 0x20) = newCount;
            *(void**)(*(char**)(list + 0x1C) + idx * 4) =
                *(void**)(*(char**)(list + 0x1C) + newCount * 4);
        }
        i++;
        ioff += 4;
    }
    void* entry = fn_1_236D64(0xA0, 0);
    *(s32*)((char*)entry + 4) = 0xA0;
    void* newEntry = entry;
    if (entry != 0) {
        newEntry = fn_1_2351FC(entry, arg1_);
    }
    s32 newCount = *(s32*)(arg0 + 0x2C) + 1;
    u32 cap = *(u32*)(arg0 + 0x30) & 0x7FFFFFFF;
    if (cap < (u32)newCount) {
        fn_1_236A84(arg0 + 0x28, newCount * 2, 4);
    }
    *(s32*)(arg0 + 0x2C) = newCount;
    *(void**)(*(char**)(arg0 + 0x28) + (newCount - 1) * 4) = newEntry;
    return newCount - 1;
}
