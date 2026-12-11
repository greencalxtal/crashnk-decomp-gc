// Engine unit .text 0x8005E950..0x8005EB80: walks a named section of the
// context and parses every element of it through fn_8005E698.
#include "ig/ig_object.h"

extern "C" {
extern igContext* lbl_802329D0;
extern char lbl_801FACD4[];    // section name
extern void* lbl_801FC674;     // default name

void* fn_8005A8B4(void* self);
void* fn_8006C650(void* pool);
igS32 fn_80061E00(void* context, void* name, igS32 flag);
igU32 fn_80061F38(void* context, igS32 index);
igU8 fn_80061F84(void* context, igS32 section, igS32 index, void* out);
igU8 fn_80062454(void* context, igS32 section, void* name, void* object,
                 igS32 flag);
void fn_8002D680(void* out, void* list, igS32 index);
void fn_8005E698(void* self, void* file, char* data);
void fn_8006BD54(void* block, void* header);
}

// The parsed object: the element count is read at +8.
struct Entry {
    void* _00;
    igU32 _04;
    igS32 _08;
};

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

extern "C" void fn_8005E950(void* self) {
    void* context = lbl_802329D0->_38;
    igS32 section = fn_80061E00(context, lbl_801FACD4, 1);
    if (section < 0)
        return;
    igU32 count = fn_80061F38(context, section);
    for (igU32 i = 0; i < count; i++) {
        void* item = 0;
        if (!fn_80061F84(context, section, (igS32)i, &item)) {
            releaseObject(item);
            continue;
        }
        void* pool = fn_8005A8B4(self);
        Entry* object = (Entry*)fn_8006C650(pool);
        void* name = *(void**)((char*)item + 8);
        if (!name)
            name = lbl_801FC674;

        if (fn_80062454(context, section, name, object, 0)) {
            igS32 n = *(igS32*)((char*)object + 8);
            for (igS32 j = 0; j < n; j++) {
                char* s;
                fn_8002D680(&s, object, j);
                void* field = *(void**)((char*)item + 8);
                if (!field)
                    field = lbl_801FC674;
                fn_8005E698(self, s, (char*)field);
                releaseString(s);
            }
            releaseObject(object);
        } else {
            releaseObject(object);
        }
        releaseObject(item);
    }
}
