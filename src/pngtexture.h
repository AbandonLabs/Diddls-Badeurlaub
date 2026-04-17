#ifndef PNGTEXTURE_H
#define PNGTEXTURE_H

#include <GL/gl.h>
#include <stddef.h>
#include "tarloader.h"

/* Set the archive used by loadTextureFromPNG.
   Must be called before any texture is loaded. */
void pngtexture_set_archive(TarArchive* archive);

/* Load a PNG texture from the archive and upload it to OpenGL.
   Optional out-parameters pwidth / pheight receive image dimensions.
   Returns a valid GLuint on success, (GLuint)-1 on failure. */
#ifdef __cplusplus
GLuint loadTextureFromPNG(const char* path, int* pwidth = nullptr, int* pheight = nullptr);
#else
GLuint loadTextureFromPNG(const char* path, int* pwidth, int* pheight);
#endif

#endif /* PNGTEXTURE_H */
