// main_rel unit .text 0x2315E0-0x2321F8: SsManager methods (per-part values,
// body add/remove, creation of named items) and the 8-byte vector insert the
// body listener lists use.
#include "rel/vv_stencil_ops.h"

struct SsPartData {
    u8 pad0[0x1D0];
    void* f1D0;  // 0x1D0
};

struct SsPart {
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
    virtual SsPartData* v38();
    u8 pad4[0x14 - 4];
    const char* name;  // 0x14
};

struct SsPartSet {
    u8 pad0[0xF8];
    s32 count;       // 0xF8
    SsPart** parts;  // 0xFC
};

struct SsAlloc {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* v1C(u32 size);
};

struct SsListener {
    void* listener;  // 0x0
    u32 data;        // 0x4
};

struct SsListenerVec {
    u32 cap;           // 0x0
    u32 size;          // 0x4
    SsListener* begin;  // 0x8
};

struct SsNode {
    u8 pad0[8];
    SsListenerVec listeners;  // 0x08 (size 0x0C, begin 0x10)
};

struct SsModel {
    u8 pad0[0x28C];
    s32 count;      // 0x28C
    SsNode** nodes;  // 0x290
};

struct SsBody {
    u8 pad0[0x94];
    void* f94;  // 0x94
};

struct SsNodeArray {
    SsNode** data;  // 0x0
    s32 size;       // 0x4
    u32 cap;        // 0x8
};

// SsManager::f74: its listener base sits at +8
struct SsWatcher {
    u8 pad0[0x1C];
    SsNodeArray nodes;  // 0x1C

    void* asListener() { return this != 0 ? (u8*)this + 8 : 0; }
    int find(const SsNode* node) const {
        for (int i = 0; i < nodes.size; i++) {
            if (nodes.data[i] == node) return i;
        }
        return -1;
    }
};

struct SsParams {
    s32 type;       // 0x00
    f32 f4;         // 0x04
    u32 pad8[2];    // 0x08
    f32 rot[9];     // 0x10
    f32 pos[3];     // 0x34
    u32 pad40[4];   // 0x40
    f32 f50;        // 0x50
} __attribute__((aligned(16)));

extern "C" {
int fn_8003D900(const char* a, const char* b, int n);
unsigned long strlen(const char* s);
char* strcpy(char* dst, const char* src);
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
extern char __files[];
extern char lbl_1_data_33DD8[];
extern f32 lbl_1_bss_68C00[];
extern f32 lbl_1_bss_68C70[];
void fn_1_27B294(void* world, void* a, void* b);
void fn_1_27B2B8(void* world, void* a, void* b);
void* fn_1_27B2DC(void* world);
void fn_1_27B13C(void* world, void* body);
void fn_1_27B0C8(void* world, void* body);
SsListener* fn_1_97CE0(void* list, SsListener* pos);
int fn_1_2A6C20(void* node, void* listener);
void fn_1_2F2114(void* rot, void* quat);
void* fn_1_236D64(u32 size, int align);
void* fn_1_28F4A8(void* p);
void fn_1_290C98(void* p, f32 value);
void fn_1_2919C0(void* p, void* params);
void fn_1_2921D8(void* p, void* arg);
void fn_1_23C72C(void* dst, void* item, void* a, void* b);
void* fn_1_236CD0(u32 size, int align);
void fn_1_2321F8(void* v, int flags);
void fn_1_231E50(SsListenerVec* v, SsListener* pos, u32 n, const SsListener* value);
}

// Gives every part of the object's items the value of the first name prefix it
// matches, or def.
extern "C" void fn_1_2315E0(SsManager* self, void* key, const char** names, void** values, void* def) {
    int index = ssFind(self, key);
    if (index == -1) return;
    void* skin = *((SsHost*)self->arr.data[index].obj)->f20->f0F8;
    for (int k = 0; k < (s32)self->arr.data[index].fC; k++) {
        void* item = 0;
        int i = ssFind(self, key);
        if (i != -1 && k >= 0 && k < (s32)self->arr.data[i].fC) {
            item = ((SsHost*)self->f64)->f10->items[k + self->arr.data[i].f8];
        }
        SsPartSet* set = (SsPartSet*)fn_1_253160(skin, item);
        for (int m = 0; m < set->count; m++) {
            SsPart* part = set->parts[m];
            const char* name = part->name;
            void* value = def;
            for (int n = 0; names[n] != 0; n++) {
                if (fn_8003D900(name, names[n], strlen(names[n])) == 0) {
                    value = values[n];
                    break;
                }
            }
            part->v38()->f1D0 = value;
        }
    }
}

