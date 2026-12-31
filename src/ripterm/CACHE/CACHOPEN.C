/* Open a cached file and check the page size in its header. */

#include <stdlib.h>
#include <alloc.h>
#include <io.h>
#include <fcntl.h>

typedef struct {
    char links[12];
    int capacity;
} Cache;

typedef struct {
    void *next;
    int handle;
    Cache *cache;
    int pageSize;
} CacheFile;

extern CacheFile *CacheFiles;
extern int CacheError;
extern int far ReadPage(int, long, int, void *);
extern void far ChainAdd(CacheFile **, CacheFile *);

CacheFile *far CacheOpen(char *name, Cache *cache)
{
    CacheFile *file;
    int size;

    if (!(file = malloc(sizeof(CacheFile)))) {
        CacheError = 2;
        return 0;
    }
    if ((file->handle = open(name, 0x8004, 0)) == -1) {
        farfree(file);
        CacheError = 4;
        return 0;
    }
    file->cache = cache;
    if (ReadPage(file->handle, 0L, 2, &size) != 1) {
        close(file->handle);
        farfree(file);
        CacheError = 4;
        return 0;
    }
    if (cache->capacity < size) {
        close(file->handle);
        farfree(file);
        CacheError = 7;
        return 0;
    }
    file->pageSize = size;
    ChainAdd(&CacheFiles, file);
    CacheError = 0;
    return file;
}
