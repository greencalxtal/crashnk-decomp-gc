// Engine unit .text 0x8005E4F8..0x8005E598: flush two engine log streams
// (2 functions). Each notifies a global sink through vtable slot +0x74 and
// flushes one FILE of the __files array.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233860;
extern void* lbl_80233864;
extern char __files[];
int fflush(void*);
}

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void vf27(); // +0x74
};

extern "C" void fn_8005E4F8() {
    if (lbl_80233860)
        ((igVt*)lbl_80233860)->vf27();
    fflush(__files + 0x50);
}

extern "C" void fn_8005E548() {
    if (lbl_80233864)
        ((igVt*)lbl_80233864)->vf27();
    fflush(__files + 0xA0);
}
