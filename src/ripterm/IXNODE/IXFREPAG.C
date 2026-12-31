/* Chain a page onto the free list. */

typedef struct {
    char header[32];  /* Header */
    void *cache;  /* Cache */
} IndexFile;

typedef struct {
    void *next;  /* Link to the next entry */
    IndexFile *file;  /* File reference */
} Index;

typedef struct {
    long child, prev, next;  /* Child page reference, Link to the preceding entry, Link to the next entry */
    int count, level;  /* Element count, Level */
} Page;

extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern Page *CacheRead(void *, long);
extern int CacheWrite(void *, Page *, int);

/* Handle free page in the index tree. Calls CacheRead and CacheWrite. */
int IxFreePage(Index *index, long number, long next)
{
    Page *page;  /* Result from CacheRead */
    void *cache = index->file->cache;  /* Passed to CacheRead */

    if ((page = CacheRead(cache, number)) == 0) {
        IxError = 6;
        IxErrorSite = 33;
        return -1;
    }
    page->prev = next;
    if (CacheWrite(cache, page, 0) == -1) {
        IxError = 6;
        IxErrorSite = 33;
        return -1;
    }
    return 1;
}
