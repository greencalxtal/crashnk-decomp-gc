// Reads a 3 or 4 component vector from the configuration, with a default.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void fn_8013FD04(char** out, const igF32* v, const char* fmt);
void fn_8013FDFC(char** out, const igF32* v, const char* fmt);
igS32 fn_8013FC30(const char* str, igF32* out, const char* fmt);
igS32 fn_8013FC98(const char* str, igF32* out, const char* fmt);
igS32 fn_800622D8(void* self, igS32 id, const char* name, char** out,
                  const char* def, igU8 flag);
extern char lbl_8021E7B0[];
extern char lbl_8021E7BC[];
extern char lbl_8021E7D0[];
extern char lbl_8021E7E0[];
}

static inline void releaseString(char* s) {
    if (s) {
        igStringHeader* h = (igStringHeader*)(s - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

// The formatted default is copied (one more reference) and the temporary dropped.
static inline char* copyString(char* s) {
    if (s)
        ((igStringHeader*)(s - 8))->count++;
    return s;
}

extern "C" igS32 fn_8013FF78(void* config, igS32 id, const char* key, igF32* out,
                           const igF32* def, igU8 flag) {
    char* value = 0;
    char* temp;
    fn_8013FD04(&temp, def, lbl_8021E7B0);
    char* defText = copyString(temp);
    releaseString(temp);
    if ((igU8)fn_800622D8(config, id, key, &value, defText, flag)) {
        igS32 result = fn_8013FC30(value, out, lbl_8021E7BC);
        releaseString(defText);
        releaseString(value);
        return result;
    }
    releaseString(defText);
    releaseString(value);
    return 0;
}

extern "C" igS32 fn_80140104(void* config, igS32 id, const char* key, igF32* out,
                           const igF32* def, igU8 flag) {
    char* value = 0;
    char* temp;
    fn_8013FDFC(&temp, def, lbl_8021E7D0);
    char* defText = copyString(temp);
    releaseString(temp);
    if ((igU8)fn_800622D8(config, id, key, &value, defText, flag)) {
        igS32 result = fn_8013FC98(value, out, lbl_8021E7E0);
        releaseString(defText);
        releaseString(value);
        return result;
    }
    releaseString(defText);
    releaseString(value);
    return 0;
}
