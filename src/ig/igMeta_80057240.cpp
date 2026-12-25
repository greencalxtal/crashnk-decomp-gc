// Engine unit .text 0x80057240..0x800575A0: the generic meta object builder
// (retail fn_80057240, 0x360 bytes). Creates or finds the meta object of a
// class, fills its parent, name, size, abstract flag and creation hooks, and
// returns a counted reference to it.
#include "ig/ig_object.h"

// Opaque views of the meta object and of the engine context, by offset.
struct MetaView {
    igU8 _00[4];
    igU32 _refCount;         // +4 (igObject header)
    igU8 _08[0x1A - 0x08];
    igU8 _1A;
    igU8 _1B[0x24 - 0x1B];
    igU32 _24;
    igU8 _28[0x48 - 0x28];
    igU32 _48;
    void (*_4C)(MetaView*);
    igU8 _50[0x54 - 0x50];
    igU32 _54;
    igU32 _58;
    igU8 _5C[0x60 - 0x5C];
    igU32 _60;

    void addRef() { _refCount++; }
    void release() {
        _refCount--;
        if ((_refCount & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)this);
    }
};

struct CtxView {
    igU8 _00[0x34];
    void* _34;
    igU8 _38[0x60 - 0x38];
    void* _60;
    igS32 _64;
    void* _68;
};

// Counted reference to a meta object: copy adds a reference, assignment
// adopts the new object before dropping the old one, destroy releases.
class MetaRef {
public:
    MetaView* _p;
    MetaRef() : _p(0) {}
    MetaRef(const MetaRef& o) : _p(o._p) {
        if (_p)
            _p->addRef();
    }
    ~MetaRef() {
        if (_p)
            _p->release();
    }
    MetaRef& operator=(const MetaRef& o) {
        if (o._p)
            o._p->addRef();
        if (_p)
            _p->release();
        _p = o._p;
        return *this;
    }
    MetaRef& operator=(MetaView* p) {
        if (_p)
            _p->release();
        _p = p;
        return *this;
    }
};
typedef MetaRef (*MetaGetter)();

extern "C" char lbl_801FA1C8[];
extern "C" char* strcpy(char* dst, const char* src);
extern "C" char* strcat(char* dst, const char* src);
extern "C" void* fn_800575B0(void* ctx34);
extern "C" void fn_80056390(MetaView* meta, void* parent);
extern "C" void fn_800564E0(MetaView* meta, const char* name);
extern "C" void fn_80057028(MetaView* meta);
extern "C" void fn_800567D0(MetaView* meta);
extern "C" igObject* fn_800463D4(void* ctx34);
extern "C" void fn_80046340(igObject* registry, void* value);
extern "C" void fn_80057110(void* out, MetaView* meta, void* ctx60);
extern "C" igS32 fn_8006CD8C(void* table, const char* name);

extern "C" MetaRef fn_80057240(
    igU8 abstractFlag, MetaView** pStatic, MetaGetter parentGet,
    void* (*parentClass)(), void* (*ownClass)(), const char* name, igU32 size,
    igU32 (*defaultValue)(), igU32 a10, void (*fieldInit)(), void* a12,
    void** a13) {
    char buf[0x100];
    void* ctx34 = ((CtxView*)lbl_802329D0)->_34; // retail reads it even when unused
    if (*pStatic == 0) {
        strcpy(buf, lbl_801FA1C8);
        if (name)
            strcat(buf, name);
        *pStatic = (MetaView*)fn_800575B0(ctx34);
    }
    MetaView* meta = *pStatic;
    MetaRef tmp;
    if (!(meta->_24 & 8)) {
        meta->_24 |= 8;
        if (!(meta->_24 & 4)) {
            igU8 flag = 0;
            if (!(meta->_24 & 2)) {
                flag = 1;
                if (!(meta->_24 & 1)) {
                    tmp = parentGet();
                    fn_80056390(meta, parentClass());
                    meta->_24 |= 1;
                }
                fn_800564E0(meta, name);
                meta->_48 = size;
                meta->_58 = (igU32)ownClass;
                meta->_1A = abstractFlag;
                if (!abstractFlag) {
                    meta->_60 = defaultValue();
                    meta->_54 = a10;
                }
                if (fieldInit)
                    fieldInit();
                fn_80057028(meta);
                meta->_24 |= 2;
                if (((CtxView*)lbl_802329D0)->_64 &&
                    ((CtxView*)lbl_802329D0)->_60 &&
                    ((CtxView*)lbl_802329D0)->_68 &&
                    fn_8006CD8C(((CtxView*)lbl_802329D0)->_68, name) != -1) {
                    void* slot;
                    fn_80057110(&slot, meta, ((CtxView*)lbl_802329D0)->_60);
                }
            }
            fn_800567D0(meta);
            if (meta->_4C)
                meta->_4C(meta);
            if (!tmp._p)
                tmp = (MetaView*)fn_800463D4(((CtxView*)lbl_802329D0)->_34);
            if (a13) {
                for (igS32 i = 0; a13[i]; i++)
                    fn_80046340((igObject*)tmp._p, a13[i]);
            }
            if (flag && a12)
                fn_80046340((igObject*)tmp._p, a12);
            meta->_24 |= 4;
        }
        meta->_24 &= ~8;
    }
    return tmp;
}
