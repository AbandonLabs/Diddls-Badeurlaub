#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <png.h>

#include "pngtexture.h"

static TarArchive* g_archive = NULL;

void pngtexture_set_archive(TarArchive* archive) {
    g_archive = archive;
}

/* Read callback that feeds libpng from a memory buffer. */
typedef struct {
    const unsigned char* data;
    size_t size;
    size_t pos;
} PNGMemState;

static void png_read_from_mem(png_structp png_ptr, png_bytep out, png_size_t count) {
    PNGMemState* s = (PNGMemState*)png_get_io_ptr(png_ptr);
    if (s->pos + count > s->size) {
        png_error(png_ptr, "PNG read beyond buffer end");
        return;
    }
    memcpy(out, s->data + s->pos, count);
    s->pos += count;
}

static GLuint upload_png_from_memory(const unsigned char* data, size_t size,
                                     int* pwidth, int* pheight) {
    if (size < 8 || png_sig_cmp(data, 0, 8) != 0) {
        fprintf(stderr, "pngtexture: invalid PNG signature\n");
        return (GLuint)-1;
    }

    png_structp png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png_ptr)
        return (GLuint)-1;

    png_infop info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr) {
        png_destroy_read_struct(&png_ptr, NULL, NULL);
        return (GLuint)-1;
    }

    if (setjmp(png_jmpbuf(png_ptr))) {
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        return (GLuint)-1;
    }

    /* Skip the 8-byte signature we already verified. */
    PNGMemState state = { data + 8, size - 8, 0 };
    png_set_read_fn(png_ptr, &state, png_read_from_mem);
    png_set_sig_bytes(png_ptr, 8);

    png_read_png(png_ptr, info_ptr,
        PNG_TRANSFORM_STRIP_16 | PNG_TRANSFORM_PACKING | PNG_TRANSFORM_EXPAND,
        NULL);

    png_bytep* rows    = png_get_rows(png_ptr, info_ptr);
    int        width   = (int)png_get_image_width(png_ptr, info_ptr);
    int        height  = (int)png_get_image_height(png_ptr, info_ptr);
    int        channels = (int)png_get_channels(png_ptr, info_ptr);
    int        ncol    = 2 << (png_get_bit_depth(png_ptr, info_ptr) - 1);

    if (channels < 3) {
        fprintf(stderr, "pngtexture: unsupported channel count %d\n", channels);
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        return (GLuint)-1;
    }

    char* pixels = (char*)malloc((size_t)(width * height * channels));
    if (!pixels) {
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        return (GLuint)-1;
    }

    int k = 0;
    for (int j = 0; j < height; j++) {
        png_byte* row = rows[j];
        for (int i = 0; i < width; i++) {
            png_byte* ptr = row + i * channels;
            pixels[k++] = (char)((ptr[0] * 256) / ncol);
            pixels[k++] = (char)((ptr[1] * 256) / ncol);
            pixels[k++] = (char)((ptr[2] * 256) / ncol);
            if (channels == 4)
                pixels[k++] = (char)((ptr[3] * 256) / ncol);
        }
    }

    png_destroy_read_struct(&png_ptr, &info_ptr, NULL);

    GLuint tex_id;
    glGenTextures(1, &tex_id);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0,
        channels == 3 ? GL_RGB : GL_RGBA,
        width, height, 0,
        channels == 3 ? GL_RGB : GL_RGBA,
        GL_UNSIGNED_BYTE, pixels);

    free(pixels);

    if (pwidth)  *pwidth  = width;
    if (pheight) *pheight = height;

    return tex_id;
}

GLuint loadTextureFromPNG(const char* path, int* pwidth, int* pheight) {
    size_t size = 0;
    void*  data = tar_load(g_archive, path, &size);
    if (!data) {
        /* tar_load already printed an error message. */
        return (GLuint)-1;
    }
    GLuint id = upload_png_from_memory((const unsigned char*)data, size, pwidth, pheight);
    free(data);
    return id;
}
