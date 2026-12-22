// REL unit .text 0x178AF4..0x178DCC (carved from auto/tu_178af4).
//
// fn_1_178AF4 parses a text table: it counts the lines and the widest line
// (fn_1_178E9C, fn_1_178DCC), asks fn_1_17934C for the table, then walks the
// text line by line, tokenising each field (fn_1_178ED0), classifying it
// (fn_1_178FD4) and converting it into the packed value buffer
// (fn_1_1790F4). Each cell keeps the type in the high byte and the value
// buffer offset in the low 24 bits. When the first pass finds that the last
// non-empty column is narrower than the widest line it rebuilds the table
// (fn_1_17942C) and parses again; fn_1_17951C finalises it.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Parser {
    char pad0[4];
    char buf[0x204];   // +0x04: token scratch
    char* end;        // +0x208: end of the text
};

struct TableHeader {
    int unk0;
    int size;         // +0x04
    int width;        // +0x08
    int height;       // +0x0C
};

struct Table {
    char pad0[0xC];
    TableHeader* header;  // +0x0C
    unsigned int* types;  // +0x10
    char* values;         // +0x14
};

extern "C" {
int fn_1_178E9C(Parser* self, char* p);
int fn_1_178DCC(Parser* self, char* p);
int fn_1_178ED0(Parser* self, char* p, char* buf, int* len, int max);
int fn_1_178FD4(Parser* self, char* buf, int len);
int fn_1_1790F4(Parser* self, char* dst, char* buf, int len, int type);
void fn_1_1792EC(Table* out);
void fn_1_17934C(Table* out, int rows, int cols, int size);
void fn_1_17942C(Table* out, int rows, int cols, int size);
void fn_1_17951C(Table* out, int size);

int fn_1_178AF4(Parser* self, char* text, int size, Table* out) {
    self->end = text + size;
    int lines = fn_1_178E9C(self, text);
    int cols = fn_1_178DCC(self, text);
    fn_1_17934C(out, lines, cols, size);

    int maxcol = -1;
    int used;
    for (;;) {
        TableHeader* header = out->header;
        unsigned int* types = out->types;
        char* values = out->values;
        char* p = text;
        int field = 0;
        used = 0;
        for (int line = 0; line < lines; line++) {
            int col = 0;
            while (col < cols) {
                char c = *p;
                if (c == '\r' || c == '\n')
                    break;
                int len;
                int n = fn_1_178ED0(self, p, self->buf, &len, 0x200);
                if (n == -1) {
                    fn_1_1792EC(out);
                    return 0;
                }
                p += n;
                if (maxcol != -1 && col >= maxcol) {
                    field--;
                } else {
                    types[field] = (unsigned int)fn_1_178FD4(self, self->buf, len) << 24;
                    types[field] |= (unsigned int)used;
                    int type = (int)(types[field] >> 24);
                    int n2 = fn_1_1790F4(self, values + used, self->buf, len, type);
                    len = n2;
                    used += n2;
                }
                col++;
                field++;
            }
            while (p != self->end && (*p == '\r' || *p == '\n'))
                p++;
            self->buf[0] = 0;
            int limit = maxcol == -1 ? cols : maxcol;
            char* dst = values + used;
            for (; col < limit; col++) {
                types[field] = (unsigned int)fn_1_178FD4(self, self->buf, 0) << 24;
                types[field] |= (unsigned int)used;
                int type = (int)(types[field] >> 24);
                fn_1_1790F4(self, dst, self->buf, 0, type);
                field++;
            }
        }

        if (maxcol != -1) {
            cols = maxcol;
            break;
        }
        int best = 0;
        for (int row = 0; row < lines; row++) {
            int i = cols - 1;
            while (i >= 0 && (types[row * cols + i] >> 24) == 0)
                i--;
            if (best < i + 1)
                best = i + 1;
        }
        if (best >= cols)
            break;
        maxcol = best;
        fn_1_17942C(out, lines, best, size);
    }

    TableHeader* header = out->header;
    header->width = cols;
    header->height = lines;
    header->size = cols * lines * 4 + used + 0x10;
    fn_1_17951C(out, header->size);
    return 1;
}
} // extern "C"
