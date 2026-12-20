// REL unit .text 0x22104..0x22D28 (carved from auto/tu_022104): the two CSV
// loaders of a record table and their two best-match lookups. Both loaders
// read a table (rows from 2) whose first three columns are name keys looked up
// in string tables at lbl_1_data_27B8 (+0x50, +0xB8, +0x108; a field that is
// empty keeps the previous row's value; anything not in the table that starts
// with a digit or '.' is parsed as a number, otherwise -1). A change of the
// key triple starts a new record (at most 0x14 per table).
//
// self layout (placeholder names, offsets from retail):
//     +0x0000 RecA[0x14] (0x32C each)  +0x3F70 RecB[0x14] (0x228 each)
//     +0x6A90 RecA count               +0x6A94 RecB count
// RecA = { key1, key0, key2, Slot[0x28] (0x14: count + 4 indices) }.
// RecB = { key1, key0, key2, float[0x1B][5] } (retail clears 0x28 slots).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern void* lbl_1_bss_E78;
extern char* lbl_1_data_27B8[];
extern float lbl_1_rodata_14068[];
extern char lbl_1_bss_7180[];
extern char lbl_1_bss_74A0[];
extern char* lbl_1_data_2FAC[];
extern char* lbl_1_data_3100[];

int strcmp(const char*, const char*);
int fn_8007DEFC(const char*);
void* fn_1_6EE4(void* g, void* name);
u32 fn_1_1796E8(void* t);
u32 fn_1_179734(void* t);
int fn_1_179780(void* t, int row, int col);
void fn_1_179630(void* t, int flags);
u8 fn_1_179E94(void* t, int row, int col);
void fn_1_179B38(void* t, int row, int col, char* out, int size);
float fn_1_1798B0(void* t, int row, int col);

void* fn_1_22B0C(char* self, int a, int b, int c);
void* fn_1_22C00(char* self, int a, int b, int c);
}

// Resolve column `col` of `row` against a table of strings ended by an empty
// string; `cur` is kept when `check` is set and the cell is empty. A name not
// in the table that starts with a digit or '.' is parsed as a number.
static inline int lookupCell(void* t, int row, int col, char** table, int cur,
                             int check) {
    char buf[0x40];
    if (check && fn_1_179E94(t, row, col) != 0)
        return cur;
    fn_1_179B38(t, row, col, buf, 0x40);
    int i = 0;
    for (; *table[i] != 0; i++) {
        if (strcmp(buf, table[i]) == 0)
            return i;
    }
    if ((buf[0] >= '0' && buf[0] <= '9') || buf[0] == '.')
        return fn_8007DEFC(buf);
    return -1;
}

static inline void closeTable(void* t) {
    fn_1_179630(t, -1);
    void* obj = *(void**)t;
    void (*fn)(void*, void*) = *(void (**)(void*, void*))(*(char**)obj + 0x2C);
    fn(obj, t);
}

// Loads the RecA table `name` from the CSV reader. The slot at lbl_1_data_27B8
// +0x5A0 is the column-3 key, +0x7F4/+0x948 (by key0 == 1) the column-4 key.
extern "C" void fn_1_22104(char* self, void* name) {
    void* t = fn_1_6EE4(lbl_1_bss_E78, name);
    u32 rows = fn_1_1796E8(t);
    fn_1_179734(t);
    fn_1_179780(t, 0, 0);
    int p0 = -1, p1 = -1, p2 = -1;
    for (u32 row = 2; row < rows; row++) {
        int k0 = lookupCell(t, row, 0, lbl_1_data_27B8 + 0x50 / 4, p0, 1);
        int k1 = lookupCell(t, row, 1, lbl_1_data_27B8 + 0xB8 / 4, p1, 1);
        int k2 = lookupCell(t, row, 2, lbl_1_data_27B8 + 0x108 / 4, p2, 1);
        if (k0 != p0 || k1 != p1 || k2 != p2) {
            int cnt = *(int*)(self + 0x6A90);
            if (cnt >= 0x14)
                return;
            *(int*)(self + 0x6A90) = cnt + 1;
            char* rec = self + cnt * 0x32C;
            *(int*)(rec + 0) = k1;
            *(int*)(rec + 4) = k0;
            *(int*)(rec + 8) = k2;
            for (int i = 0; i < 0x28; i++)
                *(int*)(rec + 0xC + i * 0x14) = 0;
        }
        int v3 = lookupCell(t, row, 3, lbl_1_data_27B8 + 0x5A0 / 4, 0, 0);
        char** tab4 = lbl_1_data_27B8 + 0x7F4 / 4;
        if (k0 == 1)
            tab4 = lbl_1_data_27B8 + 0x948 / 4;
        int v4 = lookupCell(t, row, 4, tab4, 0, 0);
        if (v3 >= 0 && v3 < 0x28 && v4 >= 0 && v4 < 0x1B) {
            char* slot = self + (*(int*)(self + 0x6A90) - 1) * 0x32C + 0xC + v3 * 0x14;
            int n = *(int*)slot;
            if (n < 4) {
                *(int*)slot = n + 1;
                *(int*)(slot + (n + 1) * 4) = v4;
            }
        }
        p0 = k0;
        p1 = k1;
        p2 = k2;
    }
    closeTable(t);
}

