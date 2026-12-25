// ig unit .text 0x8002E808-0x8002F86C: text parser of the settings files (sections of
// "name = value" entries with an optional condition) and the classes it builds.
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"

struct StringBuf : public igObject {
    char* str;  /* +0x08 */
    igU32 len;  /* +0x0C */
};

struct Parser {
    igU8 _00[0x2C];
    igS32 line;  /* +0x2C */
    igU8 _30[4];
    char* cur;   /* +0x34 */
};

struct PtrList : public igObject {
    igS32 count;     /* +0x08 */
    igS32 capacity;  /* +0x0C */
    void** data;     /* +0x10 */
};

/* 0xC bytes, vtable at +8 */
struct Entry {
    StringBuf* name;
    StringBuf* value;
    void* vtable;
};

struct Section {
    igS32 refs;
    void* vtable;    /* +0x04 */
    PtrList* list;   /* +0x08 */
    StringBuf* name; /* +0x0C */
};

struct Document {
    igS32 refs;
    void* vtable;       /* +0x04 */
    igS32 arg;          /* +0x08 */
    StringBuf* name;    /* +0x0C */
    PtrList* list;      /* +0x10 */
    igS32 type;         /* +0x14 */
    StringBuf* cond;    /* +0x18 */
};

typedef void (*DeleteFn)(void* self, int flag);

extern "C" {
extern unsigned char __ctype_map[256];
extern char* const lbl_801E6414[3];
extern char lbl_801F3830[];
extern char lbl_801F3878[];
extern char lbl_801F3884[];
extern char lbl_801F388C[];
extern char lbl_801F3894[];
extern char lbl_801F389C[];
extern char lbl_801F38A8[];
extern char lbl_801F38B4[];
extern char lbl_801F38C0[];
extern char* lbl_801FC674;

int sscanf(const char* str, const char* fmt, ...);
unsigned long strlen(const char* s);
int strcmp(const char* a, const char* b);
void* fn_80006E4C(igU32 size);
void fn_80006E00(void* p);
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
igS32 fn_80028AD4(void* pool);
igS32 fn_8003D81C(const void* a, const void* b);
int fn_8003D900(const char* a, const char* b, int n);
void* fn_8005A8B4(void* self);
StringBuf* fn_8006AF4C(void* pool);
void fn_8006A538(StringBuf* self, const char* src, igU32 len);
void fn_8006A5D0(StringBuf* self, const char* src);
igU8 fn_8006A894(StringBuf* self, igU8* out);
Entry* fn_8002E250(Parser* parser);

void fn_8002E808(Parser* p);
void fn_8002E854(Parser* p, char* str);
bool fn_8002E8C0(Parser* p, StringBuf** out);
bool fn_8002E954(Parser* p, StringBuf** out);
bool fn_8002E9F4(Parser* p, igS32* out);
bool fn_8002EF00(Parser* p, StringBuf** out);
bool fn_8002F248(void* self, const char* a, int op, const char* b);
bool fn_8002F2F8(void* self, int x, int op, int y);
bool fn_8002F358(void* self, int op, float x, float y);
bool fn_8002F3BC(void* self, igU8 a, int op, igU8 b);
Entry* fn_8002F418(Entry* e);
}

/* Retail calls the small functions of this unit instead of inlining them. */
#pragma auto_inline off

static inline const char* cstr(StringBuf* s) {
    return s->str ? s->str : lbl_801FC674;
}

static inline void append(PtrList* list, void* value) {
    igS32 n = list->count;
    if (n < list->capacity)
        list->count = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    list->data[n] = value;
}

extern "C" void fn_8002E808(Parser* p) {
    while (__ctype_map[(unsigned char)*p->cur] & 6) {
        if (*p->cur == '\n')
            p->line++;
        p->cur++;
    }
}

extern "C" void fn_8002E854(Parser* p, char* str) {
    int i = strlen(str) - 1;
    char* c = str + i;
    while (i >= 0 && (__ctype_map[(unsigned char)*c] & 6)) {
        *c = 0;
        i--;
        c--;
    }
}

extern "C" bool fn_8002E8C0(Parser* p, StringBuf** out) {
    char buf[0x1000];
    bool result = false;
    fn_8002E808(p);
    if (sscanf(p->cur, lbl_801F3830, buf) == 1) {
        p->cur += strlen(buf);
        *out = fn_8006AF4C(fn_8005A8B4(p));
        fn_8006A5D0(*out, buf);
        result = true;
    }
    return result;
}

