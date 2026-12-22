// Engine unit .text 0x8005E698..0x8005EB80: IGB file parsing. fn_8005E698
// classifies one name (object / attribute / plain) and interns it into an
// entry; fn_8005E950 walks a named section of the context and parses every
// element of it recursively.
#include "ig/ig_object.h"

extern "C" {
extern igContext* lbl_802329D0;
extern igU8* lbl_802333A8;     // string interning table
extern char* lbl_801FACB8;     // "object" prefix
extern char* lbl_801FACD0;     // "attribute" prefix
extern char lbl_801FACD4[];    // section name
extern void* lbl_801FC674;     // default name
extern igU8 lbl_80233868[];    // parser static state

void* fn_8005A8B4(void* self);
void* fn_8005EC4C(void*);
void fn_80057B94(void* entry, void* file);
void fn_8005B9F8(void* list, void* entry);
void* fn_800468DC(void* table, void* key);
void* fn_80046988(igU32 size);
void* fn_8004679C(void*);
void fn_8006BD54(void* block, void* chunk);
igU32 strlen(const char* s);
igS32 strncmp(const char* a, const char* b, igU32 n);
void fn_8002D680(void* out, void* list, igS32 index);
void* fn_8006C650(void* pool);
igS32 fn_80061E00(void* context, void* name, igS32 flag);
igU32 fn_80061F38(void* context, igS32 index);
igU8 fn_80061F84(void* context, igS32 section, igS32 index, void* out);
igU8 fn_80062454(void* context, igS32 section, void* name, void* object,
                 igS32 flag);
}

// The entry fn_8005EC4C returns.
struct Entry {
    void* _00;
    igU32 _04;
    igU8 _08[4];
    char* _0C;
    igS32 _10;
};

// The lazily computed prefix lengths of the parser.
struct ParserState {
    igU8 _00[0x50];
    igS32 _50;
    igU8 _54;
    igU8 _55[3];
    igS32 _58;
    igU8 _5C;
};

static char* internString(char* s) {
    if (!lbl_802333A8) {
        void* t = fn_80046988(0x10);
        if (t)
            t = fn_8004679C(t);
        lbl_802333A8 = (igU8*)t;
    }
    return (char*)fn_800468DC(lbl_802333A8, s);
}

static void releaseString(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

static void releaseObject(void* p) {
    if (p) {
        igObject* o = (igObject*)p;
        o->_refCount--;
        if ((o->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

extern "C" void fn_8005E698(void* self, void* file, char* data) {
    ParserState* st = (ParserState*)lbl_80233868;
    if (!st->_54) {
        st->_50 = (igS32)strlen(lbl_801FACB8);
        st->_54 = 1;
    }
    if (!st->_5C) {
        st->_58 = (igS32)strlen(lbl_801FACD0);
        st->_5C = 1;
    }
    Entry* entry = (Entry*)fn_8005EC4C(fn_8005A8B4(self));
    fn_80057B94(entry, file);

    if (strncmp(data, lbl_801FACB8, (igU32)st->_50) == 0) {
        char* s = internString(data + st->_50);
        releaseString(entry->_0C);
        entry->_0C = s;
        entry->_10 = 1;
    } else if (strncmp(data, lbl_801FACD0, (igU32)st->_58) == 0) {
        char* s = internString(data + st->_58);
        releaseString(entry->_0C);
        entry->_0C = s;
        entry->_10 = 2;
    } else {
        char* s = internString(data);
        releaseString(entry->_0C);
        entry->_0C = s;
        entry->_10 = 0;
    }

    fn_8005B9F8(*(void**)((char*)self + 0x0C), entry);
    releaseObject(entry);
}
