// Engine unit .text 0x8006EB30..0x8006EF34: stream seek/read helpers
// (5 functions) over an object with a vtable. fn_8006EB30 seeks by a signed
// offset (retrying at 0 when the position method fails); fn_8006EC24 resolves
// a position and adjusts it; fn_8006EDF4 reads a range into a result;
// fn_8006EED8 reads one byte; fn_8006EF14 returns a global pointer unless it
// is -1. Reconstructed from the retail disassembly; every call's arguments
// were traced in the asm.
#include "ig/ig_types.h"

extern "C" {
extern void* lbl_801FCD60;
extern void* lbl_802339D8;
extern void* lbl_802339DC;
}

typedef void* (*Fn30)(void*);
typedef int (*Fn28)(void*, void*, int);
typedef void (*Fn2C)(void* out, void* self, void* pos, int count);
typedef int (*Fn54)(void*);
typedef int (*Fn54b)(void*, void*, int);
typedef void* (*Fn74)(void*, int);
typedef void* (*Fn58)(void*, int);
typedef void (*Fn50)(void* out, void* self, int kind, void* pos, int count);
typedef void (*Fn78)(void* out, void* self, igU32 start, igU32 count);

static void* call30(void* o) {
    void** vt = *(void***)o;
    return ((Fn30)vt[0x30 / 4])(o);
}
static int call28(void* o, void* pos, int off) {
    void** vt = *(void***)o;
    return ((Fn28)vt[0x28 / 4])(o, pos, off);
}
static void call2C(void* out, void* o, void* pos, int count) {
    void** vt = *(void***)o;
    ((Fn2C)vt[0x2C / 4])(out, o, pos, count);
}
static int call54(void* o) {
    void** vt = *(void***)o;
    return ((Fn54)vt[0x54 / 4])(o);
}
static int call54b(void* o, void* a, int b) {
    void** vt = *(void***)o;
    return ((Fn54b)vt[0x54 / 4])(o, a, b);
}
static void* call74(void* o, int n) {
    void** vt = *(void***)o;
    return ((Fn74)vt[0x74 / 4])(o, n);
}
static void* call58(void* o, int n) {
    void** vt = *(void***)o;
    return ((Fn58)vt[0x58 / 4])(o, n);
}
static void call50(void* out, void* o, int kind, void* pos, int count) {
    void** vt = *(void***)o;
    ((Fn50)vt[0x50 / 4])(out, o, kind, pos, count);
}
static void call78(void* out, void* o, igU32 start, igU32 count) {
    void** vt = *(void***)o;
    ((Fn78)vt[0x78 / 4])(out, o, start, count);
}

extern "C" void fn_8006EB30(void* self, igS32 offset) {
    if (offset > 0) {
        void* pos = call30(self);
        if (call28(self, pos, offset) == -1)
            call28(self, 0, offset);
    } else if (offset < 0) {
        igU32 out[4];
        void* pos = call30(self);
        call2C(out, self, (char*)pos + offset, -offset);
        call30(self);
    } else {
        call30(self);
    }
}

extern "C" void* fn_8006EC24(void* self, void* pos, int count) {
    void* result = (void*)-1;
    if (pos == 0) {
        result = call58(self, count);
        if (result == (void*)-1)
            result = call74(self, count);
    } else if ((call54(self) & 0xFF) != 0) {
        result = pos;
    } else {
        void* cur = call30(self);
        if (cur == pos) {
            result = call74(self, count);
            if (result != pos && result != (void*)-1) {
                call74(self, -count);
                result = (void*)-1;
            }
        } else if ((igU32)pos <= (igU32)cur) {
            igU32 end = (igU32)pos + count;
            if ((char*)end > (char*)cur) {
                if ((call54b(self, pos, (char*)cur - (char*)pos) & 0xFF) != 0) {
                    igU32 rest = end - (igU32)cur;
                    result = call74(self, rest);
                    if (result != pos && result != (void*)-1) {
                        call74(self, -rest);
                        result = (void*)-1;
                    }
                }
            }
        }
    }
    if (result != (void*)-1) {
        igU32 out[4];
        call50(out, self, 3, result, count);
    }
    return result;
}

extern "C" void fn_8006EDF4(void* out, void* stream, igU32 start, igU32 count) {
    if (call30(stream) == (void*)(start + count)) {
        void* r = call74(stream, -count);
        if (r == (void*)-1) {
            *(void**)out = lbl_802339DC;
            return;
        }
        igU32 tmp[4];
        call50(tmp, stream, 0, r, count);
        *(void**)out = lbl_802339D8;
    } else {
        call78(out, stream, start, count);
    }
}

extern "C" int fn_8006EED8(void* self) {
    int r = (int)call74(self, 0);
    return r == 0 ? -1 : r;
}

extern "C" void* fn_8006EF14() {
    void* p = *(void**)lbl_801FCD60;
    if (p == (void*)-1)
        return 0;
    return p;
}
