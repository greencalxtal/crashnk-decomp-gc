// CRI unit, DOL .text 0x801D7E2C..0x801D808C: build marker check and the
// per-slot time entry ring. Slot records are 0x74 bytes from self+0x1150:
// +0x8 start, +0xC length, +0x28 ring, +0x2C capacity, +0x30 count,
// +0x34 write index, +0x38 read index.

#define FI(p, o) (*(int*)((char*)(p) + (o)))

struct Entry {
    int id;
    unsigned int start;
    unsigned int len;
};

struct Slot {
    int x0, x4;
    unsigned int start, len;
    int x10[6];
    Entry* ring;
    int cap, count, wr, rd;
};

extern "C" {
extern const unsigned int lbl_801EBEB8[];
int fn_801CFBFC(void* self, unsigned code);

void fn_801D7E2C(void) {
    if (lbl_801EBEB8[0x124 / 4] != 0x5a5a5a5a) fn_801CFBFC(0, 0xff000201);
}

// Takes the ring entry that covers pos, dropping the ones before it.
int fn_801D7E70(void* self, int idx, unsigned int pos, Entry* out) {
    Slot* s = (Slot*)((char*)self + 0x1150 + idx * 0x74);
    out->id = -1;
    Entry* ring = s->ring;
    unsigned int start = s->start;
    unsigned int len = s->len;
    if (ring == 0) return 0;
    unsigned int end = start + len;
    if (pos >= end) pos -= len;
    if (s->count != 0) {
        int rd = s->rd;
        int cap = s->cap;
        int j = rd;
        int i;
        for (i = 0; i < s->count; i++) {
            unsigned int a = ring[j].start;
            unsigned int b = a + ring[j].len;
            if (b <= end) {
                if (a <= pos && pos < b) break;
            } else {
                if (a <= pos && pos < end) break;
                if (start <= pos && pos < b - len) break;
            }
            j = j + 1 >= cap ? j + 1 - cap : j + 1;
        }
        if (i == s->count) i = -1;
        if (i != -1) {
            int k = rd + i >= cap ? rd + i - cap : rd + i;
            s->count -= i;
            s->rd = k;
            *out = s->ring[k];
        }
    }
    return 0;
}
}

static inline int push(Slot* s, const Entry* e) {
    if (s->count == s->cap) return -1;
    int w = s->wr + 1;
    s->ring[s->wr] = *e;
    w = w >= s->cap ? w - s->cap : w;
    s->count++;
    s->wr = w;
    return 0;
}

extern "C" {
int fn_801D7FC0(void* self, int idx, const Entry* e) {
    if (e->id < 0) return 0;
    Slot* s = (Slot*)((char*)self + 0x1150 + idx * 0x74);
    if (s->ring == 0) return 0;
    if (push(s, e) == -1) return fn_801CFBFC(self, 0xff000421);
    return 0;
}
}
