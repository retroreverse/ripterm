/* Release a page and move it to the front of the cache. */

typedef struct {
    void *next;
    int handle;
    void *cache;
    int pageSize;
} CacheFile;

typedef struct {
    void *next, *prev;
    int locks;
    long pos;
    int handle, flags, dirty;
    void *owner;
} Page;

extern void *CacheFiles, *CacheList;
extern int CacheError;
extern int far ChainFind(void **, void *);
extern void far CacheTouch(void *, Page *);

int far CacheRelease(CacheFile *file, void *data)
{
    Page *page;
    void *cache;

    if (!ChainFind(&CacheFiles, file)) {
        CacheError = 8;
        return -1;
    }
    if (!ChainFind(&CacheList, cache = file->cache)) {
        CacheError = 1;
        return -1;
    }
    page = (Page *)data - 1;
    page->locks--;
    CacheTouch(cache, page);
    CacheError = 0;
    return 1;
}
