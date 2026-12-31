/* Remove a key from the left page. */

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
extern void IxEraseSlot(Page *, int);

/* Remove a key from the left page. Uses CacheRead and CacheWrite. */
int IxTakeLeft(Index *index, long number, int slot)
{
    Page *page;  /* Result from CacheRead */
    void *cache = index->file->cache;  /* Passed to CacheRead */

    if ((page = CacheRead(cache, number)) == 0) {
        IxError = 6;
        IxErrorSite = 29;
        return -1;
    }
    IxEraseSlot(page, slot);
    if (CacheWrite(cache, page, 0) == -1) {
        IxError = 8;
        IxErrorSite = 29;
        return -1;
    }
    return 1;
}
