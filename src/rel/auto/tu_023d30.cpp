// main_rel unit .text 0x23D30-0x23F8C: the four per-port entries at
// lbl_1_bss_7B90 and their asynchronous start through fn_80196AC8.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;

struct Entry {
    int state;   // 0x00
    int status;  // 0x04
    int chan;    // 0x08
    int time;    // 0x0C
    int type;    // 0x10
    void* x14;   // 0x14
    void* x18;   // 0x18
    u8 x1C;      // 0x1C
    bool busy;   // 0x1D
    u8 pad1E[2];
};

extern "C" {
extern Entry lbl_1_bss_7B90[];

int fn_80196AC8(int chan, int a, int b, void* c, void* d, u8* out, void (*cb)(int, int));

Entry* fn_1_23F0C(void* unused, int i);
void fn_1_23EC8(int chan, int result);
void fn_1_23F20(Entry* e);

void fn_1_23D30(void* unused, void* a, void* b) {
    for (int i = 0; i < 4; i++) {
        lbl_1_bss_7B90[i].x14 = a;
        lbl_1_bss_7B90[i].x18 = b;
    }
}

void fn_1_23D5C(void* self, int* types, int delta) {
    Entry* e;
    int i;
    for (i = 0; i < 4; i++) {
        e = &lbl_1_bss_7B90[i];
        e->type = types[i];
        e->time += delta;
        int* time = &e->time;
        switch (e->state) {
        case 0:
            e->status = 0;
            break;
        case 1:
            if (!e->busy) {
                fn_1_23F20(e);
            }
            e->status = 1;
            break;
        case 2:
            e->state = 0;
            *time = 0;
            e->status = 2;
            break;
        case 3:
            e->state = 0;
            *time = 0;
            e->status = 3;
            break;
        default:
            e->status = 0;
            break;
        }
        if (types[i] == 0x40000) {
            switch (fn_1_23F0C(self, i)->status) {
            case 0: {
                Entry* f = fn_1_23F0C(self, i);
                if (f->type == 0x40000) {
                    f->state = 1;
                    f->time = 0;
                    fn_1_23F20(f);
                }
                break;
            }
            case 1:
                break;
            }
        }
    }
}

void fn_1_23EC8(int chan, int result) {
    lbl_1_bss_7B90[chan].busy = 0;
    if (result == 0) {
        lbl_1_bss_7B90[chan].state = 2;
        lbl_1_bss_7B90[chan].time = 0;
    }
}

Entry* fn_1_23F0C(void* unused, int i) {
    return &lbl_1_bss_7B90[i];
}

void fn_1_23F20(Entry* e) {
    e->busy = 1;
    int r = fn_80196AC8(e->chan, 0, 2, e->x14, e->x18, &e->x1C, fn_1_23EC8);
    if (e->busy) {
        e->busy = !r;
    }
}
}
