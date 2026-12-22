// REL unit .text 0xEFBC4..0xF02FC: a HUD element (vtable lbl_1_data_13D20)
// built on the base constructed by fn_1_EC7E0 (vtable pointer at +4), and the
// recursive search for a scene node. Names are placeholders.

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define NULL 0

// Refcounted object: count in the low 23 bits of +4.
struct HudRef {
    void* vtbl;
    u32 refs;
    void* unk8;
};

struct HudElem {
    void* unk0;
    void** vtbl;
    char pad8[0x18];
    HudRef* unk20;
    HudRef* unk24;
    s32 unk28;
    char pad2C[0x1C];
    float colour[4]; // +0x48
    HudRef* unk58;
};

struct NodeList {
    char pad0[8];
    s32 count;
    s32 unkC;
    HudRef** data; // +0x10
};

struct NodeGroup {
    void* vtbl;
    u32 refs;
    void* unk8;
    char padC[0x10];
    NodeList* children; // +0x1C
};

extern "C" void fn_1_EC7E0(HudElem* self, void* mgr);
extern "C" void fn_1_ECF48(HudElem* self, const char* name, const char* value);
extern "C" void fn_1_E9924(void* a, const char* value, HudElem* self);
extern "C" void fn_1_ECA74(void* obj, const float* rgba);
extern "C" void fn_800590E4(void* obj);
extern "C" void fn_80006E00(void* ptr); // operator delete
extern "C" bool fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_8006BD54(void* block, void* chunk);
extern "C" int fn_8003D81C(const void* a, const void* b); // string compare
extern "C" void fn_8011302C(HudRef** out, HudRef* obj, s32 flag);
extern "C" void fn_80112E94(HudRef* obj, HudRef* child);
extern "C" int strcmp(const char* a, const char* b);

extern "C" void* lbl_1_bss_3B46C;
extern "C" void* lbl_802408D8; // group node metaclass
extern "C" void* lbl_1_data_13500[];
extern "C" void* lbl_1_data_13A08[];
extern "C" char lbl_1_data_13D18[]; // "graph"
extern "C" void* lbl_1_data_13D20[];

static inline void release(HudRef* obj) {
    if (obj != NULL) {
        obj->refs = obj->refs - 1;
        if ((obj->refs & 0x7FFFFF) == 0) {
            fn_800590E4(obj);
        }
    }
}

// Smart pointer copy assignment.
static inline void assign(HudRef** dst, HudRef* obj) {
    if (obj != NULL) {
        obj->refs = obj->refs + 1;
    }
    release(*dst);
    *dst = obj;
}

// Smart pointer assignment from a raw pointer that already owns a reference.
static inline void adopt(HudRef** dst, HudRef* obj) {
    release(*dst);
    *dst = obj;
}

// Smart pointer member destructor.
static inline void refDtor(HudRef** ref) {
    if (ref != NULL) {
        release(*ref);
    }
}

static inline HudRef* dynCast(HudRef* obj, void* const& meta) {
    if (obj != NULL && fn_8005A5AC(obj, meta)) {
        return obj;
    }
    return NULL;
}

static inline void* vslot(void* obj, u32 off) {
    return (*(void***)obj)[off / 4];
}

static inline void addRef(HudRef* obj) {
    if (obj != NULL) {
        obj->refs = obj->refs + 1;
    }
}

static inline void baseDtor(HudElem* self) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_13A08;
        adopt(&self->unk20, NULL);
        refDtor(&self->unk24);
        refDtor(&self->unk20);
        if (self != NULL) {
            self->vtbl = lbl_1_data_13500;
        }
    }
}

extern "C" HudElem* fn_1_EFBC4(HudElem* self, void* mgr) {
    fn_1_EC7E0(self, mgr);
    self->vtbl = lbl_1_data_13D20;
    self->unk58 = NULL;
    adopt(&self->unk58, NULL);
    assign(&self->unk24, self->unk20);
    self->unk28 = 2;
    return self;
}

extern "C" HudElem* fn_1_EFC8C(HudElem* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_13D20;
        refDtor(&self->unk58);
        baseDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_EFDCC(HudElem* self, const char* name, const char* value) {
    fn_1_ECF48(self, name, value);
    if (strcmp(name, lbl_1_data_13D18) == 0) {
        fn_1_E9924(lbl_1_bss_3B46C, value, self);
    }
}

extern "C" void fn_1_EFE38(HudElem* self, HudRef* node) {
    HudRef* old;
    fn_8011302C(&old, self->unk20, 0);
    release(old);
    adopt(&self->unk58, NULL);
    if (node != NULL) {
        assign(&self->unk58, node);
        fn_80112E94(self->unk20, self->unk58);
    }
}

extern "C" void fn_1_EFF28(HudElem* self, const float* rgba) {
    u8 same = 0;
    if (self->colour[0] == rgba[0] && self->colour[1] == rgba[1] && self->colour[2] == rgba[2] &&
        self->colour[3] == rgba[3]) {
        same = 1;
    }
    if (!same) {
        self->colour[0] = rgba[0];
        self->colour[1] = rgba[1];
        self->colour[2] = rgba[2];
        self->colour[3] = rgba[3];
        fn_1_ECA74(self->unk24, rgba);
    }
}

// Depth-first search for the node of the given type and (optional) name.
// out, node and name are smart pointers passed by address; strings keep their
// refcount at str-4 and their pool block at str-8.
extern "C" void fn_1_EFFB8(HudRef** out, HudRef** node, char** name, u32 type) {
    if ((*node)->unk8 != NULL && (*name == NULL || fn_8003D81C((*node)->unk8, *name) == 0) &&
        ((u32 (*)(void*))vslot(*node, 0x4C))(*node) == type) {
        *out = *node;
        addRef(*out);
        return;
    }
    if (!((bool (*)(void*))vslot(*node, 0x58))(*node)) {
        *out = NULL;
        addRef(*out);
        return;
    }
    HudRef* group = dynCast(*node, lbl_802408D8);
    addRef(group);
    NodeGroup* holder = (NodeGroup*)group;
    for (s32 i = 0; i < (holder->children != NULL ? holder->children->count : 0); i++) {
        HudRef* child = holder->children->data[i];
        addRef(child);
        char* key = *name;
        if (key != NULL) {
            ((s32*)key)[-1]++;
        }
        HudRef* result;
        fn_1_EFFB8(&result, &child, &key, type);
        HudRef* found = result;
        addRef(found);
        release(result);
        if (key != NULL) {
            s32* block = (s32*)(key - 8);
            s32 refs = block[1] - 1;
            block[1] = refs;
            if (refs == 0) {
                fn_8006BD54((void*)block[0], block);
            }
        }
        release(child);
        if (found != NULL) {
            *out = found;
            addRef(*out);
            release(found);
            release(group);
            return;
        }
        release(found);
    }
    *out = NULL;
    addRef(*out);
    release(group);
}
