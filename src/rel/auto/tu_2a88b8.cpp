// REL unit .text 0x2A88B8..0x2A8B78 (Havok physics: union-find over ints).
//
// The object holds two int vectors {cap, size, data}: the parent table at
// +0x00 (negative entry = root) and a list of pending pairs' result at
// +0x0C, plus a cursor at +0x18.
// fn_1_2A88B8 path-compresses every entry of both vectors to its root.
// fn_1_2A8954 resets the table (fill with the -1 constant), builds the
// list from the pair array and compresses it.
// fn_1_2A8A50 pops the next unvisited root's class into `out`.
// Names are local placeholders: only offsets and call targets are verified.

#pragma auto_inline off

struct IntVec {
    int cap;    // 0x00
    int size;   // 0x04
    int* data;  // 0x08
    int* begin() { return data; }
    int* end() { return data + size; }
};

struct UnionFind {
    IntVec parent;  // 0x00
    IntVec list;    // 0x0C (size at +0x10, data at +0x14)
    int cursor;     // 0x18
    int* at(int i) { return &parent.data[i]; }
};

struct PairVec {
    int cap;
    int size;
    int (*data)[2];
    int (*begin())[2] { return data; }
    int (*end())[2] { return data + size; }
};

extern "C" {
extern int lbl_1_data_38000;
extern char lbl_1_data_38004;
void fn_1_2574E0(UnionFind* self, int n, void* fill);
void fn_1_244A1C(IntVec* v, int n);
int fn_1_2A8670(UnionFind* self, int a, int b);
void fn_1_23A1C8(IntVec* v, int* pos, int n, int* value);

void fn_1_2A88B8(UnionFind* self) {
    int* p = self->parent.begin();
    int* end = self->parent.end();
    for (; p != end; p++) {
        if (*p >= 0) {
            while (*self->at(*p) >= 0)
                *p = *self->at(*p);
        }
    }
    p = self->list.begin();
    end = self->list.end();
    for (; p != end; p++) {
        while (*self->at(*p) >= 0)
            *p = *self->at(*p);
    }
}

void fn_1_2A8954(UnionFind* self, PairVec* pairs, int n) {
    fn_1_2574E0(self, n, &lbl_1_data_38004);
    int* p = self->parent.begin();
    int* end = p + self->parent.size;
    for (; p != end; p++)
        *p = lbl_1_data_38000;
    self->list.size = 0;
    fn_1_244A1C(&self->list, pairs->size);
    int (*e)[2] = pairs->begin();
    int (*pe)[2] = pairs->end();
    for (; e != pe; e++) {
        int r = fn_1_2A8670(self, (*e)[0], (*e)[1]);
        fn_1_23A1C8(&self->list, self->list.data + self->list.size, 1, &r);
    }
    fn_1_2A88B8(self);
    self->cursor = 0;
}

int fn_1_2A8A50(UnionFind* self, IntVec* out) {
    int n = self->list.size;
    int i = self->cursor;
    for (; i < n; i++) {
        int root = self->list.data[i];
        if (root < 0)
            continue;
        out->size = 0;
        fn_1_23A1C8(out, out->data + out->size, 1, &i);
        self->cursor = i + 1;
        self->list.data[i] = -1;
        for (int j = i + 1; j < n; j++) {
            if (root == self->list.data[j]) {
                fn_1_23A1C8(out, out->data + out->size, 1, &j);
                self->list.data[j] = -1;
            }
        }
        return 1;
    }
    return 0;
}
}
