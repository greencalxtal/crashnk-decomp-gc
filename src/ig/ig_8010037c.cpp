// Engine unit .text 0x8010037C..0x80100884 (6 functions): traversal handlers
// working with the slot manager at host+0x34.
// Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef double f64;

struct M44 {
    float m[4][4];
};

struct Arr {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
};

struct Pool {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
    s32 _14;
};

struct RefObj {
    u8 _00[4];
    s32 _04;
};

struct Matrices {
    u8 _00[0xC];
    M44* _0C;
    u32 _10;
    u32 _14;
};

struct Host {
    u8 _00[0x34];
    void* _34;
    u8 _38[0x48 - 0x38];
    Pool* _48;
    u8 _4C[0xF8 - 0x4C];
    Arr* _F8;
    Arr* _FC;
    u8 _100[0xC];
    Pool* _10C;
};

struct Arg {
    u8 _00[8];
    void* _08;
    u8 _0C[0x14];
    s32 _20;
    u8 _24[4];
    Arr* _28;
};

class Visitor {
public:
    virtual void d08(); virtual void d0C(); virtual void d10(); virtual void d14();
    virtual void d18(); virtual void d1C(); virtual void d20(); virtual void d24();
    virtual void d28(); virtual void d2C(); virtual void d30(); virtual void d34();
    virtual void d38(); virtual void d3C(); virtual void d40(); virtual void d44();
    virtual void d48(); virtual void d4C(); virtual void d50(); virtual void d54();
    virtual void d58(); virtual void d5C(); virtual void d60(); virtual void d64();
    virtual void d68(); virtual void d6C(); virtual void d70(); virtual void d74();
    virtual void d78(); virtual void d7C(); virtual void d80(); virtual void d84();
    virtual void d88(); virtual void d8C(); virtual void d90(); virtual void d94();
    virtual void d98(); virtual void d9C(); virtual void dA0();
    virtual void vA4(void* host); // +0xA4
    virtual void dA8();
    virtual void vAC(s32 mode);   // +0xAC
};

class Node {
public:
    virtual void d08(); virtual void d0C(); virtual void d10(); virtual void d14();
    virtual void d18(); virtual void d1C(); virtual void d20(); virtual void d24();
    virtual void d28(); virtual void d2C(); virtual void d30(); virtual void d34();
    virtual void d38(); virtual void d3C(); virtual void d40(); virtual void d44();
    virtual void d48(); virtual void d4C(); virtual void d50(); virtual void d54();
    virtual void d58(); virtual void d5C(); virtual void d60(); virtual void d64();
    virtual void d68(); virtual void d6C(); virtual void d70();
    virtual void v74(M44* m); // +0x74
};

class TimeSource {
public:
    virtual void d08(); virtual void d0C(); virtual void d10(); virtual void d14();
    virtual void d18(); virtual void d1C(); virtual void d20(); virtual void d24();
    virtual void d28(); virtual void d2C(); virtual void d30(); virtual void d34();
    virtual void d38(); virtual void d3C(); virtual void d40(); virtual void d44();
    virtual void d48(); virtual void d4C(); virtual void d50(); virtual void d54();
    virtual void d58();
    virtual s64 v5C(); // +0x5C: nanoseconds
};

extern "C" {
extern void* lbl_80239590;
extern f64 lbl_801E7B70;
void fn_80093924();
void fn_800895E8();
void fn_800590E4(void* object);
void* fn_8005A688(void* self, u32 bytes, u32 align);
void fn_8005A814(void* self, void* block);
void fn_800A67F4(M44* out, M44* a, M44* b);
void fn_800A6E3C(M44* dst, M44* src);
void fn_800F77D4(void* mgr, void* elem);
void fn_800F787C(void* mgr, void* elem);
void fn_800F791C(void* mgr, void* meta);
void fn_800FD8AC(void* self, void* key, void* value);
void* fn_800FD9FC(void* self, void* key);
void* fn_800FDBB0(void* self, void* key);
s32 fn_800FEF38(void* host, void* arg);
void fn_8012E2EC(void* pool, void* callback);
RefObj* fn_8012F210(void* arg, f64 time);
s32 fn_80136080(void* self, void* value);
s32 fn_801362B8(void* a, void* b);
}

