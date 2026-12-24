// ig unit .text 0x80022704-0x80022968
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"

extern "C" {
int sprintf(char*, const char*, ...);
igU32 fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
extern void* lbl_802333A8;
}

// Inlined string-pool intern: the pool is created on first use.
static inline char* intern(const char* text) {
    if (!text)
        return 0;
    if (!lbl_802333A8) {
        void* pool = (void*)fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    return fn_800468DC(lbl_802333A8, text);
}

extern "C" {
char* strcpy(char*, const char*);
unsigned long strlen(const char*);
void* fn_8005A648(void* self, igU32 size);
void* fn_8005A6D8(void* self, igS32 count, igS32 elementSize);
void fn_8005A814(void* self, void* block);
extern char lbl_801F14F0[];
extern char lbl_801F14F4[];
}

#define VF(obj, off) ((*(void***)(obj))[(off) / 4])

struct Field {
    void** vtable;  // 0
    igU8 _04[4];
    igS32 offset;   // 8
};

struct FieldList {
    igU8 _00[8];
    igS32 count;   // 8
    igU8 _0C[4];
    Field** data;  // 10
};

struct Meta {
    igU8 _00[0x34];
    FieldList* fields;  // 34
};

typedef Meta* (*MetaFn)(void*);
// Returns a string reference through a hidden pointer.
struct StrResult {
    char* p;
    StrResult() {}
    StrResult(const StrResult& o) : p(o.p) {}
};
typedef StrResult (*ToStringFn)(Field*, igU8*, void*);

static inline void addString(char* s) {
    if (s)
        ((igStringHeader*)(s - 8))->count++;
}

static inline void releaseString(char* s) {
    if (s) {
        igStringHeader* h = (igStringHeader*)(s - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

// Formats every field of the compound as " {  a b c  } ".
extern "C" void fn_80022704(char** out, void* self, igU8* data, void* context) {
    char* open = lbl_801F14F0;
    char* close = lbl_801F14F4;
    FieldList* fields = ((MetaFn)VF(self, 0x50))(self)->fields;
    igS32 count = fields->count;
    char** strings = (char**)fn_8005A6D8(self, count, 4);
    igS32 length = 9;
    for (igS32 i = 0; i < count; i++) {
        Field* f = fields->data[i];
        StrResult s = ((ToStringFn)VF(f, 0xD8))(f, data + f->offset, context);
        addString(s.p);
        releaseString(strings[i]);
        strings[i] = s.p;
        releaseString(s.p);
        length += strlen(strings[i]);
        length++;
    }
    char* buf = (char*)fn_8005A648(self, length);
    strcpy(buf, open);
    char* p = buf + 4;
    buf[3] = ' ';
    for (igS32 j = 0; j < count; j++) {
        strcpy(p, strings[j]);
        p += strlen(strings[j]);
        *p++ = ' ';
    }
    strcpy(p, close);
    char* result = intern(buf);
    fn_8005A814(self, buf);
    *out = result;
    addString(*out);
    releaseString(result);
}
