// Engine unit .text 0x800541BC..0x800545FC: a string-keyed map over two
// parallel arrays. fn_800541BC looks a name up and returns its stored value,
// fn_800542A0 looks a numeric id up, and fn_80054328 fills one map entry from
// the two input arrays (interning the strings, sizing the array).
#include "ig/ig_object.h"

extern "C" {
extern igU8* lbl_802333A8;    // string interning table
extern igContext* lbl_802329D0;
extern igResult lbl_802339D8; // success
extern igResult lbl_802339DC; // failure

void fn_8002D680(void* out, void* list, igS32 index);
void* fn_800468DC(void* table, void* key);
void* fn_80046988(igU32 size);
void* fn_8004679C(void*);
void* fn_8002642C(void* pool);
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void* fn_8006C650(void* pool);
void fn_8006C4C0(void* object, igS32 count);
void fn_8006BD54(void* block, void* chunk);
void fn_8001E8A8(void* context, void* entry);
void* fn_800545FC(void* pool);
igS32 strcmp(const char* a, const char* b);
}

// The map: the list of interned names at +0xC and the parallel value array at
// +0x10.
struct Map {
    igU8 _00[0xC];
    void* _0C;
    void* _10;
};

// An engine array object: count +8, capacity +0xC, elements +0x10.
struct Array {
    void* _00;
    igU32 _04;   // reference count
    igS32 _08;
    igS32 _0C;
    void* _10;
};

// A map entry, as built by fn_80054328.
struct Entry {
    igU8 _00[8];
    char* _08;   // interned name
    Array* _0C;  // array of names
    Array* _10;  // array of values
};

// Release a reference-counted string (header 8 bytes before the characters).
static void releaseString(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

// Release an engine object reference.
static void releaseObject(void* p) {
    if (p) {
        Array* o = (Array*)p;
        o->_04--;
        if ((o->_04 & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

// Store a string into a string slot with the retail addRef/release order.
static void assignString(char*& slot, char* p) {
    if (p)
        ((igStringHeader*)(p - 8))->count++;
    releaseString(slot);
    slot = p;
}

extern "C" void fn_800541BC(igResult* result, void* map, char* key, void** out) {
    Map* m = (Map*)map;
    void* list = m->_0C;
    if (list) {
        igS32 n = ((Array*)list)->_08;
        for (igS32 i = 0; i < n; i++) {
            char* s;
            fn_8002D680(&s, list, i);
            igS32 equal = strcmp(s, key) == 0;
            releaseString(s);
            if (equal) {
                *out = ((void**)((Array*)m->_10)->_10)[i];
                *result = lbl_802339D8;
                return;
            }
        }
    }
    *result = lbl_802339DC;
}

extern "C" void fn_800542A0(void** out, void* map, igS32 id) {
    Map* m = (Map*)map;
    void* list = m->_0C;
    if (list) {
        Array* values = (Array*)m->_10;
        igS32 n = values->_08;
        for (igS32 i = 0; i < n; i++) {
            if (id == ((igS32*)values->_10)[i]) {
                fn_8002D680(out, list, i);
                return;
            }
        }
    }
    *out = 0;
}

extern "C" void* fn_80054328(igU32 name, void** keys, void** values, igS32 count) {
    Entry* entry = (Entry*)fn_800545FC(lbl_802329D0->_34);
    if (!lbl_802333A8) {
        void* table = fn_80046988(0x10);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = (igU8*)table;
    }

    char* interned = (char*)fn_800468DC(lbl_802333A8, (void*)name);
    releaseString(entry->_08);
    entry->_08 = interned;

    releaseObject(entry->_0C);
    entry->_0C = (Array*)fn_8006C650(lbl_802329D0->_34);
    fn_8006C4C0(entry->_0C, count);

    releaseObject(entry->_10);
    entry->_10 = (Array*)fn_8002642C(lbl_802329D0->_34);
    Array* valueArray = entry->_10;
    if (count >= 0) {
        if (count <= valueArray->_0C)
            valueArray->_08 = count;
        else
            fn_800282F4(valueArray, count, 4);
    }

    for (igS32 i = 0; i < count; i++) {
        void* key = keys[i];
        char* s = key ? (char*)fn_800468DC(lbl_802333A8, key) : 0;

        Array* names = entry->_0C;
        if (names->_08 != 0 && i >= 0 && i < names->_08)
            assignString(((char**)names->_10)[i], s);

        releaseString(s);

        if (valueArray->_08 != 0 && i >= 0 && i < valueArray->_08)
            ((void**)valueArray->_10)[i] = values[i];
    }
    fn_8001E8A8(lbl_802329D0, entry);
    return entry;
}
