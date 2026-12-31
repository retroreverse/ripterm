/* Read the page link. */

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
extern int CacheRelease(void *, Page *);

/* Link index. Calls CacheRead and CacheRelease. */
int IxLink(Index *index, long number, long *result)
{
    Page *page;  /* Result from CacheRead */
    void *cache = index->file->cache;  /* Passed to CacheRead */

    if ((page = CacheRead(cache, number)) == 0) {
        IxError = 6;
        IxErrorSite = 39;
        return -1;
    }
    *result = page->next;
    if (CacheRelease(cache, page) == -1) {
        IxError = 9;
        IxErrorSite = 39;
        return -1;
    }
    return 1;
}
