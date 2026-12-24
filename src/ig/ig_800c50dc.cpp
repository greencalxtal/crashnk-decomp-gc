// ig unit .text 0x800C50DC-0x800C5108
#include "ig/ig_object.h"

class Named : public igObject {
public:
    const char* _08;   /* name */
    igS32 _0C;         /* index of the owning group */
    igObject* _10;     /* field */
};

class Group : public igObject {
public:
    igS32 _08;
    igS32 _0C;
    Named** _10;
    char* _14;         /* pooled name */
    igS32 _18;
};

template <class T>
class List : public igObject {
public:
    igS32 _08;         /* count */
    igS32 _0C;
    T** _10;

    igS32 indexOf(T* const& value) {
        for (igS32 i = 0; i < _08; i++)
            if (value == _10[i])
                return i;
        return -1;
    }
    void set(igS32 i, T* value) {
        if (value)
            value->addRef();
        if (_10[i])
            _10[i]->release();
        if (_08 && i >= 0 && i < _08)
            _10[i] = value;
    }
    void removeAll() {
        igS32 n = _08;
        for (igS32 i = 0; i < n; i++)
            if (_10[i])
                _10[i]->release();
        for (igS32 j = 0; j < _08; j++)
            _10[j] = 0;
        _08 = 0;
    }
};

struct Registry {
    igU8 _00[0x128];
    List<Group>* _128;
    List<Named>* _12C;
};

extern "C" igS32 fn_800C50DC(Registry* self, igS32 index) {
    if (index >= 0x2F)
        return self->_12C->_10[index - 0x2F]->_0C;
    return -1;
}
