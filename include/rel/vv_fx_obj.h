#ifndef REL_VV_FX_OBJ_H
#define REL_VV_FX_OBJ_H

// Object model used by the create functions of the VV effect classes
// (REL .text 0x1F295C..0x1F3884): each allocates an instance, reads the word at
// the engine offset lbl_802329D0+0x390 and deletes it again. Names are
// placeholders: only offsets, vtables and call targets are verified.

#pragma always_inline on
#pragma inline_depth(16)

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
void fn_8006BD54(void* p, void* chunk);
}

// Reference counted member handle (count in the low 23 bits of +4).
struct RefT {
    Rt* p;
    // Weak deleting destructor support: never called, must resolve.
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~RefT() {
        Rt* o = p;
        if (o) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

// String handle: the pointer is 8 bytes past a header {data, refcount}.
struct StrFlat {
    char* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~StrFlat() {
        if (p) {
            Rt* h = (Rt*)(p - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
};

struct Glob {
    u8 pad0[0x390];
    s32 off;
};
extern "C" Glob* lbl_802329D0;

struct ObjBase {
    void** vt;
    u32 rc;
    ObjBase() { __ct__8igObjectFv(this); }
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
};

#define VV_CREATE(NAME, TYPE)                                  \
    extern "C" s32 NAME() {                                    \
        TYPE* p = new TYPE;                                    \
        s32 r = *(s32*)((char*)p + lbl_802329D0->off);         \
        delete p;                                              \
        return r;                                              \
    }

#endif
