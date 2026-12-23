// main_rel unit .text 0x1CA4C0-0x1CA958 (GUI: tornado/flash tween driver).
//
// The object (passed as self) is the one built by fn_1_1CA240. fn_1_1CA4C0 is
// the per-frame step: it ticks a state counter (+4) and, once the timer (+8)
// passes the limit taken from the global at 84C0, advances the sequence.
// fn_1_1CA628 / fn_1_1CA7AC / fn_1_1CA804 start or restart a sequence, and
// fn_1_1CA8C4 applies a delta to the two active item arrays.
//
// Refcount helpers mirror the inline pattern in the retail code: the acquired
// object's +4 word is incremented, and it is released (and freed through
// fn_800590E4 when the masked count reaches 0).

typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern void* lbl_1_bss_84C0;          // global: pointer to a block whose +8 holds the timer source
extern void* lbl_1_bss_4C070;         // global: sequencer object (+0x2C = enable)
extern u8 lbl_1_data_265E4[];         // tuning block (+0x0C fade, +0x10 appear time)

void fn_1_1CA958(void* self);
void* fn_1_1A2CC4(void);
void fn_1_1A2D64(void);
void fn_1_1A317C(s32 a);
void fn_1_1A6C80(void* obj, s32 a, s32 b, u8 c);
void fn_1_1C35F4(void* self, void* callback, int n);
void fn_1_1CBA88(void* p);
void fn_1_1CCA28(void* self);
void fn_1_1CB4F0(void* p, s32 delta);
void fn_1_1CCC54(void* self, s32 flag);
void fn_800590E4(void* p);
void fn_1_1CAC08(void* self);
void fn_1_1CCD08(void* self);
void fn_1_1CD0A4(void* self);
}

struct Seq4C0 {
    void* pad00;          // 0x00 (set to the first argument by fn_1_1CA240)
    s32 state;            // 0x04 (step counter)
    u32 timer;            // 0x08
    s32 f0C;              // 0x0C
    s32 f10;              // 0x10
    u8 f14;               // 0x14
    u8 pad15[3];
    void** arr18;         // 0x18
    s32 count1C;          // 0x1C
    s32 active20;         // 0x20
    void* blk24;          // 0x24
    s32 f28;              // 0x28
    void** arr2C;         // 0x2C
    s32 count30;          // 0x30
    s32 active34;         // 0x34
    void* blk38;          // 0x38
    void* f3C;            // 0x3C
};

// Acquire: returns the shared object with its refcount (+4) raised.
static void* acquire_ref(void) {
    void* p = fn_1_1A2CC4();
    if (p != 0) {
        ((s32*)p)[1] += 1;
    }
    return p;
}

// Release: drops the refcount and frees through fn_800590E4 at zero.
static void release_ref(void* p) {
    if (p != 0) {
        s32* rc = (s32*)((u8*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Timer source: lbl_1_bss_84C0 -> +8 -> +0xC is the current limit.
static u32 timer_limit(void) {
    void* g8 = *(void**)((u8*)lbl_1_bss_84C0 + 8);
    return *(u32*)((u8*)g8 + 0xC);
}

static s32 timer_step(void) {
    void* g8 = *(void**)((u8*)lbl_1_bss_84C0 + 8);
    return *(s32*)((u8*)g8 + 8);
}

extern "C" void fn_1_1CA804(Seq4C0* self);
extern "C" void fn_1_1CA8C4(Seq4C0* self, s32 delta);

extern "C" void fn_1_1CA4C0(Seq4C0* self) {
    fn_1_1CCA28(self->f3C);
    s32 st = self->state;
    if (st == 0) {
        fn_1_1CBA88(self->blk38);
        return;
    }
    if (timer_limit() < self->timer) {
        s32 delta = timer_step();
        if (st == 2) {
            delta = -delta;
        }
        fn_1_1CA8C4(self, delta);
        return;
    }

    fn_1_1CA958(self);
    self->state = self->state + 1;
    if (self->state == 2) {
        fn_1_1A6C80(lbl_1_bss_4C070, self->f0C, self->f10, self->f14);
        self->f0C = 0;
        self->timer = self->timer + *(u32*)(lbl_1_data_265E4 + 0x10);
        fn_1_1CA804(self);
        return;
    }
    self->state = 0;
    fn_1_1A2D64();
    if (*(u32*)((u8*)lbl_1_bss_4C070 + 0x2C) != 0) {
        void* p = acquire_ref();
        fn_1_1C35F4(p, (void*)fn_1_1CD0A4, 0);
        release_ref(p);
    }
}

// fn_1_1CA628: flag != 0 stops the sequence (ticks the sequencer); flag == 0
// starts it with the given arguments and the timer offset from the tuning block.
extern "C" void fn_1_1CA628(Seq4C0* self, s32 a, s32 b, u8 flag, u8 c) {
    if (flag != 0) {
        if (*(u32*)((u8*)lbl_1_bss_4C070 + 0x2C) != 0) {
            void* p = acquire_ref();
            // shortcut: p is not null-checked before the +0x28 read (retail does the same)
            fn_1_1A317C(*(s32*)((u8*)p + 0x28));
            release_ref(p);
        }
        fn_1_1A6C80(lbl_1_bss_4C070, a, b, c);
        return;
    }
    self->state = 1;
    self->timer = timer_limit();
    self->timer = self->timer + *(u32*)(lbl_1_data_265E4 + 0xC);
    self->f0C = a;
    self->f10 = b;
    self->f14 = c;
    if (*(u32*)((u8*)lbl_1_bss_4C070 + 0x2C) != 0) {
        void* p = acquire_ref();
        fn_1_1A317C(*(s32*)((u8*)p + 0x28));
        fn_1_1C35F4(p, (void*)fn_1_1CAC08, 0);
        release_ref(p);
    }
}

extern "C" void fn_1_1CA7AC(Seq4C0* self) {
    self->state = 2;
    self->timer = timer_limit();
    self->timer = self->timer + *(u32*)(lbl_1_data_265E4 + 0x10);
    fn_1_1CA804(self);
}

extern "C" void fn_1_1CA804(Seq4C0* self) {
    if (*(u32*)((u8*)lbl_1_bss_4C070 + 0x2C) != 0) {
        void* p = acquire_ref();
        fn_1_1C35F4(p, (void*)fn_1_1CAC08, 0);
        fn_1_1C35F4(p, (void*)fn_1_1CCD08, 0);
        release_ref(p);
    }
    fn_1_1CA8C4(self, *(s32*)(lbl_1_data_265E4 + 0x10));
}

extern "C" void fn_1_1CA8C4(Seq4C0* self, s32 delta) {
    s32 i;
    for (i = 0; i < self->active20; i++) {
        fn_1_1CB4F0(self->arr18[i], delta);
    }
    for (i = 0; i < self->active34; i++) {
        fn_1_1CCC54(self->arr2C[i], delta);
    }
}