extern "C" void fn_1_2317B4(SsManager* self, int on, void* a, void* b) {
    SsHost* host = (SsHost*)self->f64;
    if (host == 0) return;
    if (on) {
        fn_1_27B294(host->f14, a, b);
        fn_1_27B294(((SsHost*)self->f64)->f14, b, a);
    } else {
        fn_1_27B2B8(host->f14, a, b);
        fn_1_27B2B8(((SsHost*)self->f64)->f14, b, a);
    }
}

extern "C" void* fn_1_231854(SsManager* self) {
    SsHost* host = (SsHost*)self->f64;
    return host != 0 ? fn_1_27B2DC(host->f14) : 0;
}

// Removes a model: detaches the watcher from each of its nodes.
extern "C" void fn_1_23188C(SsManager* self, SsModel* model) {
    fn_1_27B13C(((SsHost*)self->f64)->f14, model);
    SsWatcher* watcher = (SsWatcher*)self->f74;
    for (int k = 0; k < model->count; k++) {
        SsNode* node = model->nodes[k];
        int index = watcher->find(node);
        if (index >= 0 && index < watcher->nodes.size) {
            void* listener = watcher->asListener();
            SsListener* p = node->listeners.begin;
            while (p < node->listeners.begin + node->listeners.size) {
                if (p->listener == listener)
                    p = fn_1_97CE0(&node->listeners, p);
                else
                    p++;
            }
            watcher->nodes.data[index] = watcher->nodes.data[--watcher->nodes.size];
        }
    }
}

extern "C" void fn_1_2319B8(SsManager* self, SsBody* body) {
    fn_1_27B13C(((SsHost*)self->f64)->f14, body->f94);
}

// Adds a model: attaches the watcher to each node it does not yet follow.
extern "C" void fn_1_2319E4(SsManager* self, SsModel* model) {
    SsWatcher* watcher = (SsWatcher*)self->f74;
    for (int k = 0; k < model->count; k++) {
        SsNode* node = model->nodes[k];
        if (watcher->find(node) != -1) continue;
        void* listener = watcher->asListener();
        if (!fn_1_2A6C20(node, listener)) {
            SsListener entry;
            entry.listener = listener;
            entry.data = 0;
            fn_1_231E50(&node->listeners, node->listeners.begin + node->listeners.size, 1, &entry);
        }
        SsNodeArray* arr = &watcher->nodes;
        if (arr->size == (s32)(arr->cap & 0x7FFFFFFF)) {
            fn_1_236A84(arr, arr->size != 0 ? arr->size << 1 : 1, 4);
        }
        arr->data[arr->size++] = node;
    }
    fn_1_27B0C8(((SsHost*)self->f64)->f14, model);
}

extern "C" void fn_1_231B3C(SsManager* self, SsBody* body) {
    fn_1_27B0C8(((SsHost*)self->f64)->f14, body->f94);
}

