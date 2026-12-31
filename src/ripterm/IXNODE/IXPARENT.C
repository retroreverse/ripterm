/* Find the left end of the chain. */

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

/* Find the left end of the chain. Calls CacheRead and CacheRelease. */
int IxParent(Index *index, long number, long *result)
{
    Page *page;  /* Result from CacheRead */
    void *cache = index->file->cache;  /* Passed to CacheRead */

    do {
        *result = number;
        if ((page = CacheRead(cache, *result)) == 0) {
            IxError = 6;
            IxErrorSite = 31;
            return -1;
        }
        number = page->child;
        if (CacheRelease(cache, page) == -1) {
            IxError = 9;
            IxErrorSite = 31;
            return -1;
        }
        if (number == -1L)
            return 1;
    } while (1);
}
