// main_rel unit .text 0x217A8C-0x217AA0
// Sound handle: whether its waveform data has an ARAM address.
// Names are placeholders: only offsets are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;

struct WaveformData {
    u8 pad00[0x08];
    u32 aramAddr;  // 0x08
};

struct Sound {
    u8 pad00[0x54];
    WaveformData* data;  // 0x54
};

extern "C" bool fn_1_217A8C(Sound* self) {
    return self->data->aramAddr != 0;
}