static inline void* poolTake(Pool* pool, void* callback) {
    if (pool->_14 >= pool->_08)
        fn_8012E2EC(pool, callback);
    s32 index = pool->_14;
    pool->_14 = index + 1;
    return pool->_10[index];
}

static inline void* element(void** data, s32 index) {
    return data[index];
}

static inline M44* lastMatrices(Arr* stack) {
    s32 count = stack->_08;
    if (count > 0)
        return (M44*)element(stack->_10, count - 1);
    return 0;
}

struct ObjRef {
    RefObj* p;
    ObjRef(RefObj* object) : p(object) {
        if (p)
            p->_04++;
    }
    ~ObjRef() {
        if (p) {
            p->_04--;
            if ((p->_04 & 0x7FFFFF) == 0)
                fn_800590E4(p);
        }
    }
};

extern "C" s32 fn_8010037C(void* host, Visitor* visitor) {
    visitor->vAC(0);
    visitor->vA4(host);
    return 0;
}

extern "C" s32 fn_801003E4(void* host, Visitor* visitor) {
    visitor->vAC(1);
    visitor->vA4(host);
    return 0;
}

extern "C" s32 fn_8010044C(Host* host, Arg* arg) {
    Pool* pool = host->_48;
    void* mgr = host->_34;
    Node* node = (Node*)poolTake(pool, fn_80093924);
    M44* matrices = lastMatrices(host->_F8);
    s32 index = arg->_20;
    if (matrices == 0)
        return 0;
    if (index < 0)
        return 0;
    M44 m;
    fn_800A67F4(&m, &matrices[index], matrices);
    node->v74(&m);
    fn_800F77D4(mgr, node);
    s32 result = fn_801362B8(host, arg);
    fn_800F791C(mgr, lbl_80239590);
    s32 ret = 0;
    if (result == 2)
        ret = 2;
    return ret;
}

extern "C" s32 fn_80100574(Host* host, Arg* arg) {
    Pool* pool = host->_10C;
    void* mgr = host->_34;
    Matrices* out = (Matrices*)poolTake(pool, fn_800895E8);
    M44* matrices = lastMatrices(host->_FC);
    u32 count = arg->_28->_08;
    if (count > out->_14) {
        if (out->_0C)
            fn_8005A814(out, out->_0C);
        out->_0C = (M44*)fn_8005A688(out, count * sizeof(M44), 0x10);
        out->_14 = count;
    }
    out->_10 = count;
    M44* dst = out->_0C;
    for (s32 i = 0; i < arg->_28->_08; i++) {
        fn_800A6E3C(dst, &matrices[((s32*)arg->_28->_10)[i]]);
        dst++;
    }
    fn_800F77D4(mgr, out);
    s32 result = fn_800FEF38(host, arg);
    fn_800F787C(mgr, out);
    s32 ret = 0;
    if (result == 2)
        ret = 2;
    return ret;
}

extern "C" s32 fn_801006D0(void* host, Arg* arg) {
    void* value = fn_800FDBB0(host, arg->_08);
    s32 result;
    if (value) {
        fn_800FD8AC(host, arg->_08, 0);
        result = fn_80136080(host, value);
        fn_800FD9FC(host, arg->_08);
    } else {
        result = fn_801362B8(host, arg);
    }
    return result;
}

extern "C" s32 fn_80100758(TimeSource* host, void* arg) {
    s64 time = host->v5C();
    f64 seconds = (f64)(time / 1000000000LL) + (f64)(time % 1000000000LL) / lbl_801E7B70;
    ObjRef ref(fn_8012F210(arg, seconds));
    if (ref.p == 0)
        return 0;
    return fn_80136080(host, ref.p);
}
