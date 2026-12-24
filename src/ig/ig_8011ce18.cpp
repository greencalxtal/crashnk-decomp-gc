// ig unit .text 0x8011CE18-0x8011CE88 (1 function).

#include "ig/ig_object.h"

extern "C" void fn_80058A38(void* self, igU8 flag); /* empty in retail */

struct Obj8011CE18 : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64(void* value, igS32 flag); /* 0x64 */
    virtual void v68();
    virtual void* v6C();                       /* 0x6C */
};

extern "C" void fn_8011CE18(Obj8011CE18* self, igU8 flag) {
    fn_80058A38(self, flag);
    if (!flag)
        self->v64(self->v6C(), 1);
}
