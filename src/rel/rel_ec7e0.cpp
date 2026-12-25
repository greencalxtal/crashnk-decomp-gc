// REL unit .text 0xEC7E0..0xECE84: HUD element constructor, sound toggle and the
// scene walk that draws every node with flag 4.
//
// Offsets and call targets are verified from the retail disassembly. Names
// are placeholders.

typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define NULL 0

struct RefObj {
    u32 pad0;
    u32 refs;
};

struct Ref {
    RefObj* p;
};

struct Vec3 {
    float x, y, z;
};

// Sound manager: voice handles at +0x574.
struct SoundMgr {
    char pad0[0x574];
    void* handles[8];
};

struct Elem {
    void* mgr;
    void* vtbl;
    u8 unk8;
    char pad9[0x13];
    s32 unk1C;
    Ref unk20;
    Ref unk24;
    s32 player;
    s32 voice;
    Vec3 pos;
    float scaleX;
    float scaleY;
    u8 soundOn;
    char pad45[3];
    float col[4];
};

// Drawable node: slot 0x58 returns its flag word, slot 0x9C draws one part.
struct Node {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual u32* flags();
    virtual void w00(); virtual void w01(); virtual void w02(); virtual void w03();
    virtual void w04(); virtual void w05(); virtual void w06(); virtual void w07();
    virtual void w08(); virtual void w09(); virtual void w10(); virtual void w11();
    virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15();
    virtual void draw(s32 part, void* arg);
    char pad4[8];
    s32 parts;
};

struct List {
    char pad0[8];
    s32 count;
    s32 padC;
    void** data;
};

struct Entry {
    char pad0[0xC];
    Node* node;
};

extern "C" void fn_800590E4(void*);
extern "C" RefObj* fn_80134B3C(void* pool);
extern "C" s32 fn_8012DD04(void* handle, void* sound);
extern "C" void fn_8012DC28(void* handle, s32 voice);
extern "C" void fn_8012DC94(void* handle, s32 voice);
extern "C" u8 fn_8005A5AC(void* obj, void* type);
extern "C" List* fn_1_E9180(void* p);
extern "C" u32 fn_1_E9188(void* p);
extern "C" s32 fn_1_E9190(void* group);
extern "C" void* fn_1_E91AC(void* obj);
extern "C" void* fn_1_E9350(void* group, s32 i);
extern "C" void* fn_1_E9364();
extern "C" s32 fn_1_E9374(List* list);
extern "C" List* fn_1_E9400(void* p);
extern "C" void* fn_1_E9428(List* list, s32 i);
extern "C" void* fn_1_ECE84(void* obj);
extern "C" void* fn_1_ECED4(List* list, s32 i);
extern "C" s32 fn_1_ECEE4(void* obj);
extern "C" s32 fn_1_ECEF0(Node* node);
extern "C" u8 fn_1_ECEF8(u32* flags);
extern "C" Node* fn_1_ECF04(void* entry);
extern "C" void* fn_1_ECF0C(void* obj, s32 i);
extern "C" void* fn_1_ECF20();
extern "C" Node* fn_1_ECF30(void* p);
extern "C" char* fn_1_ECF38(List* list, s32 i);

extern "C" char* lbl_1_bss_730; // +0x70: memory pool
extern "C" void* lbl_802408A8;  // type: flat entry list (+0x20)
extern "C" void* lbl_802408D8;  // type: group (children list at +0x1C)
extern "C" Vec3 lbl_80239B10;   // zero vector
extern "C" char lbl_1_data_13500[];
extern "C" char lbl_1_data_13A08[];

