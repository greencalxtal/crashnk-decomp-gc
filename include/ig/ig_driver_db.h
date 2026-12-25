#ifndef IG_DRIVER_DB_H
#define IG_DRIVER_DB_H

/* Driver database (drivers.ini) and its parser, src/ig/ig_8002c*..ig_8002e170.
 * Retail names unknown; layouts are read from the retail code. */

#include "ig/ig_object.h"
#include "ig/ig_list.h"

struct StringBuf : public igObject {
    char* str; /* +0x08 */
    igU32 len; /* +0x0C */
};

/* List of interned strings. */
struct StrList : public igObject {
    igS32 count;    /* +0x08 */
    igS32 capacity; /* +0x0C */
    char** data;    /* +0x10 */
};

/* Releases on scope exit; unlike igRef it has no constructors, as retail
 * stores the pointer without clearing or re-counting it. */
template <class T>
struct Held {
    Held() {}
    T* _p;
    ~Held() { if (_p) _p->release(); }
};

struct File : public igObject {
    virtual void v18();
    virtual void v19();
    virtual void* open(const char* path, const char* mode); /* +0x58 */
    virtual void close();                                   /* +0x5C */
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual int readChar(); /* +0x78 */
};

struct DriverDb : public igObject {
    igDataList* values; /* +0x08: StringBuf per setting */
    igDataList* names;  /* +0x0C: StrList per setting */
    igDataList* texts;  /* +0x10: StrList per setting */
    void* overrides;    /* +0x14 */
    igS32 overrideId;   /* +0x18 */
    igS32 mode;         /* +0x1C */
    File* file;         /* +0x20 */
    StringBuf* path;    /* +0x24 */
    StringBuf* text;    /* +0x28 */
    igS32 line;         /* +0x2C */
    igU8 verbose;       /* +0x30 */
    char* cur;          /* +0x34 */
};

extern "C" {
extern char* lbl_801FC674; /* empty string */
extern void* lbl_802333A8; /* string table */
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
char* fn_800468DC(void* table, const char* text);
void* fn_8005A8B4(void* self);
StringBuf* fn_8006AF4C(void* pool);
void fn_8006A5D0(StringBuf* self, const char* src);
}

static inline const char* cstr(StringBuf* s) {
    return s->str ? s->str : lbl_801FC674;
}

static inline char* intern(const char* text) {
    if (!text)
        return 0;
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C(v);
        lbl_802333A8 = (void*)v;
    }
    return fn_800468DC(lbl_802333A8, text);
}

/* List store: takes a reference for the new element, drops the old one. */
static inline void setAt(igDataList* list, igS32 i, igObject* value) {
    if (value)
        value->addRef();
    igObject* old = (igObject*)list->_data[i];
    if (old)
        old->release();
    if (list->_count != 0 && i >= 0 && i < list->_count)
        list->_data[i] = value;
}

#endif /* IG_DRIVER_DB_H */
