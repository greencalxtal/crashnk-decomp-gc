// Engine unit .text 0x8005D408..0x8005D548: object-array ref helpers.
#include "ig/ig_meta_class.h"

extern "C" {
void fn_8005D548(void*, igS32);
void fn_80058A5C(void*);
void fn_80058A58(void*);
}

extern "C" void fn_8005D408(void* self);
extern "C" void fn_8005D440(void* self);
extern "C" void fn_8005D484(void* self, igS32 index, igObject* value);
extern "C" void fn_8005D51C(void* self, igS32 index, igObject** value);
extern "C" igS32 fn_8005D540();

// The first 30 virtuals of the object vtable are not modelled; the call at
// +0x80 is what this unit needs.
class igObjectVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void setValue(igS32 value); // vtable +0x80
};

// Layout seen by fn_8005D484: data array at +8, two byte flags at +0x35/+0x3C.
struct igObjectArray {
    igU8 _00[8];
    igObject** _data;   // +8
    igU8 _0C[0x35 - 0x0C];
    igU8 _flag35;       // +0x35
    igU8 _36[0x3C - 0x36];
    igU8 _flag3C;       // +0x3C
};

extern "C" void fn_8005D408(void* self) {
    fn_8005D548(self, 0);
    fn_80058A5C(self);
}

extern "C" void fn_8005D440(void* self) {
    fn_80058A58(self);
    ((igObjectVt*)self)->setValue(0);
}

// Listed before fn_8005D484 so that -inline auto leaves the call: retail
// calls it instead of inlining it.
extern "C" void fn_8005D51C(void* self, igS32 index, igObject** value) {
    fn_8005D484(self, index, *value);
}

extern "C" void fn_8005D484(void* self, igS32 index, igObject* value) {
    igObjectArray* a = (igObjectArray*)self;
    // index is a byte offset into the data array (retail lwzx/stwx, no
    // scaling): the callers pass the field's offset straight through.
    igObject** slot = (igObject**)((char*)a->_data + index);
    igObject* old = *slot;
    if (a->_flag3C || a->_flag35) {
        if (value)
            value->addRef();
        if (old)
            old->release();
    }
    *(igObject**)((char*)a->_data + index) = value;
}

extern "C" igS32 fn_8005D540() {
    return 4;
}
