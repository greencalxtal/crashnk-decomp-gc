// Engine unit .text 0x800BB17C..0x800BB334: external image entry load: open a
// file object, find the image file (bare name, then "path/name") and hand the
// file to the entry's virtual +0x50.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

class File : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual igU8 exists(const char* name); /* +0x78 */
};

class ImageEntry : public igObject {
public:
    virtual void load(File* file); /* +0x50 */

    igU8 _08[0x20 - 0x08];
    const char* name; /* +0x20 */
    igU8 _24[4];
    const char* path; /* +0x28 */
};

extern "C" {
void* fn_8005A8B4(void* self);
File* fn_800CC6E4(void* pool);
void* fn_8005A648(void* self, igU32 size);
void fn_8005A814(void* self, void* block);
extern char lbl_80209400[]; /* "/" */
unsigned long strlen(const char*);
char* strcpy(char*, const char*);
char* strcat(char* dst, const char* src);
igU8 fn_800BB234(ImageEntry* self, File* file);
}

extern "C" igU8 fn_800BB17C(ImageEntry* self) {
    File* file = fn_800CC6E4(fn_8005A8B4(self));
    if (!fn_800BB234(self, file)) {
        file->release();
        return 0;
    }
    self->load(file);
    file->release();
    return 1;
}

extern "C" igU8 fn_800BB234(ImageEntry* self, File* file) {
    if (!file->exists(self->name)) {
        const char* path = self->path;
        const char* name = self->name;
        unsigned long sepLength = strlen(lbl_80209400);
        unsigned long pathLength = strlen(path);
        char* full = (char*)fn_8005A648(self, pathLength + ((sepLength + strlen(name)) + 1));
        strcpy(full, self->path);
        strcat(full, lbl_80209400);
        strcat(full, self->name);
        if (!file->exists(full)) {
            fn_8005A814(self, full);
            return 0;
        }
        fn_8005A814(self, full);
    }
    return 1;
}
