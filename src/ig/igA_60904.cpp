// Engine unit .text 0x80060904..0x80060938: vtable forwarder (1 function).
#include "ig/ig_object.h"

// The object vtable's slot at byte +0x80 (30 empty slots after the EABI
// header words).
class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void vf30(void** value); // +0x80
};

extern "C" void fn_80060904(void* self, void* value) {
    void* local = value;
    ((igVt*)self)->vf30(&local);
}
