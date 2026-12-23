// Engine unit .text 0x800FFF84..0x80100118 (2 functions). fn_800FFF84 hands
// the object the current transform of the manager entry combined with the
// matrix at host+0xA4, then the untouched one; fn_801000F4 forwards to
// fn_800A6E3C. Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

struct M44 {
    float m[4][4];
};

struct Meta {
    u8 _00[8];
    s32 _08;
};

struct Arr {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
};

struct Entry {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
    void* _14;
    s32 _18;
};

struct Mgr {
    u8 _00[0x10];
    Arr* _10;
    u8 _14[0x44 - 0x14];
    s32* _44;
};

struct Host {
    u8 _00[0x34];
    Mgr* _34;
    u8 _38[0xA4 - 0x38];
    M44 _A4;
};

class Target {
public:
    virtual void d08(); virtual void d0C(); virtual void d10(); virtual void d14();
    virtual void d18(); virtual void d1C(); virtual void d20(); virtual void d24();
    virtual void d28(); virtual void d2C(); virtual void d30(); virtual void d34();
    virtual void d38(); virtual void d3C(); virtual void d40(); virtual void d44();
    virtual void d48(); virtual void d4C(); virtual void d50(); virtual void d54();
    virtual void d58(); virtual void d5C(); virtual void d60(); virtual void d64();
    virtual void d68(); virtual void d6C(); virtual void d70(); virtual void d74();
    virtual void d78(); virtual void d7C(); virtual void d80(); virtual void d84();
    virtual void v88(M44* m);   // +0x88
    virtual void v8C(void* m);  // +0x8C
};

extern "C" {
extern Meta* lbl_80239590;
void fn_800A67F4(void* out, void* a, void* b);
void fn_800A6E3C(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);
s32 fn_801362B8(void* a, void* b);
}

static inline void* element(void** data, s32 index) {
    return data[index];
}

static inline void* entryValue(Entry* entry) {
    if (entry->_18 >= 0)
        return entry->_10[entry->_18];
    s32 count = entry->_08;
    if (count != 0)
        return element(entry->_10, count - 1);
    return entry->_14;
}

#define mgrEntry(mgr, meta) ((Entry*)(mgr)->_10->_10[(mgr)->_44[(meta)->_08]])

extern "C" s32 fn_800FFF84(Host* host, Target* target) {
    M44 m;
    void* value = entryValue(mgrEntry(host->_34, lbl_80239590));
    fn_800A67F4(&m, (char*)value + 0xC, &host->_A4);
    target->v88(&m);
    value = entryValue(mgrEntry(host->_34, lbl_80239590));
    target->v8C((char*)value + 0xC);
    s32 ret = 0;
    if (fn_801362B8(host, target) == 2)
        ret = 2;
    return ret;
}

extern "C" void fn_801000F4(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    fn_800A6E3C((char*)a0 + 0x60, a1, a2, a3, a4, a5, a6, a7);
}
