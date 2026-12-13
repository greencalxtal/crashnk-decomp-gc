// REL unit .text 0x213E90..0x213FE0: fetch an object into a holder
// via fn_8005A8D8(&sp8, arg1, fn_8005A8B4(arg1), 0), copy it (addref),
// release the temporary, then store it to *out when its vtable slot
// +0x5C returns nonzero (addref *out, release the copy), else store
// null. Explicit reference choreography matching retail.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

static inline void releaseRef(RefObj* o) {
    if (o != 0) {
        o->refs--;
        if ((o->refs & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" {
void fn_8005A8D8(RefObj** out, void* arg, void* arg2, int zero);
void* fn_8005A8B4(void* arg);
void fn_800590E4(void* p);
}

extern "C" void fn_1_213E90(RefObj** out, void* arg1) {
    RefObj* sp8;
    RefObj* spC;
    fn_8005A8D8(&sp8, arg1, fn_8005A8B4(arg1), 0);
    spC = sp8;
    if (sp8 != 0) {
        sp8->refs++;
    }
    releaseRef(sp8);
    if (spC == 0) {
        *out = 0;
        if (*out != 0) {
            (*out)->refs++;
        }
        releaseRef(spC);
        return;
    }
    u8 ok = ((u8 (**)(void*))spC->vt)[0x5C / 4](spC);
    if (ok == 0) {
        *out = 0;
        if (*out != 0) {
            (*out)->refs++;
        }
        releaseRef(spC);
    } else {
        *out = spC;
        if (*out != 0) {
            (*out)->refs++;
        }
        releaseRef(spC);
    }
}
