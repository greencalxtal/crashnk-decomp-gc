// REL unit .text 0x21E78C..0x21F474: fn_1_21E78C searches a scene subtree for
// the object with a given name and class; fn_1_21EA98 loads a VV effect object
// from the attributes of its source element.
#include "rel/vv_slots.h"

typedef unsigned char u8;
typedef signed char s8;
typedef long s32;
typedef unsigned long u32;

struct VvNamed {
    u8 pad0[8];
    const char* name;  // 0x08
};

struct VvNodeList {
    u8 pad0[8];
    s32 count;       // 0x08
    u8 padC[4];
    VvNamed** data;  // 0x10
};

struct VvNodeGroup {
    u8 pad0[0x1C];
    VvNodeList* kids;  // 0x1C

    s32 size() const { return kids ? kids->count : 0; }
};

struct VvStrHeader {
    void* pool;  // 0x00
    s32 refs;    // 0x04
};

// key object passed to the attribute lookup
struct VvAttrKey {
    u8 pad0[8];
    char* name;  // 0x08, interned
};

struct VvAttr {
    u8 pad0[0xC];
    VvNamed* value;  // 0x0C
};

struct VvElement {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual VvAttr* find(VvAttrKey* key);  // 0x88
};

struct VvLoadObj {
    u8 pad0[0x38];
    s32 f38;    // 0x38
    s32 f3C;    // 0x3C
    float f40;  // 0x40
    float f44;  // 0x44
    float f48;  // 0x48
};

// function-local static of the retail lookup helper, inside lbl_1_bss_5E5A0
struct VvLoadBss {
    u8 pad0[0x5B4];
    u8 node[0xC];    // 0x5B4
    s8 guard;        // 0x5C0
    u8 pad5C1[3];
    VvAttrKey* key;  // 0x5C4
};

