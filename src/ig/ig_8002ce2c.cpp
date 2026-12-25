// ig unit .text 0x8002CE2C-0x8002DEF8

#include "ig/ig_driver_db.h"

extern "C" {
extern char lbl_801F3800[]; /* "drivers.ini" */
extern char lbl_801F380C[]; /* "r" */
unsigned long strlen(const char* s);
StrList* fn_8006C650(void* pool);
void fn_800296AC(StrList* list, const igStringRef* text);
igS32 fn_8002973C(StrList* list, const igStringRef* key, igS32 start);
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
igDataList* fn_80028AD4(void* pool);
void* fn_80039850(void* pool);
struct Dir* fn_8003A77C(void* pool);
char* fn_8001D248(igContext* ctx);
char* fn_8001D250(igContext* ctx);
void fn_8006A628(StringBuf* self);
void* fn_8002E250(DriverDb* db);
void fn_8002E038(DriverDb* db, File* file);
igU8 fn_8002E0EC(StringBuf* out);
igU8 fn_8002E118(StringBuf* out);
igU8 fn_8002E144(StringBuf* out);
void fn_8002D680(char** out, StrList* list, igS32 index);
}

struct Dir : public igObject {
    char* path; /* +0x08 */
    virtual Held<StringBuf> join(const char* name); /* +0x50 */
};

/* Element of the list given to fn_8002D6AC. */
struct Setting : public igObject {
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void apply(DriverDb* db); /* +0x60 */
};

struct Str : public igStringRef {
    Str() {}
    Str(const char* text) { _p = intern(text); }
};

/* Interned strings are reference counted in the word before the text. */
static inline void addRefStr(char* p) {
    if (p)
        ((igStringHeader*)(p - 8))->count++;
}

