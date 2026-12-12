// REL unit .text 0x1EDC44..0x1EE488.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame render submission for one scene entry. For every entry of the
// list at self+0x14 it rebinds the matrix, appends the entry's three nodes to
// the per-index render pools (append-only vectors with a grow call), runs the
// pools' retire callbacks, hands the resulting object to the global at
// list+0x28, and clears the two per-entry pools. Two vtable-driven passes
// bracket the frame and a 100-frame counter turns the two timer objects'
// readings into the smoothed milliseconds at self+0x4C/0x50. Names are local
// placeholders: only offsets, slots and call targets are verified from retail.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

extern "C" {
void fn_800282F4(void* vec, s32 count, s32 size);
void fn_800590E4(void* object);
void fn_800A6E3C(void* dst, void* src);
void fn_800F7BCC(void* scene, void* pool, s32 index);
void fn_800FD04C(void* renderer, void* matrix);

extern void* lbl_1_bss_53298;
extern float lbl_1_rodata_173E0;  // 100.0
extern double lbl_1_rodata_173E8;
}

struct VtObj {
    void** vt;  // +0x00
};

struct Pool {
    u8 pad00[8];
    s32 count;                        // +0x08
    s32 capacity;                     // +0x0C
    void** items;                     // +0x10
    u8 pad14[8];
    void (*callback)(void*, void*);    // +0x1C
};

struct RefCounted;

struct Node {
    u8 pad00[8];
    s16 field8;  // +0x08
    s16 fieldA;  // +0x0A
};

// The object at self+0x14: a list plus parallel pointer arrays.
struct EntryList {
    u8 pad00[0x10];
    s32 count;         // +0x10
    u8 pad14[0x230];
    s32 field244;      // +0x244
    u8 pad248[0x18];
    void (*field260)(s32);  // +0x260
};

struct Main {
    u8 pad00[8];
    VtObj* field08;  // +0x08
    VtObj* field0C;  // +0x0C
    u8 field10;      // +0x10
    u8 pad11[3];
    EntryList* field14;  // +0x14
    u8 pad18[0x20];
    Node* field38;       // +0x38
    Node* field3C;       // +0x3C
    VtObj* field40;      // +0x40
    VtObj* field44;      // +0x44
    s32 field48;         // +0x48
    float field4C;       // +0x4C
    float field50;       // +0x50
    VtObj* field54;      // +0x54
};

static inline void appendVertex(Pool* pool, void* value) {
    s32 n = pool->count;
    if (n < pool->capacity) {
        pool->count = n + 1;
    } else {
        fn_800282F4(pool, n + 1, 4);
    }
    pool->items[n] = value;
}

static inline void releaseRef(void* object) {
    if (object != 0) {
        struct Ref {
            u8 pad00[4];
            s32 count;  // +0x04
        }* ref = (struct Ref*)object;
        ref->count--;
        if ((ref->count & 0x7FFFFF) == 0) {
            fn_800590E4(object);
        }
    }
}

