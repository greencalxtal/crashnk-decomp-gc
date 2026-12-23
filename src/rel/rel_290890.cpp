// main_rel unit .text 0x290890-0x290968
// Rebuilds the 4x3 rotation from the quaternion at +0x40, writes the position
// into its translation row, multiplies it by the previous 3x4 transform into
// +0x120 and counts the update at +0x294.

typedef float Mtx34[3][4];
typedef float Mtx43[4][3];

struct Hk787Motion {
    void* vt;               // 0x000
    unsigned char pad04[0x2C];
    float pos[3];           // 0x030
    unsigned char pad3c[0x04];
    float quat[4];          // 0x040
    unsigned char pad50[0x10];
    float vel[3];           // 0x060
    unsigned char pad6c[0x04];
    float ang[3];           // 0x070
    unsigned char pad7c[0x34];
    float prev[3][4];       // 0x0B0
    float rot[4][3];        // 0x0E0
    unsigned char pad110[0x10];
    float out[3][4];        // 0x120
    unsigned char pad150[0x60];
    float dt;               // 0x1B0
    unsigned char pad1b4[0x0C];
    float cur[3][4];        // 0x1C0
    float vel34[3][4];      // 0x1F0
    unsigned char pad220[0x68];
    int cap288;             // 0x288
    int count;              // 0x28C
    void** items;           // 0x290
    int counter;            // 0x294
    unsigned char pad298[0x08];
    float acc[3];           // 0x2A0
};

extern "C" {
void fn_1_2F2114(void* rot, void* quat);
void fn_1_2F1AE4(Mtx34 d, const Mtx43 a, const Mtx34 b);
void fn_1_2396A0(void* dst, const void* src, unsigned int n);
}

extern "C" void fn_1_290890(Hk787Motion* self) {
    fn_1_2F2114(self->rot, self->quat);
    self->rot[3][0] = self->pos[0];
    self->rot[3][1] = self->pos[1];
    self->rot[3][2] = self->pos[2];
    Mtx34 prod;
    fn_1_2F1AE4(prod, self->rot, self->prev);
    fn_1_2396A0(self->out, prod, sizeof(Mtx34));
    self->counter++;
}
