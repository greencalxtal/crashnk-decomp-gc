// REL unit .text 0x207E4..0x20878: load the button map and dead zone tables
// into the +0x754 sub-object and the tactile (rumble) table, then call virtual
// slot 0x14 of the four 0x170-byte channels at +0x168 with zeros.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

// Each controller channel (0x170 bytes); only the two slots used are named.
struct Channel {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14(int a, int b, int c);
    u8 pad4[0x16C];
};

struct Controls {
    u8 pad0[0x168];
    Channel channels[4]; // 0x168
    u8 pad728[0x2C];
    u8 maps[4];          // 0x754
};

extern "C" {
// -1.0f, then the file names: +0x04 "controls/buttonmaps.csv",
// +0x1C "controls/deadzonemaps.csv", +0x38 "controls/tactile.csv".
extern char lbl_1_data_26A8[];
void fn_1_22104(void* maps, const char* file);
void fn_1_225E0(void* maps, const char* file);
void fn_1_2425C(const char* file);
}

extern "C" void fn_1_207E4(Controls* self) {
    // Held as an integer so GC/2.7 keeps the base in a register, like retail.
    u32 files = (u32)lbl_1_data_26A8;
    fn_1_22104(self->maps, (const char*)(files + 0x4));
    fn_1_225E0(self->maps, (const char*)(files + 0x1C));
    fn_1_2425C((const char*)(files + 0x38));
    for (int i = 0; i < 4; i++) {
        self->channels[i].v14(0, 0, 0);
    }
}