extern "C" void fn_1_1EDC44(void* arg0) {
    Main* self = (Main*)arg0;
    char* m = (char*)arg0;
    if (self->field14 != 0) {
        VtObj* obj54 = self->field54;
        VtObj* obj0C = self->field0C;
        char* r30 = *(char**)((char*)obj0C + 0x34);
        if (obj54 != 0) {
            ((void (*)(void*, void*))obj54->vt[0x50 / 4])(obj54, *(void**)((char*)obj0C + 0x3C));
        }
        s32 i = 0;
        s32 off = 0;
        while (i < self->field14->count) {
            EntryList* list = self->field14;
            list->field244 = i;
            if (list->field260 != 0) {
                list->field260(i);
            }
            VtObj* obj08 = self->field08;
            void* entry58 = *(void**)(m + 0x58 + off);
            ((void (*)(void*, s32, void*))obj08->vt[0x31C / 4])(obj08, 0, entry58);
            if (self->field10 != 0) {
                VtObj* renderer = self->field0C;
                ((void (*)(void*))renderer->vt[0x70 / 4])(renderer);
                self->field10 = 1;
            }
            fn_800FD04C(self->field0C, *(void**)(m + 0x68 + off));
            fn_800A6E3C((char*)self->field0C + 0x110, *(void**)(m + 0x58 + off));
            VtObj* obj44 = self->field44;
            ((void (*)(void*))obj44->vt[0x60 / 4])(obj44);

            Node* node38 = self->field38;
            s32 index1 = node38->fieldA + *(s32*)(r30 + 0x44 + node38->field8 * 4);
            void* base = *(void**)(*(char**)(r30 + 0x10) + 0x10);
            Pool* pool1 = (Pool*)*(void**)((char*)base + index1 * 4);
            appendVertex(pool1, node38);
            fn_800F7BCC(r30, pool1, index1);

            Node* node3C = self->field3C;
            s32 index2 = node3C->fieldA + *(s32*)(r30 + 0x44 + node3C->field8 * 4);
            Pool* pool2 = (Pool*)*(void**)((char*)base + index2 * 4);
            appendVertex(pool2, node3C);
            fn_800F7BCC(r30, pool2, index2);

            Node* node14 = *(Node**)((char*)list + off + 0x14);
            s32 index3 = node14->fieldA + *(s32*)(r30 + 0x44 + node14->field8 * 4);
            Pool* pool3 = (Pool*)*(void**)((char*)base + index3 * 4);
            appendVertex(pool3, node14);
            fn_800F7BCC(r30, pool3, index3);

            VtObj* renderer = self->field0C;
            ((void (*)(void*, void*))renderer->vt[0x58 / 4])(renderer, *(void**)((char*)list + off + 0x18));

            Node* n1 = *(Node**)((char*)list + off + 0x14);
            s32 index4 = n1->fieldA + *(s32*)(r30 + 0x44 + n1->field8 * 4);
            Pool* pool4 = (Pool*)*(void**)((char*)base + index4 * 4);
            if (pool4->callback != 0) {
                pool4->callback(pool4->items[pool4->count - 1], *(void**)(r30 + 0x30));
            }
            pool4->count = pool4->count - 1;
            fn_800F7BCC(r30, pool4, index4);

            Node* n2 = self->field3C;
            s32 index5 = n2->fieldA + *(s32*)(r30 + 0x44 + n2->field8 * 4);
            Pool* pool5 = (Pool*)*(void**)((char*)base + index5 * 4);
            if (pool5->callback != 0) {
                pool5->callback(pool5->items[pool5->count - 1], *(void**)(r30 + 0x30));
            }
            pool5->count = pool5->count - 1;
            fn_800F7BCC(r30, pool5, index5);

            Node* n3 = self->field38;
            s32 index6 = n3->fieldA + *(s32*)(r30 + 0x44 + n3->field8 * 4);
            Pool* pool6 = (Pool*)*(void**)((char*)base + index6 * 4);
            if (pool6->callback != 0) {
                pool6->callback(pool6->items[pool6->count - 1], *(void**)(r30 + 0x30));
            }
            pool6->count = pool6->count - 1;
            fn_800F7BCC(r30, pool6, index6);

            VtObj* obj44b = self->field44;
            ((void (*)(void*))obj44b->vt[0x64 / 4])(obj44b);
            self->field10 = 1;
            VtObj* obj40 = self->field40;
            ((void (*)(void*))obj40->vt[0x60 / 4])(obj40);

            char* renderer0C = (char*)self->field0C;
            char* flags = *(char**)(renderer0C + 0x44);
            *(s32*)(flags + 0x0C) |= 4;

            VtObj* obj0Cb = self->field0C;
            void* newRef = ((void* (*)(void*))obj0Cb->vt[0x6C / 4])(obj0Cb);
            if (newRef != 0) {
                ((struct Ref { u8 pad00[4]; s32 count; }*)newRef)->count++;
            }
            void** slot28 = (void**)(m + 0x28 + off);
            releaseRef(*slot28);
            *slot28 = newRef;

            char* flags2 = *(char**)((char*)self->field0C + 0x44);
            *(s32*)(flags2 + 0x0C) &= ~4;

            Pool* pool234 = *(Pool**)((char*)list + off + 0x234);
            if (pool234 != 0) {
                s32 n = pool234->count;
                for (s32 k = 0; k < n; k++) {
                    VtObj* item = (VtObj*)pool234->items[k];
                    ((void (*)(void*, void*))item->vt[0x54 / 4])(item, self->field08);
                }
                n = pool234->count;
                for (s32 k = 0; k < n; k++) {
                    releaseRef(pool234->items[k]);
                }
                n = pool234->count;
                for (s32 k = 0; k < n; k++) {
                    pool234->items[k] = 0;
                }
                pool234->count = 0;
            }

            VtObj* obj54b = self->field54;
            if (obj54b != 0) {
                ((void (*)(void*, void*))obj54b->vt[0x54 / 4])(obj54b, *(void**)((char*)self->field0C + 0x3C));
            }

            Pool* pool224 = *(Pool**)((char*)list + off + 0x224);
            if (pool224 != 0) {
                s32 n = pool224->count;
                char* slot28b = *(char**)(m + 0x28 + off);
                Pool* dest = *(Pool**)(slot28b + 0x0C);
                for (s32 k = 0; k < n; k++) {
                    appendVertex(dest, pool224->items[k]);
                }
                n = pool224->count;
                for (s32 k = 0; k < n; k++) {
                    releaseRef(pool224->items[k]);
                }
                n = pool224->count;
                for (s32 k = 0; k < n; k++) {
                    pool224->items[k] = 0;
                }
                pool224->count = 0;
            }

            VtObj* ref28 = (VtObj*)*(void**)(m + 0x28 + off);
            ((void (*)(void*, void*))ref28->vt[0x54 / 4])(ref28, self->field08);
            releaseRef(*(void**)(m + 0x28 + off));
            *(void**)(m + 0x28 + off) = 0;

            VtObj* obj40b = self->field40;
            ((void (*)(void*))obj40b->vt[0x64 / 4])(obj40b);
            self->field48++;
            if (self->field48 > 100) {
                VtObj* timer40 = self->field40;
                float f1 = (float)(100.0 * (double)((float (*)(void*))timer40->vt[0x58 / 4])(timer40));
                self->field4C = f1 / (float)self->field48;
                VtObj* timer44 = self->field44;
                float f2 = (float)(100.0 * (double)((float (*)(void*))timer44->vt[0x58 / 4])(timer44));
                self->field50 = f2 / (float)self->field48;
                VtObj* timer40b = self->field40;
                ((void (*)(void*))timer40b->vt[0x68 / 4])(timer40b);
                VtObj* timer44b = self->field44;
                ((void (*)(void*))timer44b->vt[0x68 / 4])(timer44b);
                self->field48 = 0;
            }

            VtObj* obj54c = self->field54;
            if (obj54c != 0) {
                ((void (*)(void*, void*))obj54c->vt[0x58 / 4])(obj54c, *(void**)((char*)self->field0C + 0x3C));
                VtObj* obj54d = self->field54;
                ((void (*)(void*, void*))obj54d->vt[0x5C / 4])(obj54d, self->field0C);
            }

            i++;
            off += 4;
        }
    }
    VtObj* renderer = self->field0C;
    ((void (*)(void*))renderer->vt[0x70 / 4])(renderer);
    self->field10 = 0;
}
