// Engine unit .text 0x8006A9A4..0x8006AE68: string-buffer formatting helpers
// (6 functions). fn_8006A9A4 picks one of four format strings and appends it;
// fn_8006A9FC is the varargs entry, fn_8006AA88 formats into a 2 KB buffer and
// appends; fn_8006AB14 trims trailing path separators; fn_8006ABB8 formats a
// substring of the buffer; fn_8006AC88 interns a path list and re-splits a
// path. Reconstructed from the retail disassembly; every call's arguments
// were traced in the asm.
#include "ig/ig_types.h"
#include "sdk/msl/stdarg.h"

struct StrObj {
    void* vt;  // 0
    int ref;   // 4
};

struct StrBuf {
    void* vt;   // 0
    int unk4;   // 4
    char* buf;  // 8
    igU32 len;  // 0xC
};

struct StrList {
    int unk0;     // 0
    int unk4;     // 4
    int count;    // 8
    int unkC;     // 0xC
    void** items; // 0x10
};

extern "C" {
extern char lbl_801FC670[];
extern char* lbl_801FC674;
extern void* lbl_802333A8;
void* fn_80046988(igU32 size);
void* fn_8004679C(void* mem);
void* fn_800468DC(void* table, void* key);
void fn_8006BD54(void* p, void* chunk);
void fn_800590E4(void* p);
void fn_8006A5D0(void* self, const char* str);
void fn_8006A66C(void* self, const char* src, igU32 start, igU32 count);
void fn_8006A538(void* self, const char* src, igU32 count);
void* fn_8005A8B4(void*);
void* fn_8006AF4C(void*);
char* fn_8005A858(void* self, void* p);
void fn_800296AC(void* list, void** item);
void* fn_8004B2E0(void* p);
igS32 vsprintf(char* buf, const char* fmt, va_list args);
igU32 strlen(const char* s);
}

static void ensureTable() {
    if (lbl_802333A8 == 0) {
        void* mem = fn_80046988(16);
        lbl_802333A8 = mem ? fn_8004679C(mem) : 0;
    }
}

static void releaseStr(void* s) {
    StrObj* h = (StrObj*)((char*)s - 8);
    if (--h->ref == 0)
        fn_8006BD54(h->vt, h);
}

extern "C" void fn_8006A9A4(void* self, igU32 a, igU32 b) {
    const char* fmt;
    if (b & 0xFF)
        fmt = (a & 0xFF) ? lbl_801FC670 + 0x18 : lbl_801FC670 + 0x20;
    else
        fmt = (a & 0xFF) ? lbl_801FC670 + 0x28 : lbl_801FC670 + 0x30;
    fn_8006A5D0(self, fmt);
}

extern "C" igU32 fn_8006AA88(void* self, const char* fmt, va_list args) {
    char buf[2048];
    igS32 n = vsprintf(buf, fmt, args);
    if (n > 0x7FF)
        n = -1;
    else
        fn_8006A538(self, buf, (igU32)n);
    if (n < 0)
        fn_8006A538(self, buf, 0x7FF);
    else
        fn_8006A538(self, buf, (igU32)n);
    return (igU32)n;
}

extern "C" igU32 fn_8006A9FC(void* self, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    igU32 n = fn_8006AA88(self, fmt, args);
    va_end(args);
    return n;
}

extern "C" void fn_8006AB14(StrBuf* self) {
    char* base = self->buf;
    if (base == 0)
        return;
    char* p = base + self->len;
    while (--p > base) {
        signed char c = *p;
        if (c == '\\' || c == '/') {
            *p = 0;
            fn_8006A5D0(self, base);
            break;
        }
    }
    if (p == self->buf)
        fn_8006A5D0(self, lbl_801FC674);
}

extern "C" int fn_8006ABB8(StrBuf* self, igU32 index, igU32 len) {
    igU32 size = self->len;
    if (index > size - 1 || index + len > size)
        return 0;
    void* tmp = fn_8006AF4C(fn_8005A8B4(self));
    char* base = self->buf;
    fn_8006A5D0(tmp, base + index + len);
    fn_8006A66C(tmp, base, 0, index);
    void* s = *(void**)((char*)tmp + 8);
    if (s == 0)
        s = lbl_801FC674;
    fn_8006A5D0(self, (const char*)s);
    if (tmp != 0) {
        int ref = *(int*)((char*)tmp + 4) - 1;
        *(int*)((char*)tmp + 4) = ref;
        if ((ref & 0x7FFFFF) == 0)
            fn_800590E4(tmp);
    }
    return 1;
}

extern "C" void fn_8006AC88(StrBuf* self, int sep, StrList* list) {
    igU32 n = list->count;
    int off = 0;
    for (igU32 i = 0; i < n; i++) {
        ensureTable();
        char* items = (char*)list->items;
        void* s = fn_800468DC(lbl_802333A8, 0);
        void* old = *(void**)(items + off);
        if (old != 0)
            releaseStr(old);
        *(void**)((char*)list->items + off) = s;
        off += 4;
    }
    list->count = 0;
    if (self->buf != 0) {
        char* base = fn_8005A858(self, self->buf);
        signed char c = (signed char)sep;
        for (igU32 i = 0; i < self->len; i++) {
            if (c == (signed char)base[i])
                base[i] = 0;
        }
        char* p = base;
        char* end = base + self->len;
        while (p < end) {
            void* s;
            if (p == 0)
                s = 0;
            else {
                ensureTable();
                s = fn_800468DC(lbl_802333A8, p);
            }
            fn_800296AC(list, &s);
            if (s != 0)
                releaseStr(s);
            p += strlen(p) + 1;
        }
        fn_8004B2E0(base);
    }
}
