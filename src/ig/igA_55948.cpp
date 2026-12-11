// Engine unit .text 0x80055948..0x80055A44: resolves a name through the
// object's +0xD8 slot, reports it, and releases the temporary (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FB518[];
extern char lbl_801F9E04[];
void fn_8005E220(void* a, ...);
void fn_8005E4F8();
void fn_8006BD54(void* block, void* header);
}

static inline void releaseString(char* s) {
    if (!s)
        return;
    igStringHeader* h = (igStringHeader*)(s - 8);
    if (--h->count == 0)
        fn_8006BD54(h->block, h);
}

class NameRef {
public:
    NameRef() : _p(0) {}
    NameRef(const NameRef& o) : _p(o._p) {
        if (_p)
            (*(igS32*)(_p - 4))++;
    }
    inline ~NameRef() { if (_p) releaseString(_p); }
    char* _p;
};

class ObjVt {
public:
    virtual void* v0x008(void* a, void* b, void* c);
    virtual void* v0x00C(void* a, void* b, void* c);
    virtual void* v0x010(void* a, void* b, void* c);
    virtual void* v0x014(void* a, void* b, void* c);
    virtual void* v0x018(void* a, void* b, void* c);
    virtual void* v0x01C(void* a, void* b, void* c);
    virtual void* v0x020(void* a, void* b, void* c);
    virtual void* v0x024(void* a, void* b, void* c);
    virtual void* v0x028(void* a, void* b, void* c);
    virtual void* v0x02C(void* a, void* b, void* c);
    virtual void* v0x030(void* a, void* b, void* c);
    virtual void* v0x034(void* a, void* b, void* c);
    virtual void* v0x038(void* a, void* b, void* c);
    virtual void* v0x03C(void* a, void* b, void* c);
    virtual void* v0x040(void* a, void* b, void* c);
    virtual void* v0x044(void* a, void* b, void* c);
    virtual void* v0x048(void* a, void* b, void* c);
    virtual void* v0x04C(void* a, void* b, void* c);
    virtual void* v0x050(void* a, void* b, void* c);
    virtual void* v0x054(void* a, void* b, void* c);
    virtual void* v0x058(void* a, void* b, void* c);
    virtual void* v0x05C(void* a, void* b, void* c);
    virtual void* v0x060(void* a, void* b, void* c);
    virtual void* v0x064(void* a, void* b, void* c);
    virtual void* v0x068(void* a, void* b, void* c);
    virtual void* v0x06C(void* a, void* b, void* c);
    virtual void* v0x070(void* a, void* b, void* c);
    virtual void* v0x074(void* a, void* b, void* c);
    virtual void* v0x078(void* a, void* b, void* c);
    virtual void* v0x07C(void* a, void* b, void* c);
    virtual void* v0x080(void* a, void* b, void* c);
    virtual void* v0x084(void* a, void* b, void* c);
    virtual void* v0x088(void* a, void* b, void* c);
    virtual void* v0x08C(void* a, void* b, void* c);
    virtual void* v0x090(void* a, void* b, void* c);
    virtual void* v0x094(void* a, void* b, void* c);
    virtual void* v0x098(void* a, void* b, void* c);
    virtual void* v0x09C(void* a, void* b, void* c);
    virtual void* v0x0A0(void* a, void* b, void* c);
    virtual void* v0x0A4(void* a, void* b, void* c);
    virtual void* v0x0A8(void* a, void* b, void* c);
    virtual void* v0x0AC(void* a, void* b, void* c);
    virtual void* v0x0B0(void* a, void* b, void* c);
    virtual void* v0x0B4(void* a, void* b, void* c);
    virtual void* v0x0B8(void* a, void* b, void* c);
    virtual void* v0x0BC(void* a, void* b, void* c);
    virtual void* v0x0C0(void* a, void* b, void* c);
    virtual void* v0x0C4(void* a, void* b, void* c);
    virtual void* v0x0C8(void* a, void* b, void* c);
    virtual void* v0x0CC(void* a, void* b, void* c);
    virtual void* v0x0D0(void* a, void* b, void* c);
    virtual void* v0x0D4(void* a, void* b, void* c);
    virtual NameRef v0x0D8(void* a, void* b);
};

extern "C" void fn_80055948(void* self, void* a, void* b, void* c) {
    NameRef name = ((ObjVt*)self)->v0x0D8((char*)a + *(igS32*)((char*)self + 8), 0);
    if (!c)
        c = lbl_801FB518;
    fn_8005E220(lbl_801F9E04, c, *(void**)((char*)self + 0xC), name._p);
    fn_8005E4F8();
}
