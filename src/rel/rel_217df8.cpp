// main_rel unit .text 0x217DF8-0x2180B8
// Gamecube sound source / waveform data. fn_1_217DF8 and fn_1_218064 are the
// release hooks (vtable slot 0x0C) of the two classes; fn_1_217E6C allocates
// the ARAM block of a waveform and fills the AX parameter blocks (address, SRC,
// ADPCM, ADPCM loop) from the 0x60-byte GC-DSP ADPCM header.
// Names are placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct AramHeap;

extern "C" {
s32 OSDisableInterrupts();
s32 OSRestoreInterrupts(s32 enabled);
void MIXReleaseChannel(void* voice);
void AXFreeVoice(void* voice);
void fn_80058A30(void* self);
u32 fn_1_215A04(AramHeap* heap, u32 size);
void fn_1_215A34(AramHeap* heap, u32 addr, u32 size);
extern const f32 lbl_1_rodata_17824[];  // 32000
}

struct AramHeap {
    u32 cur;  // 0x00
    u32 end;  // 0x04
};

struct Audio {
    u8 pad00[0x28];
    u32 zeroAddr;   // 0x28: ARAM address looped by one-shot voices
    AramHeap heap;  // 0x2C
};
extern "C" Audio* lbl_1_bss_5D550;

struct Sound {
    u8 pad00[0x4C];
    void* voice;  // 0x4C
};

struct DspHeader {
    u32 numSamples;    // 0x00
    u32 numNibbles;    // 0x04
    u32 sampleRate;    // 0x08
    u16 loopFlag;      // 0x0C
    u16 format;        // 0x0E
    u32 startAddr;     // 0x10
    u32 endAddr;       // 0x14
    u32 currentAddr;   // 0x18
    u16 coef[16];      // 0x1C
    u16 gain;          // 0x3C
    u16 predScale;     // 0x3E
    u16 yn1;           // 0x40
    u16 yn2;           // 0x42
    u16 loopPredScale; // 0x44
    u16 loopYn1;       // 0x46
    u16 loopYn2;       // 0x48
};

struct WaveformData {
    u8 pad00[0x08];
    u32 aramAddr;  // 0x08
    u32 size;      // 0x0C
    // AXPBADDR
    u16 loopFlag;       // 0x10
    u16 format;         // 0x12
    u16 loopAddrHi;     // 0x14
    u16 loopAddrLo;     // 0x16
    u16 endAddrHi;      // 0x18
    u16 endAddrLo;      // 0x1A
    u16 currentAddrHi;  // 0x1C
    u16 currentAddrLo;  // 0x1E
    // AXPBADPCM
    u16 coef[16];   // 0x20
    u16 gain;       // 0x40
    u16 predScale;  // 0x42
    u16 yn1;        // 0x44
    u16 yn2;        // 0x46
    // AXPBSRC
    u16 ratioHi;          // 0x48
    u16 ratioLo;          // 0x4A
    u16 currentAddrFrac;  // 0x4C
    u16 lastSamples[4];   // 0x4E
    // AXPBADPCMLOOP
    u16 loopPredScale;  // 0x56
    u16 loopYn1;        // 0x58
    u16 loopYn2;        // 0x5A
    f32 srcRatio;       // 0x5C
};

extern "C" void fn_1_217DF8(Sound* self) {
    s32 enabled = OSDisableInterrupts() != 0;
    if (self->voice) {
        MIXReleaseChannel(self->voice);
        AXFreeVoice(self->voice);
        self->voice = 0;
    }
    OSRestoreInterrupts(enabled);
    fn_80058A30(self);
}

extern "C" bool fn_1_217E6C(WaveformData* self, u32 size, const DspHeader* __restrict hdr, u8 loop) {
    Audio* audio = lbl_1_bss_5D550;
    self->aramAddr = fn_1_215A04(&audio->heap, size);
    if (self->aramAddr == 0) return false;

    self->size = size;
    self->srcRatio = (f32)hdr->sampleRate / lbl_1_rodata_17824[0];

    // ARAM addresses are in nibbles; 2 skips the frame header.
    self->loopFlag = loop;
    self->format = hdr->format;
    u32 addr = (self->loopFlag ? self->aramAddr : audio->zeroAddr) * 2 + 2;
    self->loopAddrHi = addr >> 16;
    self->loopAddrLo = addr;
    addr = hdr->endAddr + self->aramAddr * 2;
    self->endAddrHi = addr >> 16;
    self->endAddrLo = addr;
    addr = self->aramAddr * 2 + 2;
    self->currentAddrHi = addr >> 16;
    self->currentAddrLo = addr;

    self->coef[0] = hdr->coef[0];
    self->coef[1] = hdr->coef[1];
    self->coef[2] = hdr->coef[2];
    self->coef[3] = hdr->coef[3];
    self->coef[4] = hdr->coef[4];
    self->coef[5] = hdr->coef[5];
    self->coef[6] = hdr->coef[6];
    self->coef[7] = hdr->coef[7];
    self->coef[8] = hdr->coef[8];
    self->coef[9] = hdr->coef[9];
    self->coef[10] = hdr->coef[10];
    self->coef[11] = hdr->coef[11];
    self->coef[12] = hdr->coef[12];
    self->coef[13] = hdr->coef[13];
    self->coef[14] = hdr->coef[14];
    self->coef[15] = hdr->coef[15];
    self->gain = hdr->gain;
    self->predScale = hdr->predScale;
    self->yn1 = hdr->yn1;
    self->yn2 = hdr->yn2;

    u32 ratio = (u32)self->srcRatio;  // retail does not scale to 16.16 here
    self->ratioHi = ratio >> 16;
    self->ratioLo = ratio;
    self->currentAddrFrac = 0;
    self->lastSamples[0] = 0;
    self->lastSamples[1] = 0;
    self->lastSamples[2] = 0;
    self->lastSamples[3] = 0;

    self->loopPredScale = hdr->loopPredScale;
    self->loopYn1 = hdr->loopYn1;
    self->loopYn2 = hdr->loopYn2;
    return true;
}

extern "C" void fn_1_218064(WaveformData* self) {
    if (self->aramAddr) {
        fn_1_215A34(&lbl_1_bss_5D550->heap, self->aramAddr, self->size);
    }
    fn_80058A30(self);
}
