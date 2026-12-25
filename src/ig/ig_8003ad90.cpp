// igGamecubeFile open/close/fopen, .text 0x8003AD90-0x8003B134.
#include "ig/ig_gamecube_file.h"

extern "C" {
void DVDInit();
igS32 DVDOpen(const char* fileName, DVDFileInfo* info);
igS32 DVDClose(DVDFileInfo* info);
char* strcat(char* dst, const char* src);
int strcmp(const char* a, const char* b);
void fn_80039250(void* self, const char* path);
igU8 fn_8003935C(const char* path);
igU8 fn_800393BC(const char* path);
void* fn_80039634();
igU8 fn_8003965C(void** iterator, char* buf, igS32 size);
void* fn_8005A728(void* self, void* old, igU32 bytes);
void fn_8005A814(void* self, void* block);
extern igU8 lbl_80232FF8;  // DVDInit done
extern const char lbl_801F6298[];
extern const char lbl_801F629C[];
}

extern "C" igResult fn_8003AD90(igGamecubeFile* self, igS32 mode) {
    if (!lbl_80232FF8) {
        DVDInit();
        lbl_80232FF8 = 1;
    }
    if (mode == 8)
        mode = self->_defaultMode;
    self->_streaming = 1;
    switch (mode) {
    case 0:
        self->_streaming = 0;
        break;
    case 4:
        break;
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        return lbl_802339DC;
    default:
        return lbl_802339DC;
    }
    if (!self->_isOpen) {
        char path[0x200] = "";
        igU8 more = 1;
        igU8 relative = fn_8003935C(self->_path);
        igU8 plain = fn_800393BC(self->_path);
        void* iterator = fn_80039634();
        // Tries the name alone, or behind each entry of the search path.
        for (igS32 i = 0; more && i < 0x100; i++) {
            if (relative) {
                more = 0;
                path[0] = 0;
            } else if (plain) {
                plain = 0;
                path[0] = 0;
            } else {
                more = fn_8003965C(&iterator, path, sizeof(path));
                if (!more)
                    continue;
            }
            strcat(path, self->_path);
            if (DVDOpen(path, &self->_info)) {
                self->_isOpen = 1;
                break;
            }
        }
        if (!self->_isOpen)
            return lbl_802339DC;
    }
    self->_position = 0;
    self->_size = self->_info.length;
    if (!self->_streaming) {
        self->_buffer = (igS8*)fn_8005A728(self, self->_buffer, self->_size + 1);
        self->_streaming = 1;
        igS32 count = self->read(self->_buffer, 1, self->_size);
        self->_streaming = 0;
        self->_position = 0;
        self->_buffer[count] = -1;
    }
    return lbl_802339D8;
}

extern "C" void fn_8003AFE0(igGamecubeFile* self) {
    if (self->_isOpen) {
        DVDClose(&self->_info);
        self->_isOpen = 0;
        if (self->_buffer) {
            fn_8005A814(self, self->_buffer);
            self->_buffer = 0;
        }
    }
}

static inline bool succeeded(const igResult& result) {
    return result.value == lbl_802339D8.value;
}

extern "C" igGamecubeFile* fn_8003B040(igGamecubeFile* self, const char* path, const char* mode) {
    fn_80039250(self, path);
    bool ok;
    if (strcmp(mode, lbl_801F6298) == 0)
        ok = succeeded(self->open(0));
    else if (strcmp(mode, lbl_801F629C) == 0)
        ok = succeeded(self->open(4));
    else
        return 0;
    if (ok)
        return self;
    return 0;
}
