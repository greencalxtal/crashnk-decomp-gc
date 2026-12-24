// REL unit .text 0x865AC..0x8683C (fn_1_865AC, fn_1_866AC): table walk over the
// 16-byte entries at obj+0xc (count at obj+0x14); name lookups against the
// global at lbl_1_bss_1ED2C choose one of three label strings.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" char lbl_1_data_F0D0[];
extern "C" void* lbl_1_bss_1ED2C;

extern "C" u8 fn_1_84000(void* obj, int index);
extern "C" void fn_1_84040(void* obj, int index);
extern "C" void* fn_1_831A8(void* obj);
extern "C" void* fn_1_4C084(void* msg);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_87758(void* a, u8* b);
extern "C" u8 fn_1_23F260(void* name, s32 limit);
extern "C" void fn_1_80114(void* sink, const char* text);

// 16-byte entries at obj+0xc, count at obj+0x14.
struct Entry {
    void* key;
    void* soundA;
    void* soundB;
    u8 flag;
};

struct Table {
    u8 pad00[0xc];
    Entry* entries;
    void* bits;
    s32 count;

    s32 find(void* name) {
        for (s32 i = 0; i < count; i++) {
            if (fn_8003D81C(name, entries[i].key) == 0) return i;
        }
        return -1;
    }
};

extern "C" void fn_1_865AC(Table* self) {
    char* F = lbl_1_data_F0D0;
    for (s32 i = 0; i < self->count; i++) {
        if (fn_1_84000(self->bits, i)) continue;
        void* lang = fn_1_831A8(lbl_1_bss_1ED2C);
        char* label = F + 0xf0;
        if (fn_8003D81C(lang, fn_1_4C084(F + 0xf4)) == 0) {
            label = F + 0x100;
        } else if (fn_8003D81C(lang, fn_1_4C084(F + 0x104)) == 0) {
            label = F + 0x10c;
        }
        u8 buf[0x50];
        fn_1_13A2DC(buf, 0x50, F + 0x110, self->entries[i].key, label);
        fn_1_87758(*(void**)((char*)lbl_1_bss_1ED2C + 0x38), buf);
    }
}

extern "C" s32 fn_1_866AC(Table* self, void* name) {
    char* F = lbl_1_data_F0D0;
    s32 idx = self->find(name);
    if (idx == -1) return 0;

    void* lang = fn_1_831A8(lbl_1_bss_1ED2C);
    char* label = F + 0xf0;
    // Retail leaves the sound uninitialised (caller's r28) when neither
    // language name matches.
    void* sound;
#ifdef PORT
    sound = 0;
#endif
    if (fn_8003D81C(lang, fn_1_4C084(F + 0xf4)) == 0) {
        label = F + 0x100;
        sound = self->entries[idx].soundA;
    } else if (fn_8003D81C(lang, fn_1_4C084(F + 0x104)) == 0) {
        label = F + 0x10c;
        sound = self->entries[idx].soundB;
    }

    s32 ret = 0;
    if (fn_1_84000(self->bits, idx) || self->entries[idx].flag) {
        fn_1_84040(self->bits, idx);
        fn_1_23F260(sound, 0xbb8);
        ret = 1;
    }

    u8 buf[0x50];
    fn_1_13A2DC(buf, 0x50, F + 0x110, self->entries[idx].key, label);
    fn_1_80114(lbl_1_bss_1ED2C, (const char*)buf);
    return ret;
}
