#ifndef REL_VV_VOLUME_H
#define REL_VV_VOLUME_H

// Shared declarations of the VV volume/voice group classes
// (REL .text 0x20EC40..0x20F81C). Names are placeholders.
#include "rel/vv_scene.h"

struct Pool5D288 {
    u8 pad0[0xF9];
    u8 flag;    // 0xF9
    s8 guard;   // 0xFA
    u8 padFB[0x10C - 0xFB];
    u32 volumeGroupList;    // 0x10C (retail lbl_1_bss_5D394)
    u32 volumeGroup;        // 0x110 (retail lbl_1_bss_5D398)
    u8 pad114[0x138 - 0x114];
    u32 volumeControl;      // 0x138 (retail lbl_1_bss_5D3C0)
    u8 pad13C[0x14C - 0x13C];
    u32 voiceGroupList;     // 0x14C
    u32 voiceGroupMeta;     // 0x150 (retail lbl_1_bss_5D3D8)
    u8 pad154[0x16C - 0x154];
    u32 streamingSource;    // 0x16C (retail lbl_1_bss_5D3F4)
    u8 pad170[0x180 - 0x170];
    u32 streamingQueueList; // 0x180
    u8 pad184[0x18C - 0x184];
    u32 streamingQueue;     // 0x18C (retail lbl_1_bss_5D414)
    u8 pad190[0x1A8 - 0x190];
    u32 nonRefSourceList;   // 0x1A8 (retail lbl_1_bss_5D430)
    u32 sourceList;         // 0x1AC
    u8 pad1B0[0x1BC - 0x1B0];
    u32 sourceMeta;         // 0x1BC (retail lbl_1_bss_5D444)
    u8 pad1C0[0x1F0 - 0x1C0];
    u32 listenerMeta;       // 0x1F0 (retail lbl_1_bss_5D478)
    u8 pad1F4[0x21C - 0x1F4];
    u32 audioContextMeta;   // 0x21C (retail lbl_1_bss_5D4A4)
    u8 pad220[0x248 - 0x220];
    u32 waveFileMeta;       // 0x248 (retail lbl_1_bss_5D4D0)
    u8 pad24C[0x25C - 0x24C];
    u32 gcStreamingSource;  // 0x25C (retail lbl_1_bss_5D4E4)
    u8 pad260[0x264 - 0x260];
    u32 waveformData;       // 0x264 (retail lbl_1_bss_5D4EC)
    u8 pad268[0x288 - 0x268];
    u32 source;             // 0x288 (retail lbl_1_bss_5D510)
    u8 pad28C[0x298 - 0x28C];
    u32 listener;           // 0x298 (retail lbl_1_bss_5D520)
    u8 pad29C[0x2A8 - 0x29C];
    u32 streamList;         // 0x2A8
    u8 pad2AC[0x2B0 - 0x2AC];
    u32 audioContext;       // 0x2B0
};
extern "C" Pool5D288 lbl_1_bss_5D288;

static inline void volumeOnce(Pool5D288* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" {
void fn_8003A1D4(void* field, float v);
extern u32 lbl_1_bss_5D394;
extern u32 lbl_1_bss_5D398;
extern u32 lbl_1_bss_5D3C0;
extern char lbl_1_data_2F010[];
extern const float lbl_1_rodata_176E0;
}

#endif
