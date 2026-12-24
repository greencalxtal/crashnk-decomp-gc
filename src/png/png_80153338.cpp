// DOL unit .text 0x80153338..0x8015362C: libpng 1.0.8 pngmem.c.
#include "png/png_priv.h"

extern "C" {
void* fn_80073644(u32 size);  // malloc
void free(void* ptr);
}

// png_create_struct_2
void* fn_80153338(int type, png_malloc_ptr malloc_fn) {
    u32 size;
    void* struct_ptr;

    if (type == PNG_STRUCT_INFO) {
        size = sizeof(png_info);
    } else if (type == PNG_STRUCT_PNG) {
        size = sizeof(png_struct);
    } else {
        return 0;
    }

    if (malloc_fn != 0) {
        if ((struct_ptr = (*malloc_fn)(0, size)) != 0) {
            memset(struct_ptr, 0, size);
        }
        return struct_ptr;
    }
    if ((struct_ptr = fn_80073644(size)) != 0) {
        memset(struct_ptr, 0, size);
    }
    return struct_ptr;
}

// png_destroy_struct_2: free_fn gets an uninitialised dummy png_struct, as in libpng.
void fn_801533E4(void* struct_ptr, png_free_ptr free_fn) {
    if (struct_ptr != 0) {
        if (free_fn != 0) {
            png_struct dummy_struct;
            png_structp png = &dummy_struct;
            (*free_fn)(png, struct_ptr);
            return;
        }
        free(struct_ptr);
    }
}

// png_malloc
void* fn_8015342C(png_structp png, u32 size) {
    if (png == 0 || size == 0) {
        return 0;
    }
    if (png->malloc_fn != 0) {
        return (*(png->malloc_fn))(png, size);
    }
    return png_malloc_default(png, size);
}

void* png_malloc_default(png_structp png, u32 size) {
    void* ret = fn_80073644(size);
    if (ret == 0) {
        png_error(png, "Out of Memory");
    }
    return ret;
}

// png_free
void fn_801534D0(png_structp png, void* ptr) {
    if (png == 0 || ptr == 0) {
        return;
    }
    if (png->free_fn != 0) {
        (*(png->free_fn))(png, ptr);
        return;
    }
    fn_8015351C(png, ptr);
}

// png_free_default
void fn_8015351C(png_structp png, void* ptr) {
    if (png == 0 || ptr == 0) {
        return;
    }
    free(ptr);
}

// The size checks below only fire where size_t is narrower than 32 bits.
void* png_memcpy_check(png_structp png, void* dst, const void* src, u32 length) {
    unsigned long size = (unsigned long)length;
    if ((u32)size != length) {
        png_error(png, "Overflow in png_memcpy_check.");
    }
    return memcpy(dst, src, size);
}

void* png_memset_check(png_structp png, void* dst, int value, u32 length) {
    unsigned long size = (unsigned long)length;
    if ((u32)size != length) {
        png_error(png, "Overflow in png_memset_check.");
    }
    return memset(dst, value, size);
}

// png_set_mem_fn
void fn_8015361C(png_structp png, void* mem_ptr, png_malloc_ptr malloc_fn, png_free_ptr free_fn) {
    png->mem_ptr = mem_ptr;
    png->malloc_fn = malloc_fn;
    png->free_fn = free_fn;
}
