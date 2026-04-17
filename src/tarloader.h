#ifndef TARLOADER_H
#define TARLOADER_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct TarArchive TarArchive;

/* Open a tar archive and build an in-memory index.
   Returns NULL and prints an error on failure. */
TarArchive* tar_open(const char* path);

/* Close the archive and release all resources. */
void tar_close(TarArchive* archive);

/* Load a file by its path inside the archive.
   Returns a malloc'd buffer whose size is stored in *out_size,
   or NULL if the entry is not found.  Caller must free() the result. */
void* tar_load(TarArchive* archive, const char* path, size_t* out_size);

#ifdef __cplusplus
}
#endif

#endif /* TARLOADER_H */
