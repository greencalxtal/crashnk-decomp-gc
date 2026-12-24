// DOL unit .text 0x80152E24..0x801530D0: libpng 1.0.8 pngerror.c. png_default_error
// ends in abort() instead of the stock longjmp.
#include "png/png_priv.h"

struct FILE {
    u8 pad_00[0x50];
};

extern "C" {
extern FILE __files[];
int fprintf(FILE* stream, const char* format, ...);
void abort();
void png_default_error(png_structp png, const char* message);
void png_default_warning(png_structp png, const char* message);
void png_format_buffer(png_structp png, char* buffer, const char* error_message);
}

#define stderr (&__files[2])

void png_error(png_structp png, const char* message) {
    if (png->error_fn != 0) {
        (*(png->error_fn))(png, message);
    }
    // if the custom handler does not exist, or returns, use the default one
    png_default_error(png, message);
}

void png_warning(png_structp png, const char* message) {
    if (png->warning_fn != 0) {
        (*(png->warning_fn))(png, message);
    } else {
        png_default_warning(png, message);
    }
}

#define isnonalpha(c) ((c) < 41 || (c) > 122 || ((c) > 90 && (c) < 97))

static const char png_digit[16] = {'0', '1', '2', '3', '4', '5', '6', '7',
                                   '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

// Copies 64 bytes of the message whatever its length, as libpng does.
void png_format_buffer(png_structp png, char* buffer, const char* error_message) {
    int iout = 0, iin = 0;

    while (iin < 4) {
        int c = png->chunk_name[iin++];
        if (isnonalpha(c)) {
            buffer[iout++] = '[';
            buffer[iout++] = png_digit[(c & 0xF0) >> 4];
            buffer[iout++] = png_digit[c & 0x0F];
            buffer[iout++] = ']';
        } else {
            buffer[iout++] = (u8)c;
        }
    }

    if (error_message == 0) {
        buffer[iout] = 0;
    } else {
        buffer[iout++] = ':';
        buffer[iout++] = ' ';
        memcpy(buffer + iout, error_message, 64);
        buffer[iout + 63] = 0;
    }
}

// png_format_buffer writes up to 18 + 64 bytes; the retail buffer is 2 short and
// the excess lands in stack padding there.
#ifdef PORT
#define PNG_MSG_SIZE (18 + 64)
#else
#define PNG_MSG_SIZE 80
#endif

// retail keeps the calls of the chunk variants
#pragma dont_inline on
void png_chunk_error(png_structp png, const char* message) {
    char msg[PNG_MSG_SIZE];
    png_format_buffer(png, msg, message);
    png_error(png, msg);
}

void png_chunk_warning(png_structp png, const char* message) {
    char msg[PNG_MSG_SIZE];
    png_format_buffer(png, msg, message);
    png_warning(png, msg);
}
#pragma dont_inline reset

void png_default_error(png_structp png, const char* message) {
    fprintf(stderr, "libpng error: %s\n", message);
    abort();
}

void png_default_warning(png_structp png, const char* message) {
    fprintf(stderr, "libpng warning: %s\n", message);
    if (png == 0) {
        return;
    }
}

void png_set_error_fn(png_structp png, void* error_ptr, png_error_ptr error_fn, png_error_ptr warning_fn) {
    png->error_ptr = error_ptr;
    png->error_fn = error_fn;
    png->warning_fn = warning_fn;
}
