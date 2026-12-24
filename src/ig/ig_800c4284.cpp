// ig unit .text 0x800C4284-0x800C50CC
#include "ig/ig_object.h"

class Named : public igObject {
public:
    const char* _08;   /* name */
    igS32 _0C;         /* index of the owning group */
    igObject* _10;     /* field */
};

class Group : public igObject {
public:
    igS32 _08;
    igS32 _0C;
    Named** _10;
    char* _14;         /* pooled name */
    igS32 _18;
};

template <class T>
class List : public igObject {
public:
    igS32 _08;         /* count */
    igS32 _0C;
    T** _10;

    T* get(igS32 i) { return _10[i]; }
    igS32 indexOf(T* const& value) {
        for (igS32 i = 0; i < _08; i++)
            if (value == _10[i])
                return i;
        return -1;
    }
    void set(igS32 i, T* value) {
        if (value)
            value->addRef();
        if (_10[i])
            _10[i]->release();
        if (_08 && i >= 0 && i < _08)
            _10[i] = value;
    }
    void removeAll() {
        igS32 n = _08;
        for (igS32 i = 0; i < n; i++)
            if (_10[i])
                _10[i]->release();
        for (igS32 j = 0; j < _08; j++)
            _10[j] = 0;
        _08 = 0;
    }
};

struct Registry {
    igU8 _00[0x128];
    List<Group>* _128;
    List<Named>* _12C;
};

/* Takes over an existing reference. */
template <class T>
struct Own {
    T* _p;
    Own(T* p) : _p(p) {}
    ~Own() {
        if (_p)
            _p->release();
    }
};

class Stream : public igObject {
public:
    char* _08;         /* characters */
    igS32 _0C;         /* length */
};

/* Pooled string reference (same layout as igStringRef, but the constructors
 * leave no null store behind). */
static inline void stringAddRef(char* p) {
    if (p)
        ((igStringHeader*)(p - 8))->count++;
}
static inline void stringRelease(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}
struct Str {
    char* _p;
    Str(char* p) : _p(p) {}
    ~Str() { stringRelease(_p); }
};
struct Name {
    char* _p;
    Name(const Str& o) : _p(o._p) { stringAddRef(_p); }
    ~Name() { stringRelease(_p); }
};

struct NameValue {
    const char* name;
    igS32 value;
};

extern "C" {
extern void* lbl_80239BE8;
extern void* lbl_80239A80;
extern void* lbl_802333A8;
extern char* lbl_801FC674;
extern char lbl_8020C4D8[];
extern NameValue lbl_8020C920[0x2F];
Stream* fn_8006AF4C(void* pool);
void fn_8006A5D0(Stream* stream, const char* text);
void fn_8006A798(Stream* stream);
int fn_8006ABB8(Stream* stream, igU32 index, igU32 len);
void fn_8006A66C(Stream* stream, const char* text, igS32 pos, igU32 len);
igU32 fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
void* fn_8005A8B4(void* self);
Group* fn_800C79CC(void* pool);
Named* fn_800C58C8(void* pool);
void fn_8005B9F8(void* list, void* value);
void* fn_80056674(void* meta, igS32 index);
igS32 fn_80056B18(void* meta);
void fn_80057B94(void* obj, const char* name);
char* strstr(const char*, const char*);
unsigned long strlen(const char*);
int strcmp(const char*, const char*);
Str fn_800C43B8(const char* text);
}

static inline void* stringPool() {
    if (!lbl_802333A8) {
        void* memory = (void*)fn_80046988(0x10);
        if (memory)
            memory = fn_8004679C(memory);
        lbl_802333A8 = memory;
    }
    return lbl_802333A8;
}

extern "C" void* fn_800C4284(Registry* self, igS32 index) {
    if ((igU32)index < 0x2F) {
        switch (index) {
        case 0x00: case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07:
        case 0x08: case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F:
        case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17:
        case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F:
        case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27:
            return lbl_80239BE8;
        case 0x28: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E:
            return lbl_80239A80;
        default:
            return 0;
        }
    }
    List<Named>* list = self->_12C;
    if (index < list->_08 + 0x2F) {
        igS32 i = index - 0x2F;
        igRef<Named> entry(list->_10[i]);
        if (!entry._p)
            return 0;
        return entry._p->_10->getMeta();
    }
    return 0;
}

/* Copy of `name` with every '_' removed, lower-cased by fn_8006A798, pooled. */
extern "C" Str fn_800C43B8(const char* name) {
    Own<Stream> stream(fn_8006AF4C(0));
    fn_8006A5D0(stream._p, name);
    fn_8006A798(stream._p);
    Stream* s = stream._p;
    for (igS32 i = s->_0C - 1; i >= 0; i--)
        if ((signed char)s->_08[i] == '_')
            fn_8006ABB8(s, i, 1);
    const char* text = stream._p->_08;
    if (!text)
        text = lbl_801FC674;
    return Str(!text ? 0 : fn_800468DC(stringPool(), text));
}

