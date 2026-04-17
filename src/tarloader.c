#include "tarloader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAR_BLOCK_SIZE   512
#define TAR_NAME_SIZE    100
#define TAR_MAX_ENTRIES  8192

/* POSIX ustar header layout (offsets into a 512-byte block). */
#define HDR_NAME     0
#define HDR_SIZE     124
#define HDR_TYPEFLAG 156

typedef struct {
    char   name[TAR_NAME_SIZE + 1]; /* null-terminated entry path */
    size_t size;                    /* file size in bytes          */
    long   data_offset;             /* position of data in file    */
} TarEntry;

struct TarArchive {
    FILE*     file;
    TarEntry* entries;
    int       count;
};

static size_t parse_octal(const char* field, int len) {
    size_t value = 0;
    for (int i = 0; i < len; i++) {
        if (field[i] < '0' || field[i] > '7')
            break;
        value = value * 8 + (size_t)(field[i] - '0');
    }
    return value;
}

TarArchive* tar_open(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "tarloader: cannot open '%s'\n", path);
        return NULL;
    }

    TarEntry* entries = (TarEntry*)malloc(sizeof(TarEntry) * TAR_MAX_ENTRIES);
    if (!entries) {
        fclose(f);
        return NULL;
    }

    int count = 0;
    char block[TAR_BLOCK_SIZE];

    while (count < TAR_MAX_ENTRIES) {
        if (fread(block, 1, TAR_BLOCK_SIZE, f) != TAR_BLOCK_SIZE)
            break;

        /* Two consecutive zero blocks mark end-of-archive. */
        if (block[HDR_NAME] == '\0')
            break;

        char typeflag = block[HDR_TYPEFLAG];
        size_t entry_size = parse_octal(block + HDR_SIZE, 12);

        /* Number of 512-byte blocks occupied by the file data. */
        long data_blocks = (long)((entry_size + TAR_BLOCK_SIZE - 1) / TAR_BLOCK_SIZE);

        if (typeflag == '0' || typeflag == '\0') {
            /* Regular file — record it. */
            long data_offset = ftell(f);
            strncpy(entries[count].name, block + HDR_NAME, TAR_NAME_SIZE);
            entries[count].name[TAR_NAME_SIZE] = '\0';
            entries[count].size        = entry_size;
            entries[count].data_offset = data_offset;
            count++;
        }

        if (fseek(f, data_blocks * TAR_BLOCK_SIZE, SEEK_CUR) != 0)
            break;
    }

    TarArchive* archive = (TarArchive*)malloc(sizeof(TarArchive));
    if (!archive) {
        free(entries);
        fclose(f);
        return NULL;
    }

    archive->file    = f;
    archive->entries = entries;
    archive->count   = count;
    return archive;
}

void tar_close(TarArchive* archive) {
    if (!archive)
        return;
    if (archive->file)
        fclose(archive->file);
    free(archive->entries);
    free(archive);
}

void* tar_load(TarArchive* archive, const char* path, size_t* out_size) {
    if (!archive || !path)
        return NULL;

    for (int i = 0; i < archive->count; i++) {
        if (strcmp(archive->entries[i].name, path) != 0)
            continue;

        size_t size = archive->entries[i].size;
        void*  buf  = malloc(size);
        if (!buf)
            return NULL;

        if (fseek(archive->file, archive->entries[i].data_offset, SEEK_SET) != 0
                || fread(buf, 1, size, archive->file) != size) {
            free(buf);
            return NULL;
        }

        if (out_size)
            *out_size = size;
        return buf;
    }

    fprintf(stderr, "tarloader: '%s' not found in archive\n", path);
    return NULL;
}
