// Engine unit .text 0x80063050..0x800633C4: parses an ini/config stream into
// meta-field values (1 function).
#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"

extern "C" {
extern char lbl_801FB690[];
void fn_800636F4(void* self, void* file, char* line, igS32 lineNo, igU8 flag);
igS32 fn_80061E00(void* self, char* name, igU8 flag);
void* fn_800633C4(void* self, igS32 id, const char* name, igU8 create);
void fn_80062EF4(void* self, igS32 id, const char* name, void* value);
igU8 fn_80063220(void* self, void* file, char* line, igS32* lineNo);
igU8 fn_800627B4(void* a, void* b, void* c, igS8* out, igS8 def, igU8 flag);
int sscanf(const char*, const char*, ...);
}

extern "C" void fn_80063050(void* self, void* file, igU8 flag) {
    igS32 lineNo = 0;
    igS32 index = -1;
    char value[0x1000];
    char key[0x1000];
    char line[0x1000];
    char eq;
    while (fn_80063220(self, file, line, &lineNo)) {
        if (sscanf(line, lbl_801FB690 + 0x78, value) <= 0) // " %c "
            continue;
        if (value[0] == '#') {
            fn_800636F4(self, file, line, lineNo, flag);
            continue;
        }
        if (sscanf(line, lbl_801FB690 + 0x80, value) == 1) { // " [ %[name] ]"
            index = fn_80061E00(self, value, 1);
            continue;
        }
        igS32 n = sscanf(line, lbl_801FB690 + 0xCC, key, &eq, value); // " %[name] %c %[^\r\n]"
        if (n <= 0 || n == 1)
            continue;
        if (n > 1 && eq != '=')
            continue;
        if (n == 2)
            value[0] = 0;
        if (!flag) {
            if (fn_800633C4(self, index, key, 0))
                continue;
        }
        fn_80062EF4(self, index, key, value);
    }
    igS8 enabled = *(igU8*)((char*)self + 0x14);
    void* ctx = (void*)lbl_802329D0->_38;
    fn_800627B4(ctx, (void*)2, lbl_801FB690 + 0x120, &enabled, enabled, 0);
    *(igU8*)((char*)self + 0x14) = enabled;
    if (enabled && ctx == self)
        fn_800627B4(ctx, (void*)2, lbl_801FB690 + 0x120, &enabled, enabled, 0);
}
