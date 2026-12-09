// Engine unit .text 0x80060F98..0x80061140: resolves an element id, reports
// unknown ids through the engine error helper and notifies the owner
// (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80232B98;
extern igU8 lbl_80233938;
extern igU8 lbl_80233939;
extern char lbl_801FB428[];
extern char lbl_801FB4A4[];
void* fn_8005C034(void* owner, void* field, igS32 id);
igS32 fn_80064468(void* a, igS32 b, igS32 c, igS32 d, igS32* e, igS32 f);
}

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void* vf17(); // +0x4C
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46();
    virtual void vf47(void* value, igS32 one); // +0xC4
};

extern "C" igS32 fn_80060F98(void* self, igS32* src, igS32* dst, void* owner, igU8 flag) {
    if (owner && *src) {
        void* element = fn_8005C034(owner, lbl_80232B98, *src);
        if (*src && !element) {
            if (*(void**)((char*)self + 0x18)) {
                if (!lbl_80233938) {
                    void* meta = ((igVt*)self)->vf17();
                    igS32 r = fn_80064468(lbl_801FB428, *(igS32*)((char*)meta + 0x1C),
                                          *(igS32*)((char*)self + 0xC),
                                          *(igS32*)((char*)*(void**)((char*)self + 0x18) + 0x1C),
                                          (igS32*)src, *src);
                    if (r == 2)
                        lbl_80233938 = 1;
                }
            } else {
                if (!lbl_80233939) {
                    void* meta = ((igVt*)self)->vf17();
                    igS32 r = fn_80064468(lbl_801FB4A4, *(igS32*)((char*)meta + 0x1C),
                                          (igS32)src, *src, 0, 0);
                    if (r == 2)
                        lbl_80233939 = 1;
                }
            }
        }
        if (element)
            *dst = *(igS32*)((char*)element + 0xC);
        else
            *dst = -1;
    } else {
        *dst = -1;
    }
    if (flag)
        ((igVt*)self)->vf47(dst, 1);
    return 4;
}
