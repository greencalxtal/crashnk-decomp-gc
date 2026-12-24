// CRI SJ ring buffer: chunk counter getter (.text 0x801AA6F4..0x801AA70C).

struct SjRbf {
    char pad0[0x28];
    int cnt[2][2];  // +0x28
};

extern "C" int fn_801AA6F4(SjRbf* h, int i, int j) {
    return h->cnt[i][j];
}
