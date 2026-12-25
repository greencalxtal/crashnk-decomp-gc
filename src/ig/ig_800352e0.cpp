// ig unit .text 0x800352E0-0x8003621C: formats a log record with the format of
// its type. Each format item is a field letter (or a quoted literal), an
// optional width and optional printf formats in '...' and ^...^.
#include "ig/ig_event_log.h"
#include "string.h"

extern "C" int sprintf(char*, const char*, ...);
extern "C" char* strrchr(const char* str, int chr);
extern "C" void* fn_80036D0C(void* dst, const void* src);
extern "C" igS32 fn_80036EB4(void* self);
extern "C" igU32 fn_80036EF4(void* self, igS32 i);
extern "C" igS32 fn_80036F18(void* self, igS32 i);
extern "C" igS32 fn_80036F74(void* self, igS32 i);
extern "C" const char* fn_80036FD0(void* self, igS32 i);
extern "C" void fn_80037024(void* self, igS32 first, igS32* out);
extern "C" char* fn_8003621C(void* self, igS32 index);
extern "C" char* fn_8003626C(void* self, igS32 index);
extern "C" char* fn_800362BC(void* self, igS32 index);
extern "C" char* fn_8003630C(void* self, igS32 index);
extern "C" char* fn_8003635C(void* self, igS32 index);

typedef igResult (*SplitFn)(void* self, const char* path, char* dir, igS32 dirMax, char** dirOut,
                            char* name, igS32 nameMax, char** nameOut);
typedef igResult (*ResolveFn)(void* self, const char* frame, const char* format, char* out,
                              igS32 outMax); /* vtable +0x90 */

#define DATA_STRING(off) (data + (off))
#define DATA_POINTER(off) (*(const char**)(data + (off)))
#define FORMAT(fallback) (format[0] ? format : DATA_STRING(fallback))

/* Reads a quoted printf format that starts at p, after its opening `quote`. */
static inline void readFormat(const char*& p, char* out, char quote) {
    igS32 n = 0;
    p++;
    while (*p && *p != quote && n < 0x7F) {
        if (*p == '\\') {
            switch (*++p) {
            case 'n':
                out[n++] = '\n';
                break;
            case 'r':
                out[n++] = '\r';
                break;
            case 't':
                out[n++] = '\t';
                break;
            }
        } else {
            out[n++] = *p;
        }
        p++;
    }
    out[n] = 0;
    if (*p == quote)
        p++;
}

