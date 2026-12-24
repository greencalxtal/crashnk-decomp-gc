// ig unit .text 0x8011DC74-0x8011DE24 (1 function): creates the shared objects
// of one class the first time it is activated.

#include "ig/ig_object.h"

struct Attr : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74(igS32 a); /* 0x74 */
    virtual void v78(igS32 a); /* 0x78 */
    virtual void v7C(igS32 a); /* 0x7C */
    virtual void v80(igS32 a, igS32 b, igS32 c); /* 0x80 */
    igS32 _08;
    igS32 _0C;
};

extern "C" {
void fn_8011CE18(void* self, igU8 flag);
igS32 fn_8005645C(void* meta, igS32 value);
Attr* fn_80089144(void* pool);
Attr* fn_80089F80(void* pool);
Attr* fn_800924F0(void* pool);
Attr* fn_8009ACD8(void* pool);
Attr* fn_80086BA8(void* pool);
Attr* fn_800904A4(void* pool);
Attr* fn_800964A8(void* pool);
Attr* fn_8008BA80(void* pool);
extern igU8 lbl_80240A98[];
}

/* Shared objects inside the unit's .bss block lbl_80240A98. */
struct Shared {
    igU8 _000[0x39C];
    Attr* _39C;
    Attr* _3A0;
    Attr* _3A4;
    Attr* _3A8;
    Attr* _3AC;
    Attr* _3B0;
    Attr* _3B4;
    Attr* _3B8;
    Attr* _3BC;
};

extern "C" void fn_8011DC74(igObject* self, igU8 flag) {
    Shared* s = (Shared*)lbl_80240A98;
    fn_8011CE18(self, flag);
    if (fn_8005645C(self->getMeta(), 1) == 0) {
        s->_39C = fn_80089144(0);
        s->_3A0 = fn_80089144(0);
        s->_3A0->v74(0);
        s->_3A0->v78(0);
        s->_3A4 = fn_80089F80(0);
        s->_3A4->v74(1);
        s->_3A8 = fn_800924F0(0);
        s->_3A8->v74(0);
        s->_3AC = fn_8009ACD8(0);
        s->_3AC->v74(0);
        s->_3B4 = fn_80086BA8(0);
        s->_3B4->v74(0);
        s->_3B0 = fn_800904A4(0);
        s->_3B0->_0C = 1;
        s->_3B8 = fn_800964A8(0);
        s->_3B8->v74(0);
        s->_3B8->v7C(2);
        s->_3B8->v80(0, 3, 3);
        s->_3BC = fn_8008BA80(0);
        s->_3BC->v78(0);
    }
}
