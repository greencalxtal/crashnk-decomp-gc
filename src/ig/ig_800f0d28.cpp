// ig unit .text 0x800F0D28-0x800F16C4
// Name lookup in a set of directories and its inverse (adding a directory entry
// for an object). "__TS__<track list> <index>" names an item of a track list.
#include "ig/ig_directory.h"

extern "C" {
int sprintf(char*, const char*, ...);
int sscanf(const char* str, const char* fmt, ...);
int strncmp(const char* a, const char* b, unsigned long n);
int strcmp(const char* a, const char* b);
unsigned long strlen(const char*);
void* fn_80056688(void* meta, const char* name);
igU8 fn_80038B0C(void* dir, void* source, const char* name, igObject* obj);

extern void* _Meta__13igNamedObject;
extern void* lbl_802422C0;
extern void* lbl_8023E708;
extern void* lbl_8023E758;
extern void* lbl_80233850;
extern const char lbl_801E79D0[]; /* "__TS__" */
extern char lbl_80214008[];       /* "_trackList" */
extern char lbl_80214014[];       /* "%s %d" */
extern char lbl_8021401C[];       /* "%s %s %d" */
}

/* Field description: +8 is the field's offset inside its object. */
struct FieldDesc : igObject {
    igS32 _08;
};

extern "C" {
extern FieldDesc* lbl_8023E6A0;   /* function static of fn_800F0D28 */
extern signed char lbl_8023E6A4[]; /* its guard */
extern FieldDesc* lbl_8023E6A8;   /* function static of fn_800F1228 */
extern signed char lbl_8023E6AC[]; /* its guard */
}

struct Named : igObject {
    char* _08;
};

struct ObjList : igObject {
    igS32 _08; /* count */
    igS32 _0C;
    igObject** _10;

    /* The engine's list searches any 4-byte element as a raw word. */
    igS32 find4(const igU32* key) const {
        for (igS32 i = 0; i < _08; i++)
            if (*key == ((const igU32*)_10)[i])
                return i;
        return -1;
    }
    igS32 indexOf(igObject* const& e) const { return find4((const igU32*)&e); }
};

struct Track : igObject {
    igU8 _08[4];
    igObject* _0C;
};

struct TrackArray : igObject {
    igS32 _08;
    igS32 _0C;
    Track** _10;
};

struct Scene : igObject {
    char* _08; /* name */
    ObjList* _0C;
    igU8 _10[4];
    ObjList* _14;
    ObjList* _18;
    ObjList* _1C;
    ObjList* _20;
    ObjList* _24;
};

static inline igObject* dynCast(igObject* obj, void* const& meta) {
    if (obj && fn_8005A5AC(obj, meta))
        return obj;
    return 0;
}

static inline FieldDesc* findTrackList() {
    return (FieldDesc*)dynCast((igObject*)fn_80056688(lbl_8023E758, lbl_80214008), lbl_80233850);
}

extern "C" void* fn_800F0D28(Scene* self, char* name) {
    if (strcmp(name, self->_08) == 0)
        return self;

    void* result = fn_8005BF04(self->_14, lbl_802336C4, name);
    if (!result)
        result = fn_8005BF04(self->_1C, lbl_802336C4, name);
    if (!result)
        result = fn_8005BF04(self->_18, lbl_802336C4, name);
    if (!result)
        result = fn_8005BF04(self->_20, lbl_802336C4, name);
    if (!result)
        result = fn_8005BF04(self->_24, lbl_802336C4, name);

    if (strncmp(name, lbl_801E79D0, strlen(lbl_801E79D0)) == 0) {
        if (!lbl_8023E6A4[0]) {
            lbl_8023E6A0 = 0;
            lbl_8023E6A4[0] = 1;
        }
        if (!lbl_8023E6A0)
            lbl_8023E6A0 = findTrackList();

        char buf[0x1000];
        int index;
        sscanf(name + strlen(lbl_801E79D0), lbl_80214014, buf, &index);
        igRef<igObject> found((igObject*)fn_8005BF04(self->_18, lbl_802336C4, buf));
        if (found._p) {
            igRef<TrackArray> tracks((TrackArray*)dynCast(
                *(igObject**)((char*)found._p + lbl_8023E6A0->_08), lbl_8023E708));
            if (tracks._p) {
                igRef<Track> track(tracks._p->_10[index]);
                if (track._p)
                    result = track._p->_0C;
            }
        }
    }

    igRef<igObject> held((igObject*)result);
    return held._p;
}

#pragma dont_inline on
extern "C" igU8 fn_800F1080(Scene* self, ObjList* list, void* dir, igObject* obj) {
    igRef<igObject> ref(obj);
    igObject* key = ref._p;
    if (list->indexOf(key) != -1) {
        igRef<Named> named((Named*)dynCast(key, _Meta__13igNamedObject));
        if (named._p)
            return fn_80038B0C(dir, self, named._p->_08, obj);
    }
    return 0;
}

#pragma dont_inline reset
extern "C" igU8 fn_800F1228(Scene* self, void* dir, igObject* obj) {
    if (obj == (igObject*)self)
        return fn_80038B0C(dir, self, self->_08, obj);
    if (fn_800F1080(self, self->_18, dir, obj) == 1)
        return 1;
    if (fn_800F1080(self, self->_14, dir, obj) == 1)
        return 1;
    if (fn_800F1080(self, self->_1C, dir, obj) == 1)
        return 1;
    if (fn_800F1080(self, self->_20, dir, obj) == 1)
        return 1;
    if (fn_800F1080(self, self->_24, dir, obj) == 1)
        return 1;

    igRef<igObject> ref(obj);
    igRef<igObject> wanted(dynCast(ref._p, lbl_802422C0));
    if (wanted._p && fn_8005C0B0(self->_0C, lbl_80232B98, obj) < self->_0C->_08) {
        if (!lbl_8023E6AC[0]) {
            lbl_8023E6A8 = 0;
            lbl_8023E6AC[0] = 1;
        }
        if (!lbl_8023E6A8)
            lbl_8023E6A8 = findTrackList();

        igObject* target = wanted._p;
        igS32 count = self->_18->_08;
        for (igS32 i = 0; i < count; i++) {
            igRef<Named> entry((Named*)self->_18->_10[i]);
            igRef<TrackArray> tracks((TrackArray*)dynCast(
                *(igObject**)((char*)entry._p + lbl_8023E6A8->_08), lbl_8023E708));
            igS32 n = tracks._p->_08;
            for (igS32 j = 0; j < n; j++) {
                if (tracks._p->_10[j]->_0C == target) {
                    char buf[0x1000];
                    sprintf(buf, lbl_8021401C, lbl_801E79D0, entry._p->_08, j);
                    return fn_80038B0C(dir, self, buf, obj);
                }
            }
        }
    }
    return 0;
}
