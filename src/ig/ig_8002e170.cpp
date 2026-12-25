// ig unit .text 0x8002E170-0x8002E808

#include "ig/ig_driver_db.h"

struct PtrList : public igObject {
    igS32 count;    /* +0x08 */
    igS32 capacity; /* +0x0C */
    void** data;    /* +0x10 */
};

struct Entry {
    StringBuf* name;
    StringBuf* value;
};

/* The two block kinds built by the parser (src/ig/ig_8002e808.cpp). */
struct Section {
    igS32 kind; /* 1 */
    void* vtable;
    PtrList* list;   /* +0x08: Entry */
    StringBuf* name; /* +0x0C */
};

struct Document {
    igS32 kind; /* 0 */
    void* vtable;
    igS32 setting;   /* +0x08 */
    StringBuf* value; /* +0x0C */
    PtrList* list;   /* +0x10: blocks */
    igS32 op;        /* +0x14 */
    StringBuf* key;  /* +0x18 */
};

typedef void (*DeleteFn)(void* self, int flag);

extern "C" {
extern const char* const lbl_801E63E0[13];
extern char lbl_801F3820[]; /* "SETTINGS" */
extern char lbl_801F382C[]; /* "" */
unsigned long strlen(const char* s);
int strcmp(const char* a, const char* b);
void* fn_80006E4C(igU32 size);
void fn_8002E808(DriverDb* p);
bool fn_8002E8C0(DriverDb* p, StringBuf** out);
bool fn_8002EAA8(DriverDb* p, Section* sec);
bool fn_8002ED64(DriverDb* p, Document* doc);
Section* fn_8002F510(void* memory);
Document* fn_8002F6A0(void* memory, igS32 setting);
int fn_8002EF8C(DriverDb* self, int setting);
bool fn_8002EFD4(DriverDb* self, int type, const char* a, int op, const char* b);
const char* fn_8002CE60(DriverDb* self, igS32 index);
const char* fn_8002D3C8(DriverDb* self, igS32 index, const char* name);
void fn_8006A538(StringBuf* self, const char* src, igU32 len);
igU8 fn_80062194(void* cfg, igS32 n, const char* name, void* out, const char* def, igS32 a);
void fn_80062EF4(void* self, igS32 id, const char* name, const char* value);
igS32 fn_80061E00(void* context, const char* name, igS32 flag);
void fn_8002E428(DriverDb* self, void* block, void* config, igS32 section);
void fn_8002E588(DriverDb* self, PtrList* entries, void* config, igS32 section);
igS32 fn_8002E690(DriverDb* self, StringBuf* name, void* config, igS32 section);
}

#pragma auto_inline off

extern "C" bool fn_8002E170(DriverDb* self, File* file, char* out, igS32 size) {
    int c = file->readChar();
    char* p = out;
    igS32 n = 0;
    while (c != -1 && c != '\n' && c != '\r' && c != 0) {
        if (n < size - 2)
            *p = c;
        c = file->readChar();
        p++;
        n++;
    }
    if (n > size - 2)
        n = size - 2;
    out[n] = '\n';
    out[n + 1] = 0;
    return n > 0 || c != -1;
}

extern "C" void* fn_8002E250(DriverDb* self) {
    StringBuf* name = 0;
    void* result = 0;
    fn_8002E808(self);
    if (!*self->cur)
        return 0;
    if (fn_8002E8C0(self, &name)) {
        if (strcmp(cstr(name), lbl_801F3820) == 0) {
            Section* sec = (Section*)fn_80006E4C(0x10);
            if (sec)
                sec = fn_8002F510(sec);
            if (fn_8002EAA8(self, sec))
                result = sec;
            else if (sec)
                (*(DeleteFn**)((char*)sec + 4))[2](sec, 1);
        } else {
            igS32 setting = -1;
            bool found = false;
            for (igS32 i = 0; i < 13; i++) {
                if (strcmp(cstr(name), lbl_801E63E0[i]) == 0) {
                    setting = i;
                    found = true;
                    break;
                }
            }
            if (found) {
                Document* doc = (Document*)fn_80006E4C(0x1C);
                if (doc)
                    doc = fn_8002F6A0(doc, setting);
                if (fn_8002ED64(self, doc))
                    result = doc;
                else if (doc)
                    (*(DeleteFn**)((char*)doc + 4))[2](doc, 1);
            }
        }
        name->release();
    }
    return result;
}

extern "C" void fn_8002E428(DriverDb* self, void* block, void* config, igS32 section) {
    if (*(igS32*)block == 1) {
        Section* sec = (Section*)block;
        igS32 id = fn_8002E690(self, sec->name, config, section);
        if (id != -1)
            fn_8002E588(self, sec->list, config, id);
    } else {
        Document* doc = (Document*)block;
        const char* current;
        if (doc->key && doc->key->len)
            current = fn_8002D3C8(self, doc->setting, cstr(doc->key));
        else
            current = fn_8002CE60(self, doc->setting);
        bool match;
        if (!current || !strlen(current)) {
            match = false;
        } else {
            const char* value = cstr(doc->value);
            match = fn_8002EFD4(self, fn_8002EF8C(self, doc->setting), current, doc->op, value);
        }
        if (match) {
            for (igS32 i = 0; i < doc->list->count; i++)
                fn_8002E428(self, doc->list->data[i], config, section);
        }
    }
}

extern "C" void fn_8002E588(DriverDb* self, PtrList* entries, void* config, igS32 section) {
    Held<StringBuf> old;
    old._p = fn_8006AF4C(fn_8005A8B4(self));
    for (igS32 i = 0; i < entries->count; i++) {
        Entry* e = (Entry*)entries->data[i];
        fn_80062194(config, section, cstr(e->name), &old._p, lbl_801F382C, 0);
        fn_80062EF4(config, section, cstr(e->name), cstr(e->value));
    }
}

/* Config section a SETTINGS block applies to, or -1 to skip it. */
extern "C" igS32 fn_8002E690(DriverDb* self, StringBuf* name, void* config, igS32 section) {
    if (!name->len)
        return self->mode == 1 ? -1 : section;
    Held<StringBuf> s;
    s._p = fn_8006AF4C(fn_8005A8B4(self));
    if (!self->overrides) {
        fn_8006A538(s._p, cstr(name), name->len);
    } else {
        if (!fn_80062194(self->overrides, self->overrideId, cstr(name), &s._p, cstr(name), 0) &&
            self->mode == 1)
            return -1;
    }
    return fn_80061E00(config, cstr(s._p), 1);
}