extern "C" {
extern VvLoadBss lbl_1_bss_5E5A0;
extern char lbl_1_data_31C50[];
extern void* lbl_802333A8;
extern void* lbl_802408D8;
extern void* lbl_80242098;

int fn_8003D81C(const char* a, const char* b);
u8 fn_8005A5AC(void* obj, void* meta);
const char* fn_1_E9408(void* p);
void* fn_1_E9364();
void* fn_1_E9428(void* a, s32 i);
u32 fn_1_E9188(void* a);
void* fn_1_E9180(void* a);
s32 fn_1_E9374(void* a);
const char* fn_1_214FF0(void* a);
void* fn_1_E91AC(void* obj);
s32 fn_1_E9190(void* a);
void* fn_1_E9350(void* a, s32 i);

void fn_80057B94(void* obj, const char* name);
VvAttrKey* fn_8012D5F8(void* pool);
void fn_1_1A44F8();
void __register_global_object(void* object, void* dtor, void* node);
void* fn_80046988(u32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
void fn_8006BD54(void* pool, void* block);
double fn_8007CCE8(const char* s);
s32 fn_8007DEFC(const char* s);
void fn_1_22085C(void* self, float value);
s32 fn_1_220368(void* self, void* key, void* obj);
void fn_1_220724(void* self, s32 a, s32 b);
int sprintf(char* out, const char* fmt, ...);
char* strchr(const char* s, int c);
char* strcpy(char* dst, const char* src);

void* fn_1_21E78C(void* obj, const char* name, void* meta);
}

static inline void* castTo(void* obj, void* const& meta) {
    if (obj && fn_8005A5AC(obj, meta)) return obj;
    return 0;
}

static inline void* searchShape(void* node, const char* name, void* meta) {
    if (fn_1_214FF0(node) && !fn_8003D81C(fn_1_214FF0(node), name) && fn_8005A5AC(node, meta))
        return node;
    void* list = fn_1_E91AC(node);
    if (list) {
        for (s32 i = 0; i < fn_1_E9190(list); i++) {
            void* found = fn_1_21E78C(fn_1_E9350(list, i), name, meta);
            if (found) return found;
        }
    }
    return 0;
}

struct VvGeom {
    u8 pad0[0x1C];
    void* list;  // 0x1C
};

static inline void* searchItem(VvNamed* item, const char* name, void* meta) {
    if (fn_1_E9408(&item->name) && !fn_8003D81C(fn_1_E9408(&item->name), name) &&
        fn_8005A5AC(item, meta))
        return item;
    // retail asks for the class only when item is not null
    VvGeom* geom = 0;
    if (item && fn_8005A5AC(item, fn_1_E9364())) geom = (VvGeom*)item;
    if (geom) {
        for (s32 i = 0; i < (fn_1_E9188(&geom->list) ? fn_1_E9374(fn_1_E9180(&geom->list)) : 0);
             i++) {
            void* found = searchShape(fn_1_E9428(geom->list, i), name, meta);
            if (found) return found;
        }
    }
    return 0;
}

static inline void* searchGroup(VvNamed* obj, const char* name, void* meta) {
    if (obj->name && !fn_8003D81C(obj->name, name) && fn_8005A5AC(obj, meta)) return obj;
    VvNodeGroup* group = (VvNodeGroup*)castTo(obj, lbl_802408D8);
    if (group) {
        for (s32 i = 0; i < group->size(); i++) {
            void* found = searchItem(group->kids->data[i], name, meta);
            if (found) return found;
        }
    }
    return 0;
}

// the recursive call stays a call in retail
#pragma auto_inline off
extern "C" void* fn_1_21E78C(void* obj, const char* name, void* meta) {
    VvNamed* self = (VvNamed*)obj;
    if (self->name && !fn_8003D81C(self->name, name) && fn_8005A5AC(self, meta)) return self;
    VvNodeGroup* group = (VvNodeGroup*)castTo(self, lbl_802408D8);
    if (group) {
        for (s32 i = 0; i < group->size(); i++) {
            void* found = searchGroup(group->kids->data[i], name, meta);
            if (found) return found;
        }
    }
    return 0;
}
#pragma auto_inline reset

static inline void setAttrName(VvAttrKey* key, const char* name) {
    if (!lbl_802333A8) {
        void* mem = fn_80046988(0x10);
        if (mem) mem = fn_8004679C(mem);
        lbl_802333A8 = mem;
    }
    char* interned = fn_800468DC(lbl_802333A8, name);
    if (key->name) {
        VvStrHeader* header = (VvStrHeader*)(key->name - 8);
        if (--header->refs == 0) fn_8006BD54(header->pool, header);
    }
    key->name = interned;
}

static inline bool getString(VvElement* element, const char* name, const char** out) {
    if (!lbl_1_bss_5E5A0.guard) {
        lbl_1_bss_5E5A0.key = fn_8012D5F8(0);
        __register_global_object(&lbl_1_bss_5E5A0.key, (void*)fn_1_1A44F8, lbl_1_bss_5E5A0.node);
        lbl_1_bss_5E5A0.guard = 1;
    }
    setAttrName(lbl_1_bss_5E5A0.key, name);
    VvAttr* attr = element->find(lbl_1_bss_5E5A0.key);
    if (attr) {
        VvNamed* value = attr->value;
        if (value) {
            value = (VvNamed*)castTo(value, lbl_80242098);
            if (value) {
                *out = value->name;
                return true;
            }
        }
    }
    return false;
}

static inline bool getInt(VvElement* element, const char* name, s32* out) {
    const char* s;
    if (getString(element, name, &s)) {
        *out = fn_8007DEFC(s);
        return true;
    }
    return false;
}

static inline bool getFloat(VvElement* element, const char* name, float* out) {
    const char* s;
    if (getString(element, name, &s)) {
        *out = (float)fn_8007CCE8(s);
        return true;
    }
    return false;
}

struct VvSourceElement {
    u8 pad0[8];
    const char* name;  // 0x08
};

extern "C" void fn_1_21EA98(VvLoadObj* self, VvElement* element, void* source) {
    const char* data = lbl_1_data_31C50;
    fn_80057B94(self, ((VvSourceElement*)element)->name);
    ((VvSlots*)self)->s64(0x40, 1);

    float scale;
    if (getFloat(element, data, &scale)) fn_1_22085C(self, scale);
    s32 n;
    if (getInt(element, data + 0x8, &n)) self->f38 = n;
    s32 m;
    if (getInt(element, data + 0x14, &m)) self->f3C = m;
    float a;
    if (getFloat(element, data + 0x20, &a)) self->f40 = a;
    float b;
    if (getFloat(element, data + 0x2C, &b)) self->f44 = b;
    float c;
    if (getFloat(element, data + 0x3C, &c)) self->f48 = c;

    // "<from> <to>" pairs, one per numbered attribute
    for (s32 i = 0; i < 100; i++) {
        char attrName[0xC8];
        sprintf(attrName, data + 0x4C, i);
        const char* value;
        if (!getString(element, attrName, &value)) break;
        char from[0xC8];
        strcpy(from, value);
        char* sep = strchr(from, ' ');
        if (!sep) break;
        *sep = 0;
        s32 first = fn_1_220368(self, from, source);
        s32 second = fn_1_220368(self, sep + 1, source);
        if (first < 0 || second < 0) break;
        fn_1_220724(self, first, second);
    }
}
