// main_rel unit .text 0x4C084-0x4C0C8

extern "C" {
char* fn_1_9FF4(const char* table, char* key);
extern char lbl_1_data_A194[];

// Localised string for `key`, or the key itself when the table lacks it.
char* fn_1_4C084(char* key) {
    char* s = fn_1_9FF4(lbl_1_data_A194, key);
    if (s == 0) {
        s = key;
    }
    return s;
}
}
