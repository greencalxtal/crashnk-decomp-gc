#ifndef IG_DIRECTORY_H
#define IG_DIRECTORY_H

/* Layouts read by the directory code at 0x8002A9D4..0x8002BB98 [GC].
 * Class names are inferred; only the members that code touches are named. */

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct DirEntry;

struct DirEntryList : igObject {
    igS32 _08;          /* count */
    igS32 _0C;
    DirEntry** _10;     /* data */
};

struct DirObjectList : igObject {
    igS32 _08;
    igS32 _0C;
    igObject** _10;
};

struct DirEntry : igObject {
    igU8 _08[4];
    void* _0C;          /* owner / index */
    igS32 _10;          /* flags */
    igS32 _14;          /* kind: object, external, alias */
    igObject* _18;      /* referenced object */
    void* _1C;
    char* _20;          /* name */
    igS32 _24;
};

/* Entry list with an optional parallel object array. */
struct Directory : igObject {
    igS32 _08;          /* count */
    igS32 _0C;
    DirEntry** _10;
    igU8 _14[0x28 - 0x14];
    DirObjectList* _28;
    igU8 _2C[0x34 - 0x2C];
    igU8 _34;
};

/* Directory owning a list of dependencies at +0x18 and one at +0x1C. */
struct DirRoot : igObject {
    igU8 _08[0x18 - 0x08];
    DirEntryList* _18;
    DirEntryList* _1C;
    char* _20;
};

extern "C" {
extern void* lbl_80233818;
extern void* lbl_80232B98;
extern void* lbl_802336C4;
igU8 fn_8005A5AC(void* obj, void* meta);
void* fn_8005BF04(void* table, void* key, char* name);
igS32 fn_8005C0B0(void* self, void* field, void* value);
void fn_80057B94(void* obj, igS32 value);
igObject* fn_8002AC84(Directory* self, igS32 index);
DirEntry* fn_8002ACB4(Directory* self, igS32 index);
}

#endif /* IG_DIRECTORY_H */
