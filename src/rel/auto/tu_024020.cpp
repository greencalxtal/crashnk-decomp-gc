// main_rel unit .text 0x24020-0x2415C: probe the four memory card slots for a
// save of this game. Names are local placeholders: only offsets, vtable slots
// and call targets are verified.

typedef unsigned char u8;
typedef unsigned int u32;

// Allocator: alloc at vtable +0x1C, free at +0x2C.
struct Heap {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // 0x1C
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free(void* p);  // 0x2C
};

struct Probe {
    u8 active;   // 0x00
    u8 found;    // 0x01
    Heap* heap;  // 0x04
};

extern "C" {
extern u32 lbl_1_data_324C;      // game code "GCNE"
extern char* lbl_1_data_3244[];  // two file names

void* fn_1_1364FC(void* mem, Heap* heap, int slot);
u8 fn_1_136568(void* card, u32 gameCode, char** names, int count);
void fn_1_13642C(void* card, int flag);

void fn_1_24020(Probe* self) {
    self->active = 1;
    self->found = 0;
}

static inline void* findSave(Probe* self) {
    int i;
    void* card;
    for (i = 0; i < 4; i++) {
        card = self->heap->alloc(0x58);
        if (card) {
            card = fn_1_1364FC(card, self->heap, i);
        }
        if (fn_1_136568(card, lbl_1_data_324C, lbl_1_data_3244, 2)) {
            return card;
        }
        if (card) {
            fn_1_13642C(card, 0);
        }
        self->heap->free(card);
    }
    return 0;
}

void fn_1_24034(Probe* self) {
    if (self->active) {
        void* card = findSave(self);
        if (card) {
            if (card) {
                fn_1_13642C(card, 0);
            }
            self->heap->free(card);
            self->active = 0;
            self->found = 1;
        } else {
            self->found = 0;
        }
    }
}
}