static inline void ref_release(Ref& r) {
    if (r.p != NULL) {
        r.p->refs--;
        if ((r.p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(r.p);
        }
    }
}

static inline void* dyncast(void* obj, void* type) {
    if (obj != NULL && fn_8005A5AC(obj, type)) {
        return obj;
    }
    return NULL;
}

static inline void draw_parts(Node* node, void* arg) {
    if (*node->flags() & 4) {
        for (s32 i = 0; i < node->parts; i++) {
            node->draw(i, arg);
        }
    }
}

static inline void draw_entries(void* obj, void* arg) {
    for (s32 i = 0; i < (*(List**)((char*)obj + 0x20))->count; i++) {
        draw_parts(((Entry*)(*(List**)((char*)obj + 0x20))->data[i])->node, arg);
    }
}

static inline s32 child_count(void* group) {
    List* list = *(List**)((char*)group + 0x1C);
    return list != NULL ? list->count : 0;
}

extern "C" Elem* fn_1_EC7E0(Elem* self, void* mgr) {
    self->mgr = mgr;
    self->vtbl = lbl_1_data_13500;
    self->unk8 = 0;
    self->unk1C = 0;
    self->vtbl = lbl_1_data_13A08;
    self->unk20.p = NULL;
    self->unk24.p = NULL;
    void* pool = *(void**)(lbl_1_bss_730 + 0x70);
    ref_release(self->unk20);
    self->unk20.p = fn_80134B3C(pool);
    ref_release(self->unk24);
    self->unk24.p = NULL;
    self->player = 1;
    self->voice = -1;
    self->pos.x = lbl_80239B10.x;
    self->pos.y = lbl_80239B10.y;
    self->pos.z = lbl_80239B10.z;
    self->soundOn = 1;
    self->col[0] = -1.0f;
    self->col[1] = -1.0f;
    self->col[2] = -1.0f;
    self->col[3] = -1.0f;
    self->scaleX = 0.0f;
    self->scaleY = 0.0f;
    return self;
}

extern "C" void fn_1_EC91C(Elem* self, SoundMgr* snd) {
    if (self->unk24.p != NULL) {
        self->voice = fn_8012DD04(snd->handles[self->player], self->unk24.p) - 1;
    }
    if (self->voice >= 0) {
        if (self->soundOn) {
            fn_8012DC28(snd->handles[self->player], self->voice);
        } else {
            fn_8012DC94(snd->handles[self->player], self->voice);
        }
    }
}

#pragma auto_inline off
extern "C" void fn_1_EC9BC(void* obj, void* arg) {
    draw_entries(obj, arg);
}
#pragma auto_inline reset

extern "C" void fn_1_ECA74(void* obj, void* arg) {
    void* flat = dyncast(obj, lbl_802408A8);
    if (flat != NULL) {
        draw_entries(flat, arg);
    }
    void* root = dyncast(obj, lbl_802408D8);
    if (root == NULL) {
        return;
    }
    for (s32 i = 0; i < child_count(root); i++) {
        void* child = (*(List**)((char*)root + 0x1C))->data[i];
        void* entries = dyncast(child, lbl_802408A8);
        if (entries != NULL) {
            for (s32 j = 0; j < fn_1_E9374(fn_1_E9400((char*)entries + 0x20)); j++) {
                draw_parts(fn_1_ECF30(fn_1_ECF38(fn_1_E9400((char*)entries + 0x20), j) + 0xC), arg);
            }
        }
        void* group = dyncast(child, lbl_802408D8);
        if (group == NULL) {
            continue;
        }
        for (s32 j = 0; j < child_count(group); j++) {
            void* sub = fn_1_E9428(*(List**)((char*)group + 0x1C), j);
            void* typed = NULL;
            if (sub != NULL && fn_8005A5AC(sub, fn_1_ECF20())) {
                typed = sub;
            }
            if (typed != NULL) {
                for (s32 k = 0; k < fn_1_ECEE4(typed); k++) {
                    Node* node = fn_1_ECF04(fn_1_ECF0C(typed, k));
                    if (fn_1_ECEF8(node->flags())) {
                        for (s32 m = 0; m < fn_1_ECEF0(node); m++) {
                            node->draw(m, arg);
                        }
                    }
                }
            }
            void* nested = NULL;
            if (sub != NULL && fn_8005A5AC(sub, fn_1_E9364())) {
                nested = sub;
            }
            if (nested != NULL) {
                char* slot = (char*)nested + 0x1C;
                for (s32 k = 0; k < (fn_1_E9188(slot) ? fn_1_E9374(fn_1_E9180(slot)) : 0); k++) {
                    void* item = fn_1_ECED4(fn_1_E9180(slot), k);
                    void* leaf = fn_1_ECE84(item);
                    if (leaf != NULL) {
                        fn_1_EC9BC(leaf, arg);
                    }
                    void* inner = fn_1_E91AC(item);
                    if (inner != NULL) {
                        for (s32 n = 0; n < fn_1_E9190(inner); n++) {
                            fn_1_ECA74(fn_1_E9350(inner, n), arg);
                        }
                    }
                }
            }
        }
    }
}
