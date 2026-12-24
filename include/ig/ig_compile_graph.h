#ifndef IG_COMPILE_GRAPH_H
#define IG_COMPILE_GRAPH_H

/* Types shared by the graph compile units 0x80103300..0x80105698: the
 * traversal (0x208 bytes, vtable lbl_80216B18) and the object that owns the
 * compiled graph. Names are by offset; offsets are read from the retail code. */

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

/* The list layout: count +8, capacity +0xC, data +0x10. */
struct CgList : public igObject {
    igS32 _08;
    igS32 _0C;
    void** _10;

    igS32 indexOf(void* const& value) {
        for (igS32 i = 0; i < _08; i++)
            if (value == _10[i])
                return i;
        return -1;
    }
    igS32 indexFrom(void* const& value, igS32 i) {
        for (; i < _08; i++)
            if (value == _10[i])
                return i;
        return -1;
    }
    /* Stores without touching reference counts. */
    void put(igS32 i, void* value) {
        if (_08 && i >= 0 && i < _08)
            _10[i] = value;
    }
    void removeAll() {
        igS32 n = _08;
        for (igS32 i = 0; i < n; i++)
            if (_10[i])
                ((igObject*)_10[i])->release();
        igS32 m = _08;
        for (igS32 j = 0; j < m; j++)
            _10[j] = 0;
        _08 = 0;
    }
};

extern "C" {
void fn_800282F4(void* list, igS32 n, igS32 elemSize);
void fn_800288A4(void* list, igS32 index);
void fn_8005B9F8(void* list, void* value);
void* fn_8005A648(void* self, igU32 size);
void fn_8005A814(void* self, void* block);
}

/* Inline append, no reference taken. */
static inline void cgAppend(CgList* list, void* value) {
    igS32 n = list->_08;
    if (n < list->_0C)
        list->_08 = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    list->_10[n] = value;
}

/* The second array class: data +0x10, count +0x14, capacity +0x18. */
struct CgArray : public igObject {
    igU32 _08;
    void* _0C;
    void** _10;
    igU32 _14;
    igU32 _18;

    void setCount(igU32 n) {
        if (_18 < n) {
            if (_0C)
                fn_8005A814(this, _0C);
            if (_10)
                fn_8005A814(this, _10);
            _10 = (void**)fn_8005A648(this, n * 4);
            _18 = n;
        }
        _14 = n;
    }
};

/* Calls with no argument besides the object. */
class CgVt {
public:
    IG_MWCC_VT_HEADER();
    virtual void v008();
    virtual void v00C();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01C();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02C();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03C();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04C();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05C();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void* v06C();
    virtual void v070();
};

struct CgTraversal : public igObject {
    igU8 _08[0x34 - 0x08];
    void* _34;          /* stack of attributes */
    igU8 _38[0xE8 - 0x38];
    void* _E8;
    igU8 _EC[0x1D8 - 0xEC];
    CgList* _1D8;
    CgList* _1DC;
    CgList* _1E0;
    igU8 _1E4;
    igU8 _1E5[3];
    igObject* _1E8;
    igObject* _1EC;
    igU8 _1F0;
    igU8 _1F1[3];
    CgList* _1F4;
    CgList* _1F8;
    igU8 _1FC[0x208 - 0x1FC];
};

#endif /* IG_COMPILE_GRAPH_H */