static inline void releaseStr(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

template <class T>
static inline void assign(igRef<T>& ref, T* value) {
    if (value)
        value->addRef();
    if (ref._p)
        ref._p->release();
    ref._p = value;
}

#pragma auto_inline off

extern "C" void fn_8002CE2C(DriverDb* self, igS32 index, const char* src) {
    fn_8006A5D0((StringBuf*)self->values->_data[index], src);
}

extern "C" const char* fn_8002CE60(DriverDb* self, igS32 index) {
    return cstr((StringBuf*)self->values->_data[index]);
}

extern "C" void fn_8002CE8C(DriverDb* self, int index, const char* name, const char* value) {
    igRef<StrList> names;
    igRef<StrList> texts;
    if (!self->names->_data[index]) {
        void* pool = fn_8005A8B4(self);
        if (names._p)
            names._p->release();
        names._p = fn_8006C650(pool);
        pool = fn_8005A8B4(self);
        if (texts._p)
            texts._p->release();
        texts._p = fn_8006C650(pool);
        setAt(self->names, index, names._p);
        setAt(self->texts, index, texts._p);
    } else {
        assign(names, (StrList*)self->names->_data[index]);
        assign(texts, (StrList*)self->texts->_data[index]);
    }
    igS32 i;
    {
        Str key(name);
        i = fn_8002973C(names._p, &key, 0);
    }
    if (i >= 0) {
        Str text(value);
        StrList* list = texts._p;
        if (list->count != 0 && i >= 0 && i < list->count) {
            char** data = list->data;
            addRefStr(text._p);
            releaseStr(data[i]);
            data[i] = text._p;
        }
    } else {
        {
            Str key(name);
            fn_800296AC(names._p, &key);
        }
        Str text(value);
        fn_800296AC(texts._p, &text);
    }
}

extern "C" const char* fn_8002D3C8(DriverDb* self, igS32 index, const char* name) {
    igRef<StrList> names;
    igRef<StrList> texts;
    if (!self->names->_data[index])
        return 0;
    assign(names, (StrList*)self->names->_data[index]);
    assign(texts, (StrList*)self->texts->_data[index]);
    igS32 i;
    {
        Str key(name);
        i = fn_8002973C(names._p, &key, 0);
    }
    if (i >= 0) {
        Str text;
        fn_8002D680(&text._p, texts._p, i);
        return text._p;
    }
    return 0;
}

extern "C" void fn_8002D680(char** out, StrList* list, igS32 index) {
    *out = list->data[index];
    addRefStr(*out);
}

extern "C" void fn_8002D6AC(DriverDb* self, igDataList* settings) {
    Held<StringBuf> s;
    s._p = fn_8006AF4C(fn_8005A8B4(self));
    if (fn_8002E0EC(s._p))
        fn_8002CE2C(self, 0, cstr(s._p));
    if (fn_8002E118(s._p))
        fn_8002CE2C(self, 6, cstr(s._p));
    if (fn_8002E144(s._p))
        fn_8002CE2C(self, 7, cstr(s._p));
    if (!settings || !settings->_count)
        return;
    for (igS32 i = 0; i < settings->_count; i++)
        ((Setting*)settings->_data[i])->apply(self);
}

/* Loads `name` (default drivers.ini), looking also under `dir` and the
 * context's two data directories. */
extern "C" bool fn_8002D828(DriverDb* self, const char* name, const char* dirName) {
    Str path(name);
    if (!path._p || !strlen(path._p)) {
        char* p = intern(lbl_801F3800);
        releaseStr(path._p);
        path._p = p;
    }
    void* pool = fn_8005A8B4(self);
    if (self->file)
        self->file->release();
    self->file = (File*)fn_80039850(pool);
    void* opened = self->file->open(path._p, lbl_801F380C);
    if (!opened) {
        if (!dirName || !strlen(dirName))
            dirName = fn_8001D248(lbl_802329D0);
        if (dirName && strlen(dirName)) {
            Held<Dir> dir;
            dir._p = fn_8003A77C(fn_8005A8B4(self));
            char* p = intern(dirName);
            releaseStr(dir._p->path);
            dir._p->path = p;
            Held<StringBuf> full(dir._p->join(path._p));
            opened = self->file->open(cstr(full._p), lbl_801F380C);
        }
    }
    if (!opened) {
        Held<Dir> dir;
        dir._p = fn_8003A77C(fn_8005A8B4(self));
        char* p = intern(fn_8001D250(lbl_802329D0));
        releaseStr(dir._p->path);
        dir._p->path = p;
        Held<StringBuf> full(dir._p->join(path._p));
        opened = self->file->open(cstr(full._p), lbl_801F380C);
    }
    if (!opened) {
        if (self->file)
            self->file->release();
        self->file = 0;
        return false;
    }
    fn_8006A5D0(self->path, *(const char**)((char*)opened + 0xC));
    fn_8002E038(self, self->file);
    self->file->close();
    if (self->file)
        self->file->release();
    self->file = 0;
    return true;
}

extern "C" void fn_8002DD64(DriverDb* self) {
    fn_8006A628(self->text);
}

/* Parses the loaded text into a list of blocks. */
extern "C" igDataList* fn_8002DD88(DriverDb* self) {
    igDataList* list = fn_80028AD4(fn_8005A8B4(self));
    self->line = 1;
    self->cur = (char*)cstr(self->text);
    void* block;
    do {
        block = fn_8002E250(self);
        if (block) {
            igS32 n = list->_count;
            if (n < list->_capacity)
                list->_count = n + 1;
            else
                fn_800282F4(list, n + 1, 4);
            list->_data[n] = block;
        }
    } while (block);
    return list;
}

typedef void (*DeleteFn)(void* self, int flag);

extern "C" void fn_8002DE3C(DriverDb* self, igDataList* list) {
    for (igS32 i = 0; i < list->_count; i++) {
        void* block = list->_data[i];
        if (block)
            (*(DeleteFn**)((char*)block + 4))[2](block, 1);
        if (list->_count != 0 && i >= 0 && i < list->_count)
            list->_data[i] = 0;
    }
    list->release();
}
