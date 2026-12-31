/* Open a cached file and check the page size in its header. */

#include <stdlib.h>
#include <alloc.h>
#include <io.h>
#include <fcntl.h>

typedef struct {
    char links[12];  /* Links */
    int capacity;  /* Capacity */
} Cache;

typedef struct {
    void *next;  /* Link to the next entry */
    int handle;  /* Resource handle */
    Cache *cache;  /* Cache */
    int pageSize;  /* Page size */
} CacheFile;

extern CacheFile *CacheFiles;  /* Cache files shared across routines */
extern int CacheError;  /* Cache error shared across routines */
extern int far ReadPage(int, long, int, void *);
extern void far ChainAdd(CacheFile **, CacheFile *);

/* Open a cached file and check the page size in its header. Called by IxCreate and
   IxOpen. */
CacheFile *far CacheOpen(char *name, Cache *cache)
{
    CacheFile *file;  /* Result from malloc */
    int size;  /* Storage size */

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
