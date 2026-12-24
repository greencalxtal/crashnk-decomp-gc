// Header decoder object of the CRI ADX stream (retail 0x8019BF2C-0x8019EAC4).
#ifndef CRI_ADXB_H
#define CRI_ADXB_H

struct Adxb {
    short x0;          // 0x00
    short x2;          // 0x02
    int state;         // 0x04
    void* dec;         // 0x08
    signed char type;  // 0x0C encoding
    signed char bits;  // 0x0D
    signed char ch;    // 0x0E
    signed char blk;   // 0x0F
    int spb;           // 0x10
    int rate;          // 0x14
    int total;         // 0x18
    short x1C;
    short pad1E;
    int x20;
    short x24;
    short x26;
    int x28;
    int x2C;
    int x30;
    int x34;
    int pad38;
    short* x3C;        // 0x3C PCM buffer
    int x40;
    int x44;
    const signed char* src;  // 0x48
    int x4C;
    int x50;           // channels
    int x54;           // block size
    int x58;           // samples per block
    short* x5C;
    int x60;
    int x64;
    int x68;
    int x6C;
    int x70;
    int x74;
    void (*cb1)(void*, int*, int*, int*);  // 0x78
    void* cb1Arg;
    void (*cb2)(void*, int, int);          // 0x80
    void* cb2Arg;
    int x88;
    int x8C;
    int x90;
    int x94;
    short fmt;         // 0x98
    short pad9A;
    short key[3];      // 0x9C
    short padA2[7];
    int xB0;
    int padB4[2];
    int xBC;
    int xC0[4];
    short xD0;
    short xD2;
};

#endif
