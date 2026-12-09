// Engine unit .text 0x80060ED8..0x80060F98: resolves one element value and
// stores its id into the output (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233394;
void fn_80045CE0();
void* fn_8002ACB4(void* owner, igS32 value);
}

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46();
    virtual void vf47(void* value, igS32 one); // +0xC4
};

extern "C" igS32 fn_80060ED8(void* self, igS32* dst, igS32* src, void* owner, igU8 flag) {
    if (owner && *src != -1) {
        igS32 v = *src;
        if (flag) {
            if (!lbl_80233394)
                fn_80045CE0();
            ((igVt*)lbl_80233394)->vf47(&v, 1);
        }
        void* obj = fn_8002ACB4(owner, v);
        if (obj)
            *dst = *(igS32*)((char*)obj + 0x18);
        else
            *dst = 0;
    } else {
        *dst = 0;
    }
    return 4;
}