extern "C" char* fn_800352E0(void* self, const igEventRecord* source, char* out, igS32 size) {
    char* data = lbl_801F4A68; /* one base register for the format strings */
    igEventRecord record;
    fn_80036D0C(&record, source);
    if (size != 0 && out)
        out[0] = 0;
    if (!source) {
        fn_80036E50(&record, -1);
        return out;
    }

    const char* p = fn_8003621C(self, source->type);
    if (!p || !*p) {
        igS32 type = source->type;
        if (type == 14) {
            p = DATA_POINTER(0x68);
        } else if (type == 13) {
            p = DATA_POINTER(0x34);
        } else if (type >= 1 && type < 13) {
            const char* custom = FLD(const char*, self, 0xD8);
            if (custom && *custom)
                p = custom;
            else
                p = DATA_POINTER(0x20);
        } else {
            p = DATA_POINTER(0x78);
        }
    }

    char nameBuffer[0x100];
    char line[0x100];
    char* nameOut;

    /* Type 8 without a function name: take the first stack frame that is not
     * reference counting. */
    if (record.type == 8 && (!record._40 || !*record._40) && record._48) {
        for (const char** frame = record._48; *frame; frame++) {
            char* dirOut;
            ((SplitFn)VFN(self, 0x94))(self, *frame, line, 0xFF, &dirOut, nameBuffer, 0xFF, &nameOut);
            if (!strstr(line, DATA_STRING(0x584)) && !strstr(line, DATA_STRING(0x5A0)) &&
                !strstr(line, DATA_STRING(0x5B4))) {
                record._40 = nameBuffer;
                record._44 = (igS32)nameOut;
                record._48 = frame;
                break;
            }
        }
    }

    while (*p) {
        char format[0x80];
        char frameFormat[0x80];
        char text[0x100];
        igS32 width = -1;
        format[0] = 0;
        frameFormat[0] = 0;
        char code = *p;
        if (*++p >= '0' && *p <= '9') {
            width = 0;
            while (*p >= '0' && *p <= '9') {
                width = *p + width * 10 - '0';
                p++;
            }
        }
        if (code != '"') {
            while (*p == '\'' || *p == '^') {
                if (*p == '\'')
                    readFormat(p, format, '\'');
                if (*p == '^')
                    readFormat(p, frameFormat, '^');
            }
        }

        text[0] = 0;
        switch (code) {
        case 'a':
            sprintf(text, FORMAT(0x5C8), record._08);
            break;
        case 'c':
        case 'r': {
            const char** frame = record._48;
            if (!frame)
                break;
            while (*frame) {
                ((ResolveFn)VFN(self, 0x90))(self, *frame, frameFormat, line, 0xFF);
                sprintf(text, FORMAT(code == 'c' ? 0x5D0 : 0x5E4), line);
                if (code == 'c') {
                    strncat(out, text, size);
                    if (size != 0)
                        out[size - 1] = 0;
                    text[0] = 0;
                    if (!strncmp(line, DATA_STRING(0x578), 4) || strstr(line, DATA_STRING(0x5D4)))
                        break;
                    frame++;
                } else {
                    frame++;
                    if (*frame && !format[0])
                        strcat(text, DATA_STRING(0x5E8));
                    strncat(out, text, size);
                    if (size != 0)
                        out[size - 1] = 0;
                    text[0] = 0;
                    if (!strncmp(line, DATA_STRING(0x578), 4) || strstr(line, DATA_STRING(0x5D4)))
                        break;
                }
            }
            break;
        }
        case 'd': {
            igS32 end;
            if (width != -1) {
                end = width + 1;
            } else {
                width = 0;
                end = fn_80036EB4(&record);
            }
            text[0] = 0;
            for (igS32 i = width; i < end; i++) {
                switch (fn_80036EF4(&record, i)) {
                case 1: {
                    const char* f = FORMAT(0x5DC);
                    igS32 value = fn_80036F18(&record, i);
                    sprintf(text + strlen(text), f, value);
                    break;
                }
                case 2: {
                    const char* f = FORMAT(0x5E0);
                    igS32 value = fn_80036F74(&record, i);
                    sprintf(text + strlen(text), f, value);
                    break;
                }
                case 3: {
                    const char* value =
                        fn_80036FD0(&record, i) ? fn_80036FD0(&record, i) : DATA_STRING(0x374);
                    const char* f = FORMAT(0x5E4);
                    sprintf(text + strlen(text), f, value);
                    break;
                }
                default:
                    continue;
                }
                if (i < end - 1)
                    strcat(text, DATA_STRING(0x5E8));
            }
            break;
        }
        case 'e':
            sprintf(text, FORMAT(0x5DC), record._10);
            break;
        case 'f': {
            if (!record._40 || !*record._40)
                break;
            const char* back = strrchr(record._40, '\\');
            const char* slash = strrchr(record._40, '/');
            const char* base;
            if (back && slash)
                base = back > slash ? back : slash;
            else if (back)
                base = back;
            else
                base = slash;
            if (base)
                base++;
            else
                base = record._40;
            if (base && *base)
                sprintf(text, FORMAT(0x5E4), base);
            break;
        }
        case 'g':
            if (record._2C && *record._2C)
                sprintf(text, FORMAT(0x5E4), record._2C);
            break;
        case 'i':
            sprintf(text, FORMAT(0x5DC), record._04);
            break;
        case 'j':
            if (record._3C && *record._3C) {
                sprintf(text, FORMAT(0x5E4), record._3C);
            } else if (fn_80036EB4(&record) == 3) {
                igS32 values[3];
                fn_80037024(&record, 0, values);
                if (values[2])
                    sprintf(text, FORMAT(0x5DC), values[2]);
            }
            break;
        case 'k': {
            char letter;
            switch (record.type) {
            case 1:
                letter = '+';
                break;
            case 2:
                letter = '*';
                break;
            case 3:
                letter = '-';
                break;
            case 4:
                letter = '<';
                break;
            case 5:
                letter = '>';
                break;
            case 6:
                letter = 'o';
                break;
            case 7:
                letter = 't';
                break;
            case 8:
                letter = 'd';
                break;
            case 9:
                letter = 'r';
                break;
            case 10:
                letter = 'w';
                break;
            case 11:
                letter = 'r';
                break;
            case 12:
                letter = 'w';
                break;
            case 13:
                letter = 'm';
                break;
            case 14:
                letter = 'n';
                break;
            default:
                letter = 'c';
                break;
            }
            sprintf(text, FORMAT(0x5EC), letter);
            break;
        }
        case 'l':
            sprintf(text, FORMAT(0x5DC), record._44);
            break;
        case 'm':
            if (record._34 && *record._34)
                sprintf(text, FORMAT(0x5E4), record._34);
            break;
        case 'n':
            if (record._38 && *record._38)
                sprintf(text, FORMAT(0x5E4), record._38);
            break;
        case 'o':
            if (record._30 && *record._30)
                sprintf(text, FORMAT(0x5E4), record._30);
            break;
        case 'p':
            if (record._40 && *record._40)
                sprintf(text, FORMAT(0x5E4), record._40);
            break;
        case 's':
            sprintf(text, FORMAT(0x5F0), record._0C);
            break;
        case 't': {
            const char* name = fn_8003626C(self, record.type);
            if (!name)
                name = DATA_STRING(0x5F8);
            sprintf(text, FORMAT(0x5E4), name);
            break;
        }
        case 'u':
            if (record._14) {
                const char* name = fn_800362BC(self, record._14);
                if (!name)
                    name = DATA_STRING(0x5F8);
                sprintf(text, FORMAT(0x5E4), name);
            }
            break;
        case 'v':
            if (record._18) {
                sprintf(text, FORMAT(0x5DC), record._18);
            } else if (fn_80036EB4(&record) == 3) {
                igS32 values[3];
                fn_80037024(&record, 0, values);
                sprintf(text, FORMAT(0x5DC), values[1]);
            }
            break;
        case 'w':
            if (record._1C) {
                sprintf(text, FORMAT(0x5E4), record._1C);
            } else if (fn_80036EB4(&record) == 3) {
                igS32 values[3];
                fn_80037024(&record, 0, values);
                sprintf(text, FORMAT(0x5E0), values[0]);
            }
            break;
        case 'x':
            if (record._20) {
                const char* name = fn_8003630C(self, record._20);
                if (!name)
                    name = DATA_STRING(0x5F8);
                sprintf(text, FORMAT(0x5E4), name);
            }
            break;
        case 'y':
            if (record._24) {
                const char* name = fn_8003635C(self, record._24);
                if (name)
                    sprintf(text, FORMAT(0x5E4), name);
                else
                    sprintf(text, FORMAT(0x5DC), record._24);
            }
            break;
        case 'z':
            if (record._28)
                sprintf(text, FORMAT(0x5E4), record._28);
            break;
        case '\\':
            switch (*p++) {
            case 'n':
                strcpy(text, DATA_STRING(0x604));
                break;
            case 'r':
                strcpy(text, DATA_STRING(0x608));
                break;
            case 't':
                strcpy(text, DATA_STRING(0x60C));
                break;
            }
            break;
        case '"':
            while (*p && *p != '"') {
                if (*p == '\\') {
                    switch (*++p) {
                    case 'n':
                        strcat(text, DATA_STRING(0x604));
                        break;
                    case 'r':
                        strcat(text, DATA_STRING(0x608));
                        break;
                    case 't':
                        strcat(text, DATA_STRING(0x60C));
                        break;
                    }
                } else {
                    char c = *p;
                    sprintf(text + strlen(text), DATA_STRING(0x5EC), c);
                }
                p++;
            }
            if (*p == '"')
                p++;
            break;
        default:
            sprintf(text, DATA_STRING(0x5EC), code);
            break;
        }
        strncat(out, text, size);
    }

    strncat(out, DATA_STRING(0x604), size);
    if (size > 1)
        out[size - 2] = '\n';
    if (size != 0)
        out[size - 1] = 0;
    fn_80036E50(&record, -1);
    return out;
}
