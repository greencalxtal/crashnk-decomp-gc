// ig unit .text 0x8002E038-0x8002E0EC

#include "ig/ig_driver_db.h"

extern "C" {
unsigned long strlen(const char* s);
void fn_8006A66C(StringBuf* self, const char* text, igS32 len, igU32 textLen);
void fn_8002DD64(DriverDb* db);
igU8 fn_8002E170(DriverDb* db, File* file, char* out, igS32 size);
}

/* Reads the file into db->text, cutting each line at ';' (comment). */
extern "C" void fn_8002E038(DriverDb* self, File* file) {
    char buf[0x1000];
    fn_8002DD64(self);
    while (fn_8002E170(self, file, buf, 0x1000)) {
        for (char* c = buf; *c; c++) {
            if (*c == ';') {
                c[0] = '\n';
                c[1] = 0;
                break;
            }
        }
        StringBuf* text = self->text;
        fn_8006A66C(text, buf, text->len, strlen(buf));
    }
}