/* Creates a group called `name` holding objects[0..count), then one entry per
 * field of objects[0] whose type is one of the two cached meta objects.
 * Returns the group's index. */
extern "C" igS32 fn_800C44E4(Registry* self, igObject** objects, igU32 count, const char* name) {
    Name groupName(fn_800C43B8(name));
    Own<Group> group(fn_800C79CC(fn_8005A8B4(self)));

    char* pooled = fn_800468DC(stringPool(), groupName._p);
    Group* g = group._p;
    stringRelease(g->_14);
    g->_14 = pooled;

    if (strstr(groupName._p, lbl_8020C4D8) == groupName._p)
        group._p->_18 = 1;
    for (igU32 i = 0; i < count; i++)
        fn_8005B9F8(group._p, objects[i]);

    Group* none = 0;
    igS32 index = self->_128->indexOf(none);
    if (index < 0) {
        index = self->_128->_08;
        fn_8005B9F8(self->_128, group._p);
    } else {
        self->_128->set(index, group._p);
    }

    for (igS32 j = 0; j < fn_80056B18(objects[0]->getMeta()); j++) {
        igObject* field = (igObject*)fn_80056674(objects[0]->getMeta(), j);
        if (lbl_80239BE8 != field->getMeta() && lbl_80239A80 != field->getMeta())
            continue;
        Own<Named> entry(fn_800C58C8(fn_8005A8B4(self)));
        entry._p->_0C = index;
        field->addRef();
        if (entry._p->_10)
            entry._p->_10->release();
        entry._p->_10 = field;

        Own<Stream> stream(fn_8006AF4C(fn_8005A8B4(self)));
        fn_8006A5D0(stream._p, groupName._p);
        char dot = '.';
        fn_8006A66C(stream._p, &dot, stream._p->_0C, 1);
        {
            Str fieldName = fn_800C43B8((const char*)((Named*)field)->_0C);
            Stream* s = stream._p;
            char* text = fieldName._p;
            igS32 pos = s->_0C;
            fn_8006A66C(s, text, pos, strlen(text));
        }
        const char* full = stream._p->_08;
        if (!full)
            full = lbl_801FC674;
        fn_80057B94(entry._p, full);

        Named* noEntry = 0;
        igS32 slot = self->_12C->indexOf(noEntry);
        if (slot < 0)
            fn_8005B9F8(self->_12C, entry._p);
        else
            self->_12C->set(slot, entry._p);
    }
    return index;
}

extern "C" void* fn_800C4A38(Registry* self, igS32 i, igU32 j) {
    List<Group>* list = self->_128;
    if (i >= list->_08 || !list->_10[i])
        return 0;
    Group* group = list->_10[i];
    if (j >= (igU32)group->_08 || !group->_10[j])
        return 0;
    return group->_10[j];
}

/* Removes group i and the entries that belong to it. */
extern "C" igResult fn_800C4A8C(Registry* self, igS32 i) {
    if (i >= self->_128->_08 || !self->_128->_10[i])
        return lbl_802339DC;
    for (igS32 j = 0; j < self->_12C->_08; j++) {
        Named* entry = self->_12C->_10[j];
        if (entry && (igU32)i == (igU32)entry->_0C)
            self->_12C->set(j, 0);
    }
    self->_128->set(i, 0);
    return lbl_802339D8;
}

extern "C" void fn_800C4BE8(Registry* self) {
    self->_12C->removeAll();
    self->_128->removeAll();
}

/* Index of the group called `name`, or -1. */
extern "C" igS32 fn_800C4D14(Registry* self, const char* name) {
    Name key(fn_800C43B8(name));
    if (self->_128->_08 > 0) {
        for (igS32 i = 0; i < self->_128->_08; i++) {
            igRef<Group> group(self->_128->get(i));
            if (!group._p)
                continue;
            if (group._p->_14 == key._p)
                return i;
        }
    }
    return -1;
}

/* Index of the entry called `name` (entries follow the 0x2F built-in names). */
extern "C" igS32 fn_800C4EC4(Registry* self, const char* name) {
    Name key(fn_800C43B8(name));
    if (self->_12C->_08 > 0) {
        for (igS32 i = 0; i < self->_12C->_08; i++) {
            igRef<Named> entry(self->_12C->_10[i]);
            if (entry._p && entry._p->_08 == key._p)
                return i + 0x2F;
        }
    }
    for (igS32 i = 0; i < 0x2F; i++)
        if (strcmp(lbl_8020C920[i].name, key._p) == 0)
            return lbl_8020C920[i].value;
    return -1;
}
