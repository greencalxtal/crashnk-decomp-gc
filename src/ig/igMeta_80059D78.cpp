// Engine unit .text 0x80059D78..0x80059ECC: debug dump of one object's class
// fields. Prints the class line, then (when a depth is given) recurses into the
// fields the class adds beyond its parent, and closes the block.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" char lbl_801FA778[];
extern "C" igMetaObject* lbl_802337FC;
extern "C" void fn_8005E220(const char* format, ...);
extern "C" void fn_8005E4F8();
extern "C" char* sprintf(char* dst, const char* format, ...);
extern "C" unsigned int strlen(const char* s);
extern "C" void* fn_8005A648(igObject* self, igS32 size);
extern "C" void fn_8005A814(igObject* self, void* block);

// The meta object members this unit reads beyond ig_meta_class.h.
struct MetaExtra {
    igU8 _00[0x1C];
    igU32 _1C;
    igU8 _20[0x28 - 0x20];
    igMetaList* _28;
};

extern "C" void fn_80059D78(igObject* self, igU32 depth, const char* name) {
    igMetaObject* meta = (igMetaObject*)((igObjectVt0*)self)->v0x04C();
    fn_8005E220(lbl_801FA778 + 0x70, name, self,
                ((MetaExtra*)((igObjectVt0*)self)->v0x04C())->_1C);
    fn_8005E4F8();
    if (depth == 0)
        return;
    char* buf = (char*)fn_8005A648(self, (strlen(name) + 2) * 4);
    sprintf(buf, lbl_801FA778 + 0x84, name);
    ((igObjectVt0*)self)->v0x040();
    igU32 end = (igU32)((MetaExtra*)meta)->_28->_count;
    igU32 first = (igU32)((MetaExtra*)lbl_802337FC)->_28->_count;
    fn_8005E220(lbl_801FA778 + 0x88, name);
    fn_8005E4F8();
    for (igU32 i = first; i < end; i++) {
        void* field = ((MetaExtra*)meta)->_28->_data[i];
        ((igObjectVt3*)field)->v0x098(self, (void*)(depth - 1), buf);
    }
    fn_8005E220(lbl_801FA778 + 0x90, name);
    fn_8005E4F8();
    fn_8005A814(self, buf);
}
