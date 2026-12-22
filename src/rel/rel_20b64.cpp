// REL unit .text 0x20B64..0x20C18: call virtual slot 0x10 with 0 on the four
// 0x170-byte channels at +0x168, then with 1 on the first lbl_1_bss_28B0->0x4C
// channel pointers at +0x728, and clear the pending byte at +0x7200.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

// Each controller channel (0x170 bytes); only the two slots used are named.
struct Channel {
    virtual void v08();
    virtual void v0C();
    virtual void v10(int a);
    u8 pad4[0x16C];
};

struct Controls {
    u8 pad0[0x168];
    Channel channels[4]; // 0x168
    Channel* players[4]; // 0x728
    u8 pad738[0x7200 - 0x738];
    u8 pending;          // 0x7200
};

struct Game {
    u8 pad0[0x4C];
    int numPlayers; // 0x4C
};

extern "C" Game* lbl_1_bss_28B0;

extern "C" void fn_1_20B64(Controls* self) {
    int i;
    for (i = 0; i < 4; i++) {
        self->channels[i].v10(0);
    }
    int n = lbl_1_bss_28B0->numPlayers;
    for (i = 0; i < n; i++) {
        self->players[i]->v10(1);
    }
    self->pending = 0;
}