extern "C" bool fn_8002E954(Parser* p, StringBuf** out) {
    char buf[0x1000];
    bool result = false;
    fn_8002E808(p);
    if (sscanf(p->cur, lbl_801F3878, buf) == 1) {
        p->cur += strlen(buf);
        fn_8002E854(p, buf);
        *out = fn_8006AF4C(fn_8005A8B4(p));
        fn_8006A5D0(*out, buf);
        result = true;
    }
    return result;
}

extern "C" bool fn_8002E9F4(Parser* p, igS32* out) {
    char buf[0x1000];
    bool result = false;
    fn_8002E808(p);
    if (sscanf(p->cur, lbl_801F3884, buf) == 1) {
        p->cur += strlen(buf);
        for (int i = 0; i < 3; i++) {
            if (strcmp(buf, lbl_801E6414[i]) == 0) {
                *out = i;
                result = true;
                break;
            }
        }
    }
    return result;
}

extern "C" bool fn_8002EAA8(Parser* p, Section* sec) {
    StringBuf* name = 0;
    StringBuf* value = 0;
    StringBuf* cond = 0;
    igS32 type = 0;
    fn_8002E808(p);
    if (fn_8002EF00(p, &cond)) {
        fn_8006A538(sec->name, cstr(cond), cond->len);
        cond->release();
        cond = 0;
    }
    fn_8002E808(p);
    if (*p->cur != '{')
        return false;
    p->cur++;
    fn_8002E808(p);
    while (*p->cur != '}' && *p->cur != 0) {
        if (!fn_8002E8C0(p, &name))
            return false;
        if (!fn_8002E9F4(p, &type)) {
            name->release();
            name = 0;
            return false;
        }
        if (!fn_8002E954(p, &value)) {
            name->release();
            name = 0;
            return false;
        }
        fn_8002E808(p);
        Entry* e = (Entry*)fn_80006E4C(0xC);
        if (e)
            e = fn_8002F418(e);
        fn_8006A538(e->name, cstr(name), name->len);
        fn_8006A538(e->value, cstr(value), value->len);
        append(sec->list, e);
        name->release();
        name = 0;
        value->release();
        value = 0;
    }
    if (*p->cur != '}')
        return false;
    p->cur++;
    return true;
}

extern "C" bool fn_8002ED64(Parser* p, Document* doc) {
    igS32 type = 0;
    StringBuf* name = 0;
    fn_8002EF00(p, &doc->cond);
    if (!fn_8002E9F4(p, &type))
        return false;
    doc->type = type;
    if (!fn_8002E954(p, &name))
        return false;
    fn_8006A538(doc->name, cstr(name), name->len);
    name->release();
    name = 0;
    fn_8002E808(p);
    if (*p->cur != '{')
        return false;
    p->cur++;
    fn_8002E808(p);
    while (*p->cur != '}' && *p->cur != 0) {
        Entry* e = fn_8002E250(p);
        if (!e)
            break;
        append(doc->list, e);
        fn_8002E808(p);
    }
    if (*p->cur != '}')
        return false;
    p->cur++;
    return true;
}

extern "C" bool fn_8002EF00(Parser* p, StringBuf** out) {
    fn_8002E808(p);
    if (*p->cur != '(')
        return false;
    p->cur++;
    if (!fn_8002E8C0(p, out))
        return false;
    fn_8002E808(p);
    p->cur++;
    return true;
}

extern "C" int fn_8002EF8C(void* self, int c) {
    switch (c) {
    case 8:
    case 10:
        return 1;
    case 11:
        return 2;
    case 12:
        return 3;
    default:
        return 0;
    }
}

