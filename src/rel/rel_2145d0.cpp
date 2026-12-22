// REL unit .text 0x2145D0..0x214798:
//   fn_1_2145D0: splits a path at its last slash; the directory goes to the
//     shared string table (index at +0x20), the file name to the string pool
//     (refcounted string at +0x1C).
//   fn_1_2146F4: joins the two parts again into `out`.
//   fn_1_214754: calls slot +0x5C, clears +0x24 and +0xC, returns its result.
//
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

#include "ig/ig_object.h"
#include "string.h"

class Clip : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual bool v5C(void* arg);

    igU32 _08;
    igU32 _0C;
    igU8 _10[0xC];
    char* fileName;     // 0x1C
    int directory;      // 0x20
    int state;          // 0x24
};

static inline void releaseString(char* text) {
    igStringHeader* h = (igStringHeader*)(text - 8);
    if (--h->count == 0)
        fn_8006BD54(h->block, h);
}

extern "C" {
extern void* lbl_1_bss_5D564;
extern void* lbl_802333A8;
char* fn_8006CC28(void* table, int index);
int fn_8006CD3C(void* table, const char* text);
void* fn_80046988(int size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);

#pragma opt_propagation off
int fn_1_2145D0(Clip* self, const char* path) {
    char directory[0x400];
    int i;
    for (i = strlen(path) - 1; i >= 0; i--) {
        if (path[i] == '\\' || path[i] == '/')
            break;
    }
    i++;
    if (i > 0)
        memcpy(directory, path, i);
    directory[i] = 0;
    self->directory = fn_8006CD3C(lbl_1_bss_5D564, directory);
    if (lbl_802333A8 == 0) {
        void* pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    char* name = fn_800468DC(lbl_802333A8, path + i);
    if (self->fileName)
        releaseString(self->fileName);
    self->fileName = name;
    return 1;
}

void fn_1_2146F4(Clip* self, char* out) {
    char* dst = out;
    strcpy(dst, fn_8006CC28(lbl_1_bss_5D564, self->directory));
    strcat(out, self->fileName);
}

bool fn_1_214754(Clip* self, void* arg) {
    bool result = self->v5C(arg);
    self->state = 0;
    self->_0C = 0;
    return result;
}
}