// Loads the RecB table `name`: same key triple, then column 3 selects one of
// 0x1B float rows (columns 4..8; missing cells read rodata_14068[6]).
extern "C" void fn_1_225E0(char* self, void* name) {
    float* k = lbl_1_rodata_14068;
    void* t = fn_1_6EE4(lbl_1_bss_E78, name);
    u32 rows = fn_1_1796E8(t);
    fn_1_179734(t);
    fn_1_179780(t, 0, 0);
    int p0 = -1, p1 = -1, p2 = -1;
    for (u32 row = 2; row < rows; row++) {
        int k0 = lookupCell(t, row, 0, lbl_1_data_27B8 + 0x50 / 4, p0, 1);
        int k1 = lookupCell(t, row, 1, lbl_1_data_27B8 + 0xB8 / 4, p1, 1);
        int k2 = lookupCell(t, row, 2, lbl_1_data_27B8 + 0x108 / 4, p2, 1);
        if (k0 != p0 || k1 != p1 || k2 != p2) {
            int cnt = *(int*)(self + 0x6A94);
            if (cnt >= 0x14)
                return;
            *(int*)(self + 0x6A94) = cnt + 1;
            char* rec = self + 0x3F70 + cnt * 0x228;
            *(int*)(rec + 0) = k1;
            *(int*)(rec + 4) = k0;
            *(int*)(rec + 8) = k2;
            for (int i = 0; i < 0x28; i++) {
                float* f = (float*)(rec + 0xC + i * 0x14);
                f[0] = k[0];
                f[1] = k[2];
                f[2] = k[5];
                f[3] = k[4];
            }
        }
        char** tab3 = lbl_1_data_27B8 + 0x7F4 / 4;
        if (k0 == 1)
            tab3 = lbl_1_data_27B8 + 0x948 / 4;
        int idx = lookupCell(t, row, 3, tab3, 0, 0);
        if (idx >= 0 && idx < 0x1B) {
            float v[5];
            for (int j = 0; j < 5; j++) {
                u32 col = j + 4;
                if (col < fn_1_179734(t) && fn_1_179E94(t, row, col) == 0)
                    v[j] = fn_1_1798B0(t, row, col);
                else
                    v[j] = k[6];
            }
            float* dst = (float*)(self + 0x3F70 + *(int*)(self + 0x6A94) * 0x228 -
                                  0x228 + 0xC + idx * 0x14);
            for (int j = 0; j < 5; j++)
                dst[j] = v[j];
        }
        p0 = k0;
        p1 = k1;
        p2 = k2;
    }
    closeTable(t);
}

// Score of a record against a query: exact field matches weigh 32/16/8 and
// empty (zero) fields 4/2/1 for the same three fields.
static inline int score(int f0, int f1, int f2, int a, int b, int c) {
    return (f0 == a ? 32 : 0) + (f1 == b ? 16 : 0) + (f2 == c ? 8 : 0) +
           (f0 == 0 ? 4 : 0) + (f1 == 0 ? 2 : 0) + (f2 == 0 ? 1 : 0);
}

// Best RecA for (a, b, c) over the first +0x6A90 records (first best wins);
// returns the record's slot array (+0xC), or lbl_1_bss_7180 when none scores
// >= 0.
extern "C" void* fn_1_22B0C(char* self, int a, int b, int c) {
    int best = -1;
    char* res = lbl_1_bss_7180;
    for (int i = 0; i < *(int*)(self + 0x6A90); i++) {
        char* rec = self + i * 0x32C;
        int s = score(*(int*)(rec + 0), *(int*)(rec + 4), *(int*)(rec + 8), a, b, c);
        if (s > best) {
            best = s;
            res = rec + 0xC;
        }
    }
    return res;
}

// Same search over the RecB records (key0/key1 weights swapped); default lbl_1_bss_74A0.
extern "C" void* fn_1_22C00(char* self, int a, int b, int c) {
    int best = -1;
    char* res = lbl_1_bss_74A0;
    for (int i = 0; i < *(int*)(self + 0x6A94); i++) {
        char* rec = self + 0x3F70 + i * 0x228;
        int s = score(*(int*)(rec + 4), *(int*)(rec + 0), *(int*)(rec + 8), b, a, c);
        if (s > best) {
            best = s;
            res = rec + 0xC;
        }
    }
    return res;
}

// Name of key `idx` from the string table selected by `sel` (1 -> 3100,
// else 2FAC); 0 for a negative index.
extern "C" char* fn_1_22CF4(void* self, int idx, int sel) {
    if (idx >= 0) {
        char** tab = lbl_1_data_2FAC;
        if (sel == 1)
            tab = lbl_1_data_3100;
        return tab[idx];
    }
    return 0;
}
