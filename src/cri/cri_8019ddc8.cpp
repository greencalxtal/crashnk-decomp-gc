// cri unit .text 0x8019DDC8-0x8019DE44
// Byte offset of the first 0x8000 halfword (a chunk header) in [data, data+len).

#pragma optimize_for_size off

extern "C" {
int fn_8019DDC8(short* data, int len, short* out) {
    int off = 0;
    int found = 0x7FFFFFFF;
    for (int i = 0; i < len - 1; i += 2) {
        if (*data == -0x8000) {
            found = off < 0x7FFFFFFF ? off : 0x7FFFFFFF;
            break;
        }
        off += 2;
        data++;
    }
    if (found != 0x7FFFFFFF) {
        *out = found;
        return 0;
    }
    *out = 0;
    return -1;
}
}
