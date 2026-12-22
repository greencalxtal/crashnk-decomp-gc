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
void* fn_8003A77C(void*);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32);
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
            v = fn_8004679C(v);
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

// Named object looked up through the class (igObject ends at slot 0x4C).
class IniPath;
struct IniPathRef {  // owns one reference
    IniPathRef(IniPath* p) : _p(p) {}
    inline ~IniPathRef();
    IniPath* _p;
};

class IniPath : public igObject {
public:
    // returned through a hidden pointer (retail: r3 = result, r4 = this)
    virtual IniPathRef resolve(const char* text);      // 0x50
    char* name;                                        // 0x08
};

IniPathRef::~IniPathRef() { if (_p) _p->release(); }

struct NameRef {  // owns one count of an interned string
    NameRef(char* p) : _p(p) {}
    ~NameRef() { releaseString(_p); }
    char* _p;
};

static inline igS32 openFile(void* self, const char* name) {
    return (igS32)(*(igObjectVt2**)((char*)self + 0xC))->v0x058((void*)name, (void*)"r");
}

static inline igS32 openResolved(void* self, IniPath* path, const char* text) {
    const IniPathRef& ref = path->resolve(text);
    const char* name = ref._p->name;
    if (!name)
        name = lbl_801FC674;
    return openFile(self, name);
}

extern "C" igS32 fn_800617F0(void* self, const char* name, const char* fieldName) {
    NameRef text(name ? intern(name) : 0);
    if (!text._p || strlen(text._p) == 0) {
        char* ini = intern("alchemy.ini");
        releaseString(text._p);
        text._p = ini;
    }
    igS32 ok = openFile(self, text._p);
    if (ok == 0) {
        if (!fieldName || strlen(fieldName) == 0)
            fieldName = fn_8001D248(lbl_802329D0);
        if (fieldName && strlen(fieldName) != 0) {
            igRef<IniPath> path;
            path._p = (IniPath*)fn_8003A77C(fn_8005A8B4(self));
            IniPath* p = path._p;
            char* interned = intern(fieldName);
            releaseString(p->name);
            p->name = interned;
            ok = openResolved(self, path._p, text._p);
        }
    }
    if (ok == 0) {
        IniPathRef path((IniPath*)fn_8003A77C(fn_8005A8B4(self)));
        const char* def = fn_8001D250(lbl_802329D0);
        IniPath* p = path._p;
        char* interned = intern(def);
        releaseString(p->name);
        p->name = interned;
        ok = openResolved(self, path._p, text._p);
    }
    if (ok == 0)
        return 0;
    fn_80062F98(self);
    fn_80063050(self, *(void**)((char*)self + 0xC), 1);
    (*(igObjectVt0**)((char*)self + 0xC))->v0x05C();
    return 1;
}
