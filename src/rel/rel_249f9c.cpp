// REL unit .text 0x249F9C..0x249FC4: chunk index helper.
// var = idx + base[+8]; if (var >= base[+0]) var -= base[+0];
// returns base[+0xC] + var*4 (pointer into chunk array).

typedef unsigned int u32;

extern "C" {
void* fn_1_249F9C(void* arg0, u32 arg1);
}

extern "C" void* fn_1_249F9C(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 count = *(u32*)(arg0 + 0);
    u32 var = arg1 + *(u32*)(arg0 + 8);
    if (var >= count) {
        var -= count;
    }
    return (char*)*(void**)(arg0 + 0xC) + var * 4;
}