extern "C" bool fn_8002EFD4(void* self, int type, const char* a, int op, const char* b) {
    switch (type) {
    case 1: {
        int x = 0;
        int y = 0;
        if (sscanf(a, lbl_801F388C, &x) != 1)
            return false;
        if (sscanf(b, lbl_801F388C, &y) != 1)
            return false;
        return fn_8002F2F8(self, x, op, y);
    }
    case 2: {
        float x = 0.0f;
        float y = 0.0f;
        if (sscanf(a, lbl_801F3894, &x) != 1)
            return false;
        if (sscanf(b, lbl_801F3894, &y) != 1)
            return false;
        return fn_8002F358(self, op, x, y);
    }
    case 3: {
        igU8 x = 0;
        igU8 y = 0;
        StringBuf* s = fn_8006AF4C(fn_8005A8B4(self));
        fn_8006A5D0(s, a);
        if (!fn_8006A894(s, &x)) {
            if (s)
                s->release();
            return false;
        }
        fn_8006A5D0(s, b);
        if (!fn_8006A894(s, &y)) {
            if (s)
                s->release();
            return false;
        }
        bool result = fn_8002F3BC(self, x, op, y);
        if (s)
            s->release();
        return result;
    }
    default:
        return fn_8002F248(self, a, op, b);
    }
}

extern "C" bool fn_8002F248(void* self, const char* a, int op, const char* b) {
    switch (op) {
    case 0:
        return fn_8003D81C(a, b) == 0;
    case 1:
        return fn_8003D900(a, b, strlen(b)) == 0;
    case 2:
        return fn_8003D81C(a, b) != 0;
    default:
        return false;
    }
}

extern "C" bool fn_8002F2F8(void* self, int x, int op, int y) {
    switch (op) {
    case 0:
        return x == y;
    case 1:
        return x >= y;
    case 2:
        return x != y;
    default:
        return false;
    }
}

extern "C" bool fn_8002F358(void* self, int op, float x, float y) {
    switch (op) {
    case 0:
        return x == y;
    case 1:
        return x >= y;
    case 2:
        return x != y;
    default:
        return false;
    }
}

extern "C" bool fn_8002F3BC(void* self, igU8 a, int op, igU8 b) {
    switch (op) {
    case 0:
        return a == b;
    case 2:
        return a != b;
    case 1:
    default:
        return false;
    }
}

extern "C" Entry* fn_8002F418(Entry* e) {
    e->vtable = lbl_801F38B4;
    e->name = fn_8006AF4C(0);
    e->value = fn_8006AF4C(0);
    return e;
}

extern "C" Entry* fn_8002F468(Entry* e, short flag) {
    if (e) {
        e->vtable = lbl_801F38B4;
        e->name->release();
        e->name = 0;
        e->value->release();
        e->value = 0;
        if (flag > 0)
            fn_80006E00(e);
    }
    return e;
}

extern "C" Section* fn_8002F510(Section* s) {
    s->vtable = lbl_801F38C0;
    s->refs = 1;
    s->vtable = lbl_801F38A8;
    s->list = (PtrList*)fn_80028AD4(0);
    s->name = fn_8006AF4C(0);
    return s;
}

extern "C" Section* fn_8002F574(Section* s, short flag) {
    if (s) {
        s->vtable = lbl_801F38A8;
        for (int i = 0; i < s->list->count; i++) {
            Entry* e = (Entry*)s->list->data[i];
            if (e)
                (*(DeleteFn**)((char*)e + 8))[2](e, 1);
            PtrList* list = s->list;
            if (list->count != 0 && i >= 0 && i < list->count)
                list->data[i] = 0;
        }
        s->list->release();
        s->list = 0;
        s->name->release();
        s->name = 0;
        if (s)
            s->vtable = lbl_801F38C0;
        if (flag > 0)
            fn_80006E00(s);
    }
    return s;
}

extern "C" Document* fn_8002F6A0(Document* d, igS32 arg) {
    d->vtable = lbl_801F38C0;
    d->refs = 0;
    d->vtable = lbl_801F389C;
    d->arg = arg;
    d->type = 0;
    d->cond = 0;
    d->name = fn_8006AF4C(0);
    d->list = (PtrList*)fn_80028AD4(0);
    return d;
}

extern "C" Document* fn_8002F710(Document* d, short flag) {
    if (d) {
        d->vtable = lbl_801F389C;
        d->name->release();
        d->name = 0;
        if (d->cond) {
            d->cond->release();
            d->cond = 0;
        }
        for (int i = 0; i < d->list->count; i++) {
            Section* s = (Section*)d->list->data[i];
            if (s)
                (*(DeleteFn**)((char*)s + 4))[2](s, 1);
            PtrList* list = d->list;
            if (list->count != 0 && i >= 0 && i < list->count)
                list->data[i] = 0;
        }
        d->list->release();
        d->list = 0;
        if (d)
            d->vtable = lbl_801F38C0;
        if (flag > 0)
            fn_80006E00(d);
    }
    return d;
}