// Builds a named item from a transform (lbl_1_bss_68C00 rotation, pos) and
// appends it to the host; returns the item's name copy, or 0 without memory.
extern "C" void* fn_1_231B68(SsManager* self, const char* name, void* a, f32* pos, f32 f1,
                             f32 f2) {
    SsParams params;
    f32 quatRot[9];
    params.type = 1;
    params.f4 = lbl_1_rodata_17A68;
    params.f50 = lbl_1_rodata_17A68;
    params.rot[0] = lbl_1_bss_68C00[0];
    params.rot[1] = lbl_1_bss_68C00[1];
    params.rot[2] = lbl_1_bss_68C00[2];
    params.rot[3] = lbl_1_bss_68C00[3];
    params.rot[4] = lbl_1_bss_68C00[4];
    params.rot[5] = lbl_1_bss_68C00[5];
    params.rot[6] = lbl_1_bss_68C00[6];
    params.rot[7] = lbl_1_bss_68C00[7];
    params.rot[8] = lbl_1_bss_68C00[8];
    params.pos[0] = lbl_1_bss_68C00[9];
    params.pos[1] = lbl_1_bss_68C00[10];
    params.pos[2] = lbl_1_bss_68C00[11];
    params.f4 = f1;
    params.f50 = f2;
    fn_1_2F2114(quatRot, lbl_1_bss_68C70);
    params.rot[0] = quatRot[0];
    params.rot[1] = quatRot[1];
    params.rot[2] = quatRot[2];
    params.rot[3] = quatRot[3];
    params.rot[4] = quatRot[4];
    params.rot[5] = quatRot[5];
    params.rot[6] = quatRot[6];
    params.rot[7] = quatRot[7];
    params.rot[8] = quatRot[8];
    params.pos[0] = pos[0];
    params.pos[1] = pos[1];
    params.pos[2] = pos[2];

    u8* item = (u8*)fn_1_236D64(0x2B0, 8);
    *(s32*)(item + 4) = 0x2B0;  // retail stores before the null check
    if (item != 0) item = (u8*)fn_1_28F4A8(item);
    fn_1_290C98(item, f2);
    fn_1_2919C0(item, &params);
    if (self->f20 != 0) fn_1_2921D8(item, self->f20);
    fn_1_23C72C(self->f64, item, a, lbl_1_bss_68C70);

    char* copy = (char*)((SsAlloc*)self->f0)->v1C(strlen(name) + 1);
    if (copy == 0) {
        fn_1_23C880(self->f64, item);
        delete (SsDeletable*)item;
        return 0;
    }
    strcpy(copy, name);
    SsEntry* e = self->arr.grow();
    e->obj = copy;
    e->flag = 1;
    e->f8 = ((SsHost*)self->f64)->f10->count - 1;
    e->fC = 1;
    return e->obj;
}

// Deleting destructor.
extern "C" void* fn_1_231E0C(void* self, short flags) {
    if (self != 0 && flags > 0) fn_1_236F64(self, 6, 0x12);
    return self;
}

static inline void ssCopy(SsListener* dst, const SsListener* src) {
    if (dst != 0) *dst = *src;
}

// vector<SsListener>::insert(pos, n, value)
extern "C" void fn_1_231E50(SsListenerVec* v, SsListener* pos, u32 n, const SsListener* value) {
    if (n == 0) return;
    if (n > 0x1FFFFFFF || v->size > 0x1FFFFFFF - n) {
        fprintf(&__files[0xA0], lbl_1_data_33DD8);
        abort();
    }
    u32 need = v->size + n;
    if (need <= v->cap) {
        SsListener* end = v->begin + v->size;
        u32 after = (u32)(end - pos);
        u32 left = n;
        const SsListener* val = value;
        if (left > after) {
            SsListener* dst = end;
            while (left > after) {
                ssCopy(dst, value);
                dst++;
                left--;
                v->size++;
            }
            for (SsListener* src = pos; src < end; src++, dst++) {
                ssCopy(dst, src);
                v->size++;
            }
        } else {
            SsListener* dst = end;
            for (SsListener* src = end - n; src < end; src++, dst++) {
                ssCopy(dst, src);
                v->size++;
            }
            SsListener* shiftend = pos + (after - n);
            SsListener* dst2 = end;
            if (pos + n <= val && val < end) val += n;
            while (shiftend > pos) {
                shiftend--;
                dst2--;
                *dst2 = *shiftend;
            }
        }
        for (SsListener* d = pos; left != 0; left--, d++) *d = *val;
    } else {
        SsListenerVec tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.begin = 0;
        u32 newcap = 1;
        if (v->cap != 0) newcap = v->cap;
        while (need > newcap) {
            if (newcap < 0x0FFFFFFF)
                newcap *= 2;
            else
                newcap = 0x1FFFFFFF;
        }
        SsListener* out = (SsListener*)fn_1_236CD0(newcap * 8, 0xE);
        tmp.cap = newcap;
        tmp.begin = out;
        SsListener* last = v->begin + v->size;
        SsListener* src = v->begin;
        for (; src < pos; src++, out++) {
            ssCopy(out, src);
            tmp.size++;
        }
        for (u32 left = n; left != 0; left--, out++) {
            ssCopy(out, value);
            tmp.size++;
        }
        for (; src < last; src++, out++) {
            ssCopy(out, src);
            tmp.size++;
        }
        if (&tmp != v) {
            u32 c = tmp.cap;
            tmp.cap = v->cap;
            v->cap = c;
            SsListener* b = tmp.begin;
            tmp.begin = v->begin;
            v->begin = b;
            u32 s = tmp.size;
            tmp.size = v->size;
            v->size = s;
        }
        fn_1_2321F8(&tmp, -1);
    }
}
