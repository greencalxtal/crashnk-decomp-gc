// REL unit .text 0xF765C..0xF7710.
//
// Looks an object up by file name with the extension stripped and returns its
// field at +0xC (0 if not found). Names are local placeholders.

typedef unsigned long u32;
typedef signed char s8;

struct Node_F765C {
    char pad00[0xC];
    void* data; // 0x0C
};

extern "C" {
extern const char* lbl_1_bss_3E65C;
extern s8 lbl_1_bss_3E660;
extern char lbl_1_data_14808[]; // ".igb"
extern char lbl_1_data_14810[]; // "."
char* strstr(const char*, const char*);
char* strncpy(char*, const char*, u32);
u32 strlen(const char*);
Node_F765C* fn_1_8E94(const char*);

void* fn_1_F765C(const char* name) {
    if (!lbl_1_bss_3E660) {
        lbl_1_bss_3E65C = lbl_1_data_14808;
        lbl_1_bss_3E660 = 1;
    }
    char buf[0x20];
#ifdef PORT
    for (int i = 0; i < 0x20; i++) // the console's stack happens to hold the NUL
        buf[i] = 0;
#endif
    const char* key;
    const char* dot = strstr(name, lbl_1_data_14810);
    if (dot != 0) {
        // retail bug kept: strncpy does not terminate, so strlen reads
        // whatever the stack holds after the copied prefix
        strncpy(buf, name, dot - name);
        buf[strlen(buf)] = 0;
        key = buf;
    } else {
        key = name;
    }
    Node_F765C* node = fn_1_8E94(key);
    if (node == 0) {
        return 0;
    }
    return node->data;
}
} // extern "C"
