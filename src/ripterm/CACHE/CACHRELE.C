/* Release a page and move it to the front of the cache. */

typedef struct {
    void *next;  /* Link to the next entry */
    int handle;  /* Resource handle */
    void *cache;  /* Cache */
    int pageSize;  /* Page size */
} CacheFile;

typedef struct {
    void *next, *prev;  /* Link to the next entry, Link to the preceding entry */
    int locks;  /* Locks */
    long pos;  /* Current position */
    int handle, flags, dirty;  /* Resource handle, Option bits, Dirty */
    void *owner;  /* Owner */
} Page;

extern void *CacheFiles, *CacheList;  /* Used together in CacheFlush */
extern int CacheError;  /* Cache error shared across routines */
extern int far ChainFind(void **, void *);
extern void far CacheTouch(void *, Page *);

/* Release a page and move it to the front of the cache. Calls ChainFind and CacheTouch. */
int far CacheRelease(CacheFile *file, void *data)
{
    Page *page;  /* Page */
    void *cache;  /* Passed to CacheTouch */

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
