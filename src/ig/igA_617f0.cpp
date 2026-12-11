// Engine unit .text 0x800617F0..0x80061C88: opens an object's ini stream.
// The requested name is interned (or "alchemy.ini" when it is empty); when
// the open fails it retries with the field name and then with the class's
// default name, and on success commits the stream to the object (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern void* lbl_802333A8;
extern char* lbl_801FC674;
char* fn_8001D248(igContext* ctx);
char* fn_8001D250(igContext* ctx);
void* fn_8003A77C();
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C();
void* fn_800468DC(void* pool, const char* text);
void* fn_8005A8B4(void* self);
void fn_80062F98(void* self);
void fn_80063050(void* self, void* file, igU8 flag);
igU32 strlen(const char* s);
}

static inline void ensurePool() {
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C();
        lbl_802333A8 = (void*)v;
    }
}

static inline char* intern(const char* text) {
    ensurePool();
    return (char*)fn_800468DC(lbl_802333A8, text);
}

static inline void releaseString(char* s) {
    if (!s)
        return;
    igStringHeader* h = (igStringHeader*)(s - 8);
    if (--h->count == 0)
        fn_8006BD54(h->block, h);
}

extern "C" igS32 fn_800617F0(void* self, const char* name, const char* fieldName) {
    char* text;
    if (!name)
        text = 0;
    else
        text = intern(name);
    if (!text || strlen(text) == 0) {
        char* ini = intern("alchemy.ini");
        releaseString(text);
        text = ini;
    }
    void* file = *(void**)((char*)self + 0xC);
    igS32 ok = (igS32)((igObjectVt2*)file)->v0x058(text, (void*)"r");
    if (ok == 0) {
        if (!fieldName || strlen(fieldName) == 0)
            fieldName = fn_8001D248(lbl_802329D0);
        if (fieldName && strlen(fieldName) != 0) {
            fn_8005A8B4(self);
            void* path1 = fn_8003A77C();
            char* n1 = intern(fieldName);
            releaseString(*(char**)((char*)path1 + 8));
            *(char**)((char*)path1 + 8) = n1;
            void* ref1 = 0;
            ((igObjectVt3*)path1)->v0x050(&ref1, path1, text);
            char* nm1 = *(char**)((char*)ref1 + 8);
            if (!nm1)
                nm1 = lbl_801FC674;
            ok = (igS32)((igObjectVt2*)file)->v0x058(nm1, (void*)"r");
            if (ref1)
                ((igObject*)ref1)->release();
            if (path1)
                ((igObject*)path1)->release();
        }
    }
    if (ok == 0) {
        fn_8005A8B4(self);
        void* path2 = fn_8003A77C();
        char* def = fn_8001D250(lbl_802329D0);
        char* n2 = intern(def);
        releaseString(*(char**)((char*)path2 + 8));
        *(char**)((char*)path2 + 8) = n2;
        void* ref2 = 0;
        ((igObjectVt3*)path2)->v0x050(&ref2, path2, text);
        char* nm2 = *(char**)((char*)ref2 + 8);
        if (!nm2)
            nm2 = lbl_801FC674;
        ok = (igS32)((igObjectVt2*)file)->v0x058(nm2, (void*)"r");
        if (ref2)
            ((igObject*)ref2)->release();
        if (path2)
            ((igObject*)path2)->release();
    }
    if (ok == 0) {
        releaseString(text);
        return 0;
    }
    fn_80062F98(self);
    fn_80063050(self, *(void**)((char*)self + 0xC), 1);
    ((igObjectVt0*)file)->v0x05C();
    releaseString(text);
    return 1;
}
