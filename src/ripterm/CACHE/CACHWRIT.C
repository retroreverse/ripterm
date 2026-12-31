/* Write a page now or mark it for a later flush. */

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

extern int far WritePage(long, int, int, void *);

int far CacheWrite(CacheFile *file, void *data, int flush)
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
    if (flush) {
        if (WritePage(page->pos, page->handle, file->pageSize, data) != 1) {
            CacheError = 4;
            return -1;
        }
        page->dirty = 0;
    } else
        page->dirty = 1;
    CacheTouch(cache, page);
    CacheError = 0;
    return 1;
}
