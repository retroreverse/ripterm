/* Choose the branch for a key. */

typedef struct {
    char header[32];  /* Header */
    void *cache;  /* Cache */
} IndexFile;

typedef struct {
    void *next;  /* Link to the next entry */
    IndexFile *file;  /* File reference */
} Index;

typedef struct {
    char *text;  /* Text buffer */
    int size;  /* Storage size */
    long record;  /* Record reference */
} Key;

typedef struct {
    char key[8];  /* Key code */
    long child;  /* Child page reference */
} Branch;

typedef struct {
    long child, prev, next;  /* Child page reference, Link to the preceding entry, Link to the next entry */
    int count, level;  /* Element count, Level */
    Branch entries[1];  /* Entries */
} Page;

extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern Page *CacheRead(void *, long);
extern int CacheRelease(void *, Page *);
extern int IxScanPage(Index *, char *, int, long, Page *, int *);

/* Choose the branch for a key. Uses CacheRead and CacheRelease. */
long IxFollow(Index *index, Key *key, long number, int *slot)
{
    Page *page;  /* Result from CacheRead */
    long child;  /* Value returned to the caller */
    int status;  /* Result from IxScanPage */
    void *cache = index->file->cache;  /* Passed to CacheRead */

    if ((page = CacheRead(cache, number)) == 0) {
        IxError = 6;
        IxErrorSite = 30;
        return -1;
    }
    status = IxScanPage(index, key->text, key->size, key->record, page, slot);
    if (status) {
        --*slot;
        if (*slot == -1)
            child = page->child;
        else
            child = page->entries[*slot].child;
    } else
        child = page->entries[*slot].child;
    if (CacheRelease(cache, page) == -1) {
        IxError = 9;
        IxErrorSite = 30;
        return -1;
    }
    return child;
}
